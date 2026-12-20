#!/usr/bin/env python3
"""rd175_ledger.py —— 图账连线自动判读(水火不济勘定量具)v3。

读串口采集日志(QEMU 攒轮 / 真机帧库转写),把探针行解析成节点账本,
按边判据连线,输出:每条边的 通/断/未定 + 分岔判词 + 下一刀。

用法:
  rd175_ledger.py <serial.log> [--from HH:MM:SS] [--to HH:MM:SS] [--json]

边判据(节点=探针读数;全部要求"计数单调/跨窗互证"已由采集面保证):
  E1 时钟→hb账     hb 序列单调递增且步长≈10s        通;否则=时钟面病
  E2 时钟→调度     hb 在涨 且 (t+ 或 runq) 变化率>0  通;
                   hb 涨而 t+/runq 冻结 ≥3 窗      =断「火不化水」
  E3 时钟→量化     thr/run 序列有变化                通;冻结佐证 E2
  E4 盘中断→盘     r/w/op 有增长 或 arr 重置(<60s)   通;
                   arr 持续涨且 r/w 冻结 ≥3 窗     =断「盘中断绝」
  E5 RPC           t+ 或 t- 增长                     通;双双冻结 ≥3 窗=断「水道淤」
  E6 心跳对照      rd172h 序列节奏 ≈10s              通(对照组,必通)
  E7 漏斗(R44/R45) rd177d 窗口增量 ds(选择数)对照健康基线——
                   ds≥100万/窗(健康 QEMU≈2.3万)=断「切换风暴(火空烧)」;
                   dc/ds 比值一并出账(健康≈0.14,A 病机 0.74~0.88)
  E8 环形(R46)     rd178 累计 ab/ba 差分成 Δab/Δba 谱——
                   ≥3 窗内谱值既 >2 又 <0.5 =摆动=多任务混切环;
                   恒 ≥5 =跨任务互切(ping-pong 候选);恒 ≤0.2 =排头连选;
                   prev 复现计数(同针≥2=钟后首选线程复现)
  E9 时序轴(R47)   rd179 窗口增量 dr/dw/dsc 四分岔——
                   dr=0         =1s 定时环断(callout/timeout 面)
                   dr≥15 而 dw=0 =sched 线程被唤醒却未跑(饿死受害者)
                   dw≥15 而 dsc=0=救饿扫描奇偶门病
                   全通而 E2 仍断 =compute_prio/runq 插队面
                   (健康基线 QEMU:dr=30 dw=30 dsc=15 每窗恒定)
  E10 优先级谱(R48+) rd180 ppri/base/min/max——数值小=优先级高(NRQS=65):
                   min=max=25   =健康基线(全同级 25)
                   max=4294967295(max=-1 无符号形)=空窗哨:全机无 RUN
                   谱带 ≤8 档    =拉平带(区分度不足=衰减拉平病)
                   谱带 ≥20 档   =复别(梯度健康;ppri≈base=usage≈0 正常 pick)
                   空窗+E7 通   =沉底熄火候盘形(环睡等盘,系统 hang 非健康)
  E11 中断源(R51+) rd182 irq10/irq19 窗口流量——
                   irq19 恒 0 且 r/w 冻 =断:盘中断停飞(Mach 侧零到达,
                   上游不发/PIC-APIC mask;计数在 asserted 处,到达必计)
                   irq19 >0      =通(盘中断在流;真机走 line 19,remap 19→10)
                   irq19 恒 0 而 r/w 流 =QEMU 形(虚拟盘不走 19,arr 语义仅对 19 有效)
                   bm 列仅 QEMU PIIX3 布局(0xc002/0xc00a)有效;真机 ff=读错址

分岔表(E2 断时细化,rd175 世代):
  rd175s>0 且恒同 tid   → 换人不换事(quantum/优先级病)
  rd175s=0              → 点火函数未被调(hardclock→ast 路径断)
  rd175m(折中计数)>0    → 用户态在等消息(水道淤,查 translator)
  rd175m=0 且 run>0     → 内核态自旋(查持锁循环)

阈值常量出处:QEMU 攒轮基线(r46c 600s 泡 ds≈2.3万/dc≈3300/ab:ba≈1.8;
r47a-c dr=30/dw=30/dsc=15)与 A 机 #17/#18 实测(ds≈5630万/窗)。
绝对值面遵相机位混律:凡差分出负值(计数不单调)即弃该窗并标注 OCR-疑。

输出约定:每窗(默认 30s)一行账;末尾 VERDICT 块给边状态+分岔。
"""
import argparse
import json
import re
import sys

HB = re.compile(r"rd171h: hb=(\d+) pend=(-?\d+) unack=(-?\d+) arr=(\d+)")
CENSUS = re.compile(r"rd173c: t\+=(\d+) t-=(\d+) mr=(\d+)")
RUMP = re.compile(r"rd172h: hb=\d+ ro=(-?\d+) wo=(-?\d+) peak=(\d+) r=(\d+) w=(\d+) op=(\d+) of=(\d+)")
MICRO = re.compile(r"rd174: tasks=(\d+) thr=(\d+) run=(\d+) wait=(\d+) susp=(\d+) runq=(\d+)")
IGNITE = re.compile(r"rd175s: csw=(\d+) to=(0x[0-9a-f]+|NONE)")
MQ = re.compile(r"rd175m: mblk=(\d+) mblknow=(\d+)")
SLOW = re.compile(r"rd175: req=(\d+) rq=(\d+) (?:m|n)send=(\d+) (?:m|n)?wait=(\d+)")
DUAL = re.compile(r"rd176: lq=(\d+) pq=(\d+) hit=(\d+)")
FUNNEL = re.compile(r"rd177d: ds=(\d+) dsh=(\d+) dc=(\d+)")
PICK = re.compile(r"rd178: ab=(\d+) ba=(\d+) prev=(0x[0-9a-f]+)")
TL = re.compile(r"rd179: dr=(\d+) dw=(\d+) dsc=(\d+) ptask=(0x[0-9a-f]+)")
PRI = re.compile(r"rd180: ppri=(\d+) base=(\d+) min=(\d+) max=(\d+)")
IRQ = re.compile(r"rd182: irq10=(\d+) irq19=(\d+) bm=([0-9a-fA-F]+)/([0-9a-fA-F]+)")

STORM_DS = 1_000_000     # 窗口选择数 ≥1M = 风暴(健康≈2.3万,A 病机≈5630万)
HEALTHY_DS_MAX = 100_000  # 健康上界(QEMU 启动期峰值之下)
HEALTHY_DC_DS = 0.30      # dc/ds 健康上界(QEMU≈0.14,A 病机 0.74~0.88)
TL_MIN_DR, TL_MIN_DW, TL_MIN_DSC = 15, 15, 7  # 时序轴通的下界(健康 30/30/15)


def windows(lines, win_secs=30.0):
    """按 hb(10s 粒)分窗;每窗聚合各探针的末值与增量。"""
    wins = []
    cur = None
    for line in lines:
        m = HB.search(line)
        if m:
            hb = int(m.group(1))
            if cur is None or hb >= cur["hb"] + win_secs / 10:
                cur = {"hb": hb, "census": None, "rump": None, "micro": None,
                       "ignite": 0, "ign_to": [], "mblk": None, "slow": None,
                       "dual": None, "funnel": None, "pick": None, "tl": None,
                       "pri": None, "irq": None,
                       "arr": int(m.group(4))}
                wins.append(cur)
            cur["arr"] = int(m.group(4))
        m = CENSUS.search(line)
        if m and cur is not None:
            cur["census"] = (int(m.group(1)), int(m.group(2)), int(m.group(3)))
        m = RUMP.search(line)
        if m and cur is not None:
            cur["rump"] = (int(m.group(4)), int(m.group(5)), int(m.group(6)), int(m.group(7)))
        m = MICRO.search(line)
        if m and cur is not None:
            cur["micro"] = (int(m.group(1)), int(m.group(2)), int(m.group(3)),
                            int(m.group(6)))
        m = IGNITE.search(line)
        if m and cur is not None:
            cur["ignite"] = int(m.group(1))
            cur["ign_to"].append(m.group(2))
        m = MQ.search(line)
        if m and cur is not None:
            cur["mblk"] = int(m.group(1))
        m = SLOW.search(line)
        if m and cur is not None:
            cur["slow"] = tuple(int(m.group(i)) for i in (1, 2, 3, 4))
        m = DUAL.search(line)
        if m and cur is not None:
            cur["dual"] = tuple(int(m.group(i)) for i in (1, 2, 3))
        m = FUNNEL.search(line)
        if m and cur is not None:
            cur["funnel"] = tuple(int(m.group(i)) for i in (1, 2, 3))
        m = PICK.search(line)
        if m and cur is not None:
            cur["pick"] = (int(m.group(1)), int(m.group(2)), m.group(3))
        m = TL.search(line)
        if m and cur is not None:
            cur["tl"] = (int(m.group(1)), int(m.group(2)), int(m.group(3)), m.group(4))
        m = PRI.search(line)
        if m and cur is not None:
            cur["pri"] = tuple(int(m.group(i)) for i in (1, 2, 3, 4))
        m = IRQ.search(line)
        if m and cur is not None:
            cur["irq"] = (int(m.group(1)), int(m.group(2)), m.group(3), m.group(4))
    return wins


def monotone(seq):
    return all(b >= a for a, b in zip(seq, seq[1:]))


def frozen(seq, n=3):
    """序列最后 n 个值全相等 = 冻结。"""
    tail = [v for v in seq if v is not None][-n:]
    return len(tail) == n and len(set(tail)) == 1


def deltas(seq):
    """相邻窗差分;负增量(计数倒退=OCR 位混)弃为 None。"""
    return [b - a if b >= a else None for a, b in zip(seq, seq[1:])]


def judge(wins, realhw=False):
    edges = {}
    hbs = [w["hb"] for w in wins]
    edges["E1_时钟→hb账"] = ("通" if monotone(hbs) and len(hbs) >= 2 else "断/未定",
                           "hb=%s" % (hbs[-3:],))
    tp = [w["census"][0] for w in wins if w["census"]]
    runq = [w["micro"][3] for w in wins if w["micro"]]
    hb_up = monotone(hbs) and len(hbs) >= 2
    prog = (not frozen(tp)) or (runq and runq[-1] == 0)
    if hb_up and prog:
        edges["E2_时钟→调度"] = ("通", "t+=%s runq=%s" % (tp[-3:], runq[-3:]))
    elif hb_up and frozen(tp) and runq and all(v > 0 for v in runq[-3:]):
        edges["E2_时钟→调度"] = ("断:火不化水", "t+ 冻 %s 且 runq 常驻 %s" % (tp[-3:], runq[-3:]))
    else:
        edges["E2_时钟→调度"] = ("未定", "t+=%s runq=%s" % (tp[-3:], runq[-3:]))
    thr = [w["micro"][1] for w in wins if w["micro"]]
    edges["E3_量化记账"] = ("通" if not frozen(thr) or not frozen(tp) else "冻结(佐证E2)", "thr=%s" % (thr[-3:],))
    r = [w["rump"][0] for w in wins if w["rump"]]
    w = [w["rump"][1] for w in wins if w["rump"]]
    arr = [w["arr"] for w in wins]
    if (r and not frozen(r)) or (w and not frozen(w)) or (arr and arr[-1] < 60):
        edges["E4_盘中断→盘"] = ("通", "r=%s w=%s arr=%s" % (r[-2:], w[-2:], arr[-2:]))
    elif arr and all(b > a for a, b in zip(arr, arr[1:])) and frozen(r) and frozen(w):
        edges["E4_盘中断→盘"] = ("断:盘中断绝", "arr 涨至 %s, r/w 冻" % arr[-1])
    else:
        edges["E4_盘中断→盘"] = ("未定", "r=%s w=%s arr=%s" % (r[-2:], w[-2:], arr[-2:]))
    td = [w["census"][1] for w in wins if w["census"]]
    if not frozen(tp) or not frozen(td):
        edges["E5_RPC"] = ("通", "t+=末%s t-=末%s" % (tp[-1:], td[-1:]))
    elif frozen(tp) and frozen(td):
        edges["E5_RPC"] = ("断:水道淤(候选)", "t+=冻%s t-=冻%s" % (tp[-1:], td[-1:]))
    else:
        edges["E5_RPC"] = ("未定", "")
    last = [w["rump"] for w in wins if w["rump"]]
    edges["E6_心跳对照"] = ("通" if len(last) >= 3 else "样本不足", "rd172h×%d" % len(last))

    # E7 漏斗(R44/R45):rd177d 本就是窗口增量,直接对阈值
    fn = [w["funnel"] for w in wins if w["funnel"]]
    e2_state = edges["E2_时钟→调度"][0]
    if fn:
        ds, ratio = fn[-1][0], (fn[-1][2] / fn[-1][0]) if fn[-1][0] else 0.0
        if ds >= STORM_DS and e2_state.startswith("断"):
            edges["E7_漏斗"] = ("断:切换风暴(火空烧)", "ds=%d/窗=%.0f×健康上限 dc/ds=%.2f"
                               % (ds, ds / HEALTHY_DS_MAX, ratio))
        elif ds <= HEALTHY_DS_MAX:
            edges["E7_漏斗"] = ("通", "ds=%d dc/ds=%.2f" % (ds, ratio))
        else:
            edges["E7_漏斗"] = ("未定", "ds=%d dc/ds=%.2f(中间带,看 E2)" % (ds, ratio))
    else:
        edges["E7_漏斗"] = ("无数据", "日志无 rd177d(R44 前世代核)")

    # E8 环形(R46):ab/ba 累计差分成谱;prev 复现计数
    picks = [w["pick"] for w in wins if w["pick"]]
    if len(picks) >= 3:
        dabs = deltas([p[0] for p in picks])
        dbas = deltas([p[1] for p in picks])
        ratios = [(a / b if (a is not None and b is not None and b > 0) else None)
                  for a, b in zip(dabs, dbas)]
        solid = [x for x in ratios if x is not None]
        prevs = [p[2] for p in picks]
        recur = max(prevs.count(p) for p in set(prevs))
        if solid and max(solid) > 2 and min(solid) < 0.5:
            shape = "摆动谱=多任务混切环"
        elif solid and min(solid) >= 5:
            shape = "恒跨任务互切(IPC ping-pong 候选)"
        elif solid and max(solid) <= 0.2:
            shape = "排头连选"
        elif solid and all(0.8 <= x <= 2.5 for x in solid):
            shape = "健康混形(QEMU 基线带≈1.8)"
        else:
            shape = "混形未钉(需更多窗)"
        edges["E8_环形"] = ("谱=%s" % shape,
                           "Δab/Δba=%s prev复现=%d/%d针" % (
                               ["%.1f" % x if x is not None else "OCR?" for x in ratios][-4:],
                               recur, len(set(prevs))))
    elif picks:
        edges["E8_环形"] = ("样本不足", "rd178×%d 窗(需≥3)" % len(picks))
    else:
        edges["E8_环形"] = ("无数据", "日志无 rd178(R46 前世代核)")

    # E9 时序轴(R47):dr/dw/dsc 四分岔
    tls = [w["tl"] for w in wins if w["tl"]]
    if len(tls) >= 2:
        dr, dw, dsc = tls[-1][0], tls[-1][1], tls[-1][2]
        if dr == 0:
            edges["E9_时序轴"] = ("断:1s定时环断", "dr=0 →查 callout/timeout 面")
        elif dr >= TL_MIN_DR and dw == 0:
            edges["E9_时序轴"] = ("断:sched线程饿死", "dr=%d 而 dw=0 →环吃掉调度线程自身" % dr)
        elif dw >= TL_MIN_DW and dsc == 0:
            edges["E9_时序轴"] = ("断:救饿扫描奇偶门", "dw=%d 而 dsc=0" % dw)
        elif dr >= TL_MIN_DR and dw >= TL_MIN_DW and dsc >= TL_MIN_DSC:
            if e2_state.startswith("断"):
                edges["E9_时序轴"] = ("通(轴)而E2断", "dr=%d dw=%d dsc=%d →病在 compute_prio/runq 插队面"
                                     % (dr, dw, dsc))
            else:
                edges["E9_时序轴"] = ("通", "dr=%d dw=%d dsc=%d" % (dr, dw, dsc))
        else:
            edges["E9_时序轴"] = ("未定", "dr=%d dw=%d dsc=%d(阈值 %d/%d/%d)"
                                 % (dr, dw, dsc, TL_MIN_DR, TL_MIN_DW, TL_MIN_DSC))
    elif tls:
        edges["E9_时序轴"] = ("样本不足", "rd179×%d 窗(需≥2)" % len(tls))
    else:
        edges["E9_时序轴"] = ("无数据", "日志无 rd179(R47 前世代核)")

    # E10 优先级谱(R48+):拉平/复别/空窗三分 + 熄火联判
    pris = [w["pri"] for w in wins if w["pri"]]
    if pris:
        ppri, base, mn, mx = pris[-1]
        if mx >= 4294967295:
            edges["E10_优先级谱"] = ("空窗哨:全机无 RUN", "min=%d max=%d(=-1 无符号形) →熄火候盘候选" % (mn, mx))
        elif mn == mx:
            edges["E10_优先级谱"] = ("通(全同级 %d)" % mn if mn == 25
                                    else "全同级 %d(衰减到底轮转候选)" % mn,
                                    "ppri=%d base=%d" % (ppri, base))
        else:
            spread = mx - mn
            if spread <= 8:
                edges["E10_优先级谱"] = ("拉平带(区分度不足)", "谱 %d-%d ppri=%d base=%d" % (mn, mx, ppri, base))
            elif spread >= 20:
                edges["E10_优先级谱"] = ("复别(梯度健康)", "谱 %d-%d ppri=%d base=%d" % (mn, mx, ppri, base))
            else:
                edges["E10_优先级谱"] = ("窄带", "谱 %d-%d" % (mn, mx))
    else:
        edges["E10_优先级谱"] = ("无数据", "日志无 rd180(R48 前世代核)")

    # E11 中断源(R51+):irq19 流量 × 盘活动(r/w) 联判
    # (arr 只被 line 19 断言重置——QEMU 盘走别的线 arr 恒涨,不能作盘死证据;
    #  真机判据第二条件用 r/w 冻结:盘真死=irq19 零+r/w 冻;QEMU 形=irq19 零+r/w 涨)
    irqs = [w["irq"] for w in wins if w["irq"]]
    if len(irqs) >= 3:
        i19s = [q[1] for q in irqs[-3:]]
        rr = [w["rump"][0] for w in wins if w["rump"]][-3:]
        rw_frozen = len(rr) == 3 and len(set(rr)) == 1
        arr_tail = [w["arr"] for w in wins if w["arr"] is not None][-3:]
        if all(v == 0 for v in i19s) and rw_frozen:
            if realhw:
                edges["E11_中断源"] = ("断:盘中断停飞", "irq19 零到达且 r 冻 %s arr=%s →上游不发/PIC-APIC mask 面" % (rr[-1] if rr else "?", arr_tail[-1] if arr_tail else "?"))
            else:
                edges["E11_中断源"] = ("真机语境待确认", "irq19 零+r 冻(QEMU 空闲同形;加 --realhw 判停飞)")
        elif any(v > 0 for v in i19s):
            edges["E11_中断源"] = ("通", "irq19 在流(末窗 %d) bm=%s/%s" % (i19s[-1], irqs[-1][2], irqs[-1][3]))
        else:
            edges["E11_中断源"] = ("QEMU 形", "irq19 恒 0 而 r/w 在流(虚拟盘不走 line 19)")
    elif irqs:
        edges["E11_中断源"] = ("样本不足", "rd182×%d 窗(需≥3)" % len(irqs))
    else:
        edges["E11_中断源"] = ("无数据", "日志无 rd182(R51 前世代核)")

    verdict = []
    e2 = edges["E2_时钟→调度"]
    if e2[0].startswith("断"):
        ign = wins[-1]["ignite"] if wins else 0
        tos = set(wins[-1]["ign_to"][-4:]) if wins else set()
        mb = wins[-1]["mblk"] if wins else None
        if ign > 0 and len(tos) == 1 and "NONE" not in tos:
            verdict.append("分岔B:换人不换事(恒切 %s)→查 quantum/优先级" % tos)
        elif ign == 0:
            verdict.append("分岔A:点火未被调(rd175s=0)→查 hardclock→ast 路径")
        if mb is not None and mb > 0:
            verdict.append("分岔C:水道淤(mblk=%d)→查 translator 死因" % mb)
        elif mb == 0 and "分岔B" not in " ".join(verdict):
            verdict.append("分岔D:内核态自旋(rd175m=0 且 run>0)→查持锁循环")
    for key in ("E7_漏斗", "E8_环形", "E9_时序轴", "E10_优先级谱", "E11_中断源"):
        st, ev = edges[key]
        if st.startswith("断") or "谱=" in st or "通(轴)而E2断" in st:
            verdict.append("%s %s(%s)" % (key, st, ev))
    # 熄火联判:E7 通(ds 塌落)+E10 空窗 = 沉底熄火候盘形(非健康)
    if (edges["E10_优先级谱"][0].startswith("空窗")
            and edges["E7_漏斗"][0] == "通"):
        verdict.append("联判:沉底熄火候盘形——ds 塌落非治愈,环睡等盘,系统 hang")
    if not verdict:
        verdict = ["主链连通(E2 通)——水火既济面,无需下一刀"]
    return edges, verdict


def main():
    ap = argparse.ArgumentParser(add_help=False)
    ap.add_argument("log")
    ap.add_argument("--from", dest="since", default=None)
    ap.add_argument("--to", dest="until", default=None)
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--realhw", action="store_true",
                    help="真机语境:irq19=0+r/w 冻判停飞(QEMU 空闲同形不误报)")
    a = ap.parse_args()
    lines = open(a.log, errors="replace").read().splitlines()
    if a.since:
        lines = [l for l in lines if l[:8] >= a.since]
    if a.until:
        lines = [l for l in lines if l[:8] <= a.until]
    wins = windows(lines)
    if not wins:
        sys.exit("无探针行(确认日志含 rd171h)")
    print("窗口数=%d (hb %d→%d)" % (len(wins), wins[0]["hb"], wins[-1]["hb"]))
    for w in wins[-6:]:
        print("  hb=%-4d census=%s rump=%s micro=%s dual=%s fn=%s pick=%s tl=%s pri=%s irq=%s"
              % (w["hb"], w["census"], w["rump"], w["micro"], w["dual"],
                 w["funnel"], w["pick"], w["tl"], w["pri"], w["irq"]))
    edges, verdict = judge(wins, realhw=a.realhw)
    print("\n== 图账连线 ==")
    for k, (st, ev) in edges.items():
        print("  %-14s %s   %s" % (k, st, ev))
    print("\n== VERDICT ==")
    for v in verdict:
        print("  " + v)
    if a.json:
        print(json.dumps({"windows": len(wins),
                          "edges": {k: v[0] for k, v in edges.items()},
                          "verdict": verdict}, ensure_ascii=False))


if __name__ == "__main__":
    main()
