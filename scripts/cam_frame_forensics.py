#!/usr/bin/env python3
"""cam_frame_forensics.py — 相机读屏取证四件(真机控制台只能靠摄像头读时的量具)。

子命令:
  poll    <out_dir> [max_secs] [interval_secs]
          时间线采集:按间隔拉帧,相邻帧差分,timeline.log 全量落原始读数
          (size/mean/changed);动则存帧,每 60s 存保活帧;目录内建 STOP 文件即停。
  buckets <frames_dir> <since HHMMSS> [until HHMMSS]
          1fps 帧库 10s 桶动帧直方图(节律量具:风暴 9-10/10,纯心跳 2/10);
          same = 与前帧同字节的帧数,miss = 桶内缺秒数(两者皆断流指征)。
  pick    <frames_dir> <since HHMMSS> <out_dir> [bucket_secs]
          每桶取拉普拉斯方差最大的帧,放大 2x 落 PNG(判读底片)。
  stack   <frames_dir> <from HHMMSS> <to HHMMSS> <out.png> [scale] [x0 y0 x1 y1]
          时间范围内取最长静段,多帧求均值降噪后裁放(滚动干扰逐帧随机)。

环境变量:
  CAM_FRAME_URL   poll 的帧源地址。带凭据的地址一律走环境变量,不进仓。

帧库律:<1000 字节 = 无数据 ≠ 静屏(中继断流守卫);同字节重复帧 = 中继吐
缓存帧,同样 ≠ 静屏(帧库同窗缺秒互证——静屏时相机噪声仍令逐帧字节不同)。
OCR 律:4-6px 字宽下数字位 8/0/2/6/9 互混,单帧数字不作数——以计数单调 +
跨窗字形互证为准;叠加只提可读性,不解歧义。1x 原帧不读数(隔行 merge 会把
两条心跳拼成一行):先裁放 ≥2x 再读,字段结构对不上已知格式即假象。
帧目录 = 文件名 HHMMSS.jpg 逐秒帧(按日期分目录的帧库取当日目录)。
"""
import hashlib
import io
import os
import sys
import time
import urllib.request

from PIL import Image, ImageChops, ImageFilter, ImageOps, ImageStat

NO_DATA_BYTES = 1000
DIFF_THRESHOLD = 24
MOTION_PIXELS = 30
SMALL_SIZE = (160, 120)


def hhmmss_frames(frames_dir, since, until="999999"):
    return sorted(f for f in os.listdir(frames_dir)
                  if f.endswith(".jpg") and since <= f[:6] <= until)


def small_gray(path):
    return Image.open(path).convert("L").resize(SMALL_SIZE)


def changed_pixels(a, b):
    d = ImageChops.difference(a, b)
    return sum(1 for v in d.tobytes() if v > DIFF_THRESHOLD), ImageStat.Stat(d).mean[0]


def cmd_poll(out_dir, max_secs, interval):
    url = os.environ.get("CAM_FRAME_URL")
    if not url:
        sys.exit("CAM_FRAME_URL 未设(帧源地址不进仓)")
    os.makedirs(out_dir, exist_ok=True)
    log = open(os.path.join(out_dir, "timeline.log"), "a", buffering=1)
    t0 = time.time()
    prev = last_saved = None
    prev_digest = None
    n = 0
    while time.time() - t0 < max_secs and not os.path.exists(os.path.join(out_dir, "STOP")):
        n += 1
        ts = time.strftime("%H:%M:%S")
        try:
            req = urllib.request.Request(url, headers={"Cache-Control": "no-cache"})
            with urllib.request.urlopen(req, timeout=10) as r:
                data = r.read()
        except Exception as e:
            log.write("%s n=%d FETCH-ERR %r\n" % (ts, n, e))
            time.sleep(interval)
            continue
        if len(data) < NO_DATA_BYTES:
            log.write("%s n=%d size=%d NO-DATA\n" % (ts, n, len(data)))
            time.sleep(interval)
            continue
        digest = hashlib.md5(data).hexdigest()
        same = digest == prev_digest  # 同字节 = 中继吐缓存帧
        prev_digest = digest
        try:
            small = Image.open(io.BytesIO(data)).convert("L").resize(SMALL_SIZE)
        except Exception as e:
            log.write("%s n=%d size=%d DECODE-ERR %r\n" % (ts, n, len(data), e))
            time.sleep(interval)
            continue
        if prev is None or same:
            changed, mean = 0, 0.0
        else:
            changed, mean = changed_pixels(small, prev)
        prev = small
        now = time.time()
        motion = not same and changed > MOTION_PIXELS
        if motion or (last_saved is None) or (now - last_saved) >= 60:
            name = "%s_n%05d_%s.jpg" % (ts.replace(":", ""), n, "M" if motion else "K")
            with open(os.path.join(out_dir, name), "wb") as f:
                f.write(data)
            last_saved = now
        log.write("%s n=%d size=%d mean=%.2f changed=%d %s\n"
                  % (ts, n, len(data), mean, changed,
                     "SAME-FRAME" if same else ("MOTION" if motion else "quiet")))
        time.sleep(interval)
    log.write("%s POLL-END samples=%d\n" % (time.strftime("%H:%M:%S"), n))


def frame_digest(path):
    with open(path, "rb") as f:
        return hashlib.md5(f.read()).hexdigest()


def cmd_buckets(frames_dir, since, until):
    prev = prev_digest = None
    buckets = {}  # 桶 → [帧数, 动帧数, 最大差分, 同字节帧数, 已有秒集合]
    for f in hhmmss_frames(frames_dir, since, until):
        path = os.path.join(frames_dir, f)
        digest = frame_digest(path)
        try:
            small = small_gray(path)
        except Exception:
            prev = None
            continue
        t = int(f[0:2]) * 3600 + int(f[2:4]) * 60 + int(f[4:6])
        b = buckets.setdefault(t // 10, [0, 0, 0, 0, set()])
        if prev is not None:
            changed, _ = changed_pixels(small, prev)
            b[0] += 1
            b[1] += 1 if changed > MOTION_PIXELS else 0
            b[2] = max(b[2], changed)
            b[3] += 1 if digest == prev_digest else 0
        b[4].add(t)
        prev, prev_digest = small, digest
    for k in sorted(buckets):
        n, m, mx, same, secs = buckets[k]
        miss = max(secs) - min(secs) + 1 - len(secs)
        print("%02d:%02d:%02d motion=%d/%d same=%d miss=%d max=%5d %s" % (
            k * 10 // 3600, k * 10 % 3600 // 60, k * 10 % 60, m, n, same, miss,
            mx, "#" * m))


def cmd_pick(frames_dir, since, out_dir, bucket_secs):
    os.makedirs(out_dir, exist_ok=True)
    best = {}
    for f in hhmmss_frames(frames_dir, since):
        key = (int(f[0:2]) * 3600 + int(f[2:4]) * 60 + int(f[4:6])) // bucket_secs
        try:
            im = Image.open(os.path.join(frames_dir, f)).convert("L")
        except Exception:
            continue
        lap = im.filter(ImageFilter.Kernel((3, 3), (0, 1, 0, 1, -4, 1, 0, 1, 0), scale=1))
        sharp = ImageStat.Stat(lap).var[0]
        if key not in best or sharp > best[key][0]:
            best[key] = (sharp, f)
    for key in sorted(best):
        sharp, f = best[key]
        im = Image.open(os.path.join(frames_dir, f)).convert("RGB")
        im.resize((im.width * 2, im.height * 2), Image.LANCZOS).save(
            os.path.join(out_dir, f.replace(".jpg", "_best.png")))
        print("bucket=%02d:%02d:%02d frame=%s sharp=%.1f" % (
            key * bucket_secs // 3600, key * bucket_secs % 3600 // 60,
            key * bucket_secs % 60, f, sharp))


def cmd_stack(frames_dir, start, end, out, scale, box):
    names = hhmmss_frames(frames_dir, start, end)
    if not names:
        sys.exit("范围内无帧")
    runs = []  # 静段分组:相邻帧差分极小 = 屏面未变
    prev = None
    for f in names:
        try:
            im = Image.open(os.path.join(frames_dir, f)).convert("RGB")
        except Exception:
            prev = None
            continue
        quiet = prev is not None
        if quiet:
            changed, _ = changed_pixels(im.convert("L").resize(SMALL_SIZE), prev.convert("L").resize(SMALL_SIZE))
            quiet = changed <= MOTION_PIXELS
        if not quiet or not runs:
            runs.append([])
        runs[-1].append((f, im))
        prev = im
    group = max(runs, key=len)  # 最长静段叠得最多
    acc = group[0][1].copy()
    for i, (_, im) in enumerate(group[1:], start=2):
        acc = Image.blend(acc, im, 1.0 / i)
    g = ImageOps.autocontrast(acc.convert("L").crop(box), cutoff=1)
    g = g.resize((g.width * scale, g.height * scale), Image.LANCZOS)
    g.save(out)
    print(out, g.size, "stacked=%d" % len(group), group[0][0], group[-1][0])


def main(argv):
    usage = __doc__
    if len(argv) < 2:
        sys.exit(usage)
    cmd, args = argv[1], argv[2:]
    if cmd == "poll" and len(args) >= 1:
        cmd_poll(args[0], int(args[1]) if len(args) > 1 else 2700,
                 int(args[2]) if len(args) > 2 else 5)
    elif cmd == "buckets" and len(args) >= 2:
        cmd_buckets(args[0], args[1], args[2] if len(args) > 2 else "999999")
    elif cmd == "pick" and len(args) >= 3:
        cmd_pick(args[0], args[1], args[2], int(args[3]) if len(args) > 3 else 10)
    elif cmd == "stack" and len(args) >= 4:
        scale = int(args[4]) if len(args) > 4 else 3
        box = tuple(int(v) for v in args[5:9]) if len(args) >= 9 else (140, 220, 470, 415)
        cmd_stack(args[0], args[1], args[2], args[3], scale, box)
    else:
        sys.exit(usage)


if __name__ == "__main__":
    main(sys.argv)
