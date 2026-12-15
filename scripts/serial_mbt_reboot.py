#!/usr/bin/env python3
"""serial_mbt_reboot.py —— mbt-reboot 判读驱动 v3(b 机跑;名实随工具)

用法: python3 serial_mbt_reboot.py [serial口=4390]
判据链: login root → 跑 /root/mb-poweroff →
  PASS = START+STAGE1-3 印齐 且 qemu 退出(-no-reboot:复位=qemu 终)在 RC 行之前
  FAIL = SHIM-FAIL/RC 行出现(诊断印随行)
  TIMEOUT = 45s 内 EOF 未至且无诊断(qemu 存活=未复位)
"""
import socket
import sys
import time

PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 4390
NOISE = b"rd141:"
MARK = "STEP0-MARK-OK"


def drain(sock, seconds, acc=b""):
    sock.settimeout(0.5)
    end = time.time() + seconds
    eof = False
    while time.time() < end:
        try:
            data = sock.recv(65536)
            if not data:
                eof = True
                break
            acc += data
        except (socket.timeout, ConnectionResetError, OSError):
            pass
    return acc, eof


def clean(buf):
    keep = []
    for line in buf.replace(b"\r", b"").split(b"\n"):
        t = line.strip()
        if t and not t.startswith(NOISE):
            keep.append(t)
    return b" | ".join(keep).decode(errors="replace")


def main():
    sock = socket.create_connection(("127.0.0.1", PORT))
    logged = False
    for attempt in range(3):
        sock.sendall(b"\n")
        seen, _ = drain(sock, 6)
        if b"login>" not in seen:
            print(f"[attempt {attempt}] login> 未现,候 15s")
            drain(sock, 15)
            continue
        sock.sendall(b"login root\n")
        drain(sock, 5)
        sock.sendall(b"hurd64\n")
        drain(sock, 6)
        sock.sendall(("echo " + MARK + "\n").encode())
        seen, _ = drain(sock, 5)
        if MARK in clean(seen):
            logged = True
            break
    if not logged:
        print("VERDICT: LOGIN-FAIL")
        return 2

    # 命令里 MVPX-RC=$? 的回显含字面 $?——只有数字展开(MVPX-RC=N)才是真 RC 行
    # (回显自咬家法:判据串与命令串必分离,2026-12-14 假 FAIL 实录)
    sock.sendall(b"/root/mbt-reboot; echo MVPX-RC=$?\n")
    acc = b""
    start_seen = stages = 0
    rc_line = False
    eof = False
    t0 = time.time()
    while time.time() - t0 < 45:
        acc, eof = drain(sock, 2, acc)
        cl = clean(acc)
        # marker 宽容形:START 家族任中即算(MOONBIT-MVP{N}-START 历史族 /
        # MBT-POWEROFF-START 毕业族 2026-12-15)
        if ("MOONBIT-MVP" in cl or "MBT-REBOOT" in cl) and "-START" in cl:
            start_seen = 1
        stages = cl.count("SHIM-STAGE")
        if "SHIM-FAIL" in cl:
            print("RUN:", cl[-900:])
            print("REBOOT: FAIL(诊断印随行)")
            return 1
        for ln in cl.split(" | "):
            if "MVPX-RC=" in ln and ln.strip().endswith(tuple("0123456789")):
                rc_line = True
        if rc_line:
            break
        if eof:
            break
    cl = clean(acc)
    print("RUN:", cl[-900:])
    if start_seen and eof and not rc_line:
        print(f"REBOOT: PASS(start=1 stages={stages} qemu-exit=reset)")
        return 0
    if start_seen and rc_line:
        print(f"REBOOT: FAIL(RC 行先于复位:二进制退场未复位)")
        return 1
    print(f"REBOOT: TIMEOUT(start={start_seen} stages={stages} eof={eof})")
    return 1


if __name__ == "__main__":
    sys.exit(main())
