#!/usr/bin/env python3
"""rd175_ledger.py —— 图账连线自动判读(水火不济勘定量具)v4。

v4 = CLI 契约改造:量具统一契约(串口役家族一致,主役只记一个形):
  rd175_ledger.py judge   <log> [--from HH:MM:SS] [--to HH:MM:SS]
                          [--hb A-B] [--windows N] [--json] [--realhw]
  rd175_ledger.py compare <logA> <logB> [--json]     # 轮间差分(B 新阳性→退1)
  rd175_ledger.py gate    <log> [--json]             # 对照边门(E1/E6,FAIL 退1)
  rd175_ledger.py selftest                           # golden 罐回归门
  (首参非子命令 = 缺省 judge,兼容 v3 调用形)

退码契约: 0=无阳性  1=阳性(断/病形)  2=未定/样本不足  3=量具自身故障
JSON 契约(单行): {"tool","windows","hb","edges":{名:{state,cls,evidence}},
                  "next_knives":[...],"exit_class"}
cls 词表: OK(通) 阳性(断/病形) 未定 不足 无数据 观测
门化纪律: gate 只挂对照边(E1/E6 必通面);判读边观察两代再议门(不过早门化)。

边判据(节点=探针读数;全部要求"计数单调/跨窗互证"已由采集面保证):
  E1 时钟→hb账     hb 序列单调递增且 ≥2 窗              通;否则=时钟面病
  E2 时钟→调度     hb 在涨 且 (t+ 或 runq) 变化率>0      通;
                   hb 涨而 t+ 冻结 且 runq 常驻 ≥3 窗   =断「火不化水」
  E3 时钟→量化     thr/t+ 序列有变化                     通;冻结佐证 E2
  E4 盘中断→盘     r/w 有增长 或 arr 重置(<60s)          通;
                   arr 持续涨且 r/w 冻结 ≥3 窗          =断「盘中断绝」
  E5 RPC           t+ 或 t- 增长                         通;双双冻结=断「水道淤」
  E6 心跳对照      rd172h ≥3 窗                          通(对照组,必通)
  E7 漏斗(R44/R45) rd177d 窗口增量 ds 对照健康基线——
                   ds≥100万/窗(健康 QEMU≈2.3万)=断「切换风暴(火空烧)」;
                   dc/ds 比值一并出账(健康≈0.14,A 病机 0.74~0.88)
  E8 环形(R46)     rd178 累计 ab/ba 差分成 Δab/Δba 谱(robust 形 v4:
                   两侧极端各 ≥2 窗才算摆动,单窗 OCR 极端不翻判)——
                   摆动(>2 与 <0.5 各≥2窗)=多任务混切环;恒 ≥5=ping-pong 候选;
                   恒 ≤0.2=排头连选;中位 0.8~2.5 且 ≥70% 在带=健康混形;
                   prev 复现计数(同针≥2=钟后首选线程复现)
  E9 时序轴(R47)   rd179 窗口增量 dr/dw/dsc 四分岔——
                   dr=0         =1s 定时环断(callout/timeout 面)
                   dr≥15 而 dw=0 =sched 线程被唤醒却未跑(饿死受害者)
                   dw≥15 而 dsc=0=救饿扫描奇偶门病
                   全通而 E2 断 =compute_prio/runq 插队面
                   (健康基线 QEMU:dr=30 dw=30 dsc=15 每窗恒定)
  E10 优先级谱(R48+) rd180 ppri/base/min/max——数值小=优先级高(NRQS=65):
                   min=max=25    =健康基线(全同级 25)
                   max≥2^32-1    =空窗哨:全机无 RUN(= -1 无符号形)
                   谱带 ≤8 档    =拉平带(区分度不足=衰减拉平病)
                   谱带 ≥20 档   =复别(梯度健康;ppri≈base=usage≈0 正常 pick)
                   空窗+E7 通    =沉底熄火候盘形(环睡等盘,系统 hang 非健康)
  E11 中断源(R51+) rd182 irq10/irq19 窗口流量——
                   irq19 恒 0 且 r/w 冻 =断:盘中断停飞(真机;--realhw 判)
                   irq19 >0             =通(盘中断在流;真机 line 19,remap 19→10)
                   irq19 恒 0 而 r/w 流 =QEMU 形(虚拟盘不走 19,观测面)
                   bm 列仅 QEMU PIIX3 布局(0xc002/0xc00a)有效;真机 ff=读错址
  E12 中断路由(R52+) rd183 IOAPIC pin19/pin10 RTE 快照——
                   p19 m=1   =断:IOAPIC mask 面(查 ioapic_toggle/mask_irq 调用面)
                   p19 vec=0 =断:RTE 未配置(查中断注册路径)
                   p19 m=0 且 vec 正常 =通:路由面完好(堵点交 E13 设备面)
                   imr=ff/ff =纯 IOAPIC 路线佐证(pic.o 不在链接图互证)
  E13 盘设备面(R53+) rd184 AHCI/PCI cmd 快照——
                   bit7 序列翻转 ≥2 次 =断:INTxDIS 拉锯(rd185 清 vs 写回手对抗;
                              查 rumpdisk 内 NetBSD pci 层 RMW)
                   pci cmd bit7=1     =断:INTx 线被禁(设备不发线中断,IOAPIC 无辜)
                   p0ie=0             =断:端口中断使能关
                   ghc 无 bit1        =断:AHCI 全局中断关
                   pci 恒 ffffffff    =QEMU 空槽形(读数无效,判读面在真机)
                   全就绪(ghc bit1+p0ie+bit7=0) =通:设备面就绪
  E14 唤醒链(R54/R55+) rd185 修刀印 + rd186 DPS 注入印——
                   dps-injected 后 irq19>0    =通:唤醒链通(中断复飞)
                   dps-injected 后 irq19 恒0×3=断:注入未触发 assert(查位序/线断点)
                   rd185 印在而 rd186 无     =修刀在位未注入(链路未全就绪,观测)
                   注入后 <3 窗              =样本不足

分岔表(E2 断时细化,rd175 世代):
  rd175s>0 且恒同 tid   → 换人不换事(quantum/优先级病)
  rd175s=0              → 点火函数未被调(hardclock→ast 路径断)
  rd175m(折中计数)>0    → 用户态在等消息(水道淤,查 translator)
  rd175m=0 且 run>0     → 内核态自旋(查持锁循环)

阈值常量出处:QEMU 攒轮基线(r46c 600s 泡 ds≈2.3万/dc≈3300/ab:ba≈1.8;
r47a-c dr=30/dw=30/dsc=15)与 A 机 #17/#18 实测(ds≈5630万/窗)。
绝对值面遵相机位混律:凡差分出负值(计数不单调)即弃该窗并标注 OCR-疑。

v4 演进纪律:探针=schema 数据(PROBES 表),边=注册表(EDGES 表);
新世代(R53+)加数据行+golden 罐例,不改判读机械。判读是过滤器不是定理:
阳性词只给「查什么」的下一刀,不给「是什么」的结论(结论归勘定役)。
"""
import argparse
import json
import re
import sys

# ---------- L3 探针 schema(数据面;新探针加一行) ----------
# (key, regex, 字段表[(组号,名,cast)], 观测面?)
PROBES = [
    ("census", r"rd173c: t\+=(\d+) t-=(\d+) mr=(\d+)",
     [(1, "t_add", int), (2, "t_del", int), (3, "mr", int)], False),
    ("rump", r"rd172h: hb=\d+ ro=(-?\d+) wo=(-?\d+) peak=(\d+) r=(\d+) w=(\d+) op=(\d+) of=(\d+)",
     [(4, "r", int), (5, "w", int), (6, "op", int), (7, "of", int)], False),
    ("micro", r"rd174: tasks=(\d+) thr=(\d+) run=(\d+) wait=(\d+) susp=(\d+) runq=(\d+)",
     [(1, "tasks", int), (2, "thr", int), (3, "run", int), (6, "runq", int)], False),
    ("ignite", r"rd175s: csw=(\d+) to=(0x[0-9a-f]+|NONE)",
     [(1, "csw", int), (2, "to", str)], True),   # 观测面特殊:to 序列另收(见 windows)
    ("mq", r"rd175m: mblk=(\d+) mblknow=(\d+)",
     [(1, "mblk", int), (2, "mblknow", int)], False),
    ("slow", r"rd175: req=(\d+) rq=(\d+) (?:m|n)send=(\d+) (?:m|n)?wait=(\d+)",
     [(1, "req", int), (2, "rq", int)], True),   # 仅观测(无边消费,候边)
    ("dual", r"rd176: lq=(\d+) pq=(\d+) hit=(\d+)",
     [(1, "lq", int), (2, "pq", int), (3, "hit", int)], True),  # 仅观测(候边)
    ("funnel", r"rd177d: ds=(\d+) dsh=(\d+) dc=(\d+)",
     [(1, "ds", int), (2, "dsh", int), (3, "dc", int)], False),
    ("pick", r"rd178: ab=(\d+) ba=(\d+) prev=(0x[0-9a-f]+)",
     [(1, "ab", int), (2, "ba", int), (3, "prev", str)], False),
    ("tl", r"rd179: dr=(\d+) dw=(\d+) dsc=(\d+) ptask=(0x[0-9a-f]+)",
     [(1, "dr", int), (2, "dw", int), (3, "dsc", int), (4, "ptask", str)], False),
    ("pri", r"rd180: ppri=(\d+) base=(\d+) min=(\d+) max=(\d+)",
     [(1, "ppri", int), (2, "base", int), (3, "min", int), (4, "max", int)], False),
    ("irq", r"rd182: irq10=(\d+) irq19=(\d+) bm=([0-9a-fA-F]+)/([0-9a-fA-F]+)",
     [(1, "irq10", int), (2, "irq19", int), (3, "bm1", str), (4, "bm2", str)], False),
    ("apic", r"rd183: p19 vec=([0-9a-fA-F]+) m=(\d) t=(\d) p=(\d) dm=(\d) d=([0-9a-fA-F]+)"
             r" \| p10 vec=([0-9a-fA-F]+) m=(\d) \| imr=([0-9a-fA-F]+)/([0-9a-fA-F]+)",
     [(1, "p19_vec", str), (2, "p19_m", int), (3, "p19_t", int), (4, "p19_p", int),
      (5, "p19_dm", int), (6, "p19_d", str), (7, "p10_vec", str), (8, "p10_m", int),
      (9, "imr1", str), (10, "imr2", str)], False),
    ("ahci", r"rd184: ghc=([0-9a-fA-F]+) p0is=([0-9a-fA-F]+) p0ie=([0-9a-fA-F]+)"
             r" p0cmd=([0-9a-fA-F]+) p0ci=([0-9a-fA-F]+) pci=([0-9a-fA-F]+)",
     [(1, "ghc", str), (2, "p0is", str), (3, "p0ie", str),
      (4, "p0cmd", str), (5, "p0ci", str), (6, "pci", str)], False),
    ("wake185", r"rd185: p0 is=([0-9a-fA-F]+) ie=([0-9a-fA-F]+) -> cleared/set",
     [(1, "is", str), (2, "ie", str)], False),
    ("wake186", r"rd186: dps-injected serr=([0-9a-fA-F]+)",
     [(1, "serr", str)], False),
]
HB = re.compile(r"rd171h: hb=(\d+) pend=(-?\d+) unack=(-?\d+) arr=(\d+)")
PROBES = [(k, re.compile(rx), f, o) for k, rx, f, o in PROBES]

# 阈值常量(出处见 docstring;语境分档候令:realhw 档待真机基线)
STORM_DS = 1_000_000      # 窗口选择数 ≥1M = 风暴(健康≈2.3万,A 病机≈5630万)
HEALTHY_DS_MAX = 100_000  # 健康上界(QEMU 启动期峰值之下)
HEALTHY_DC_DS = 0.30      # dc/ds 健康上界(QEMU≈0.14,A 病机 0.74~0.88)
TL_MIN_DR, TL_MIN_DW, TL_MIN_DSC = 15, 15, 7  # 时序轴通的下界(健康 30/30/15)
MAX_U32 = 4294967295      # E10 空窗哨(max=-1 无符号形)
GATE_EDGES = ["E1_时钟→hb账", "E6_心跳对照"]   # 对照边门(必通面)


# ---------- 解析:行 → 窗账 ----------
def windows(lines, win_secs=30.0):
    """按 hb(10s 粒)分窗;每窗聚合各探针的末值(瞬时字段观测面,均值化候令)。"""
    wins = []
    cur = None
    for line in lines:
        m = HB.search(line)
        if m:
            hb = int(m.group(1))
            if cur is None or hb >= cur["hb"] + win_secs / 10:
                cur = {"hb": hb, "arr": int(m.group(4)),
                       "ign_to": [], "ignite": 0}
                for k, _rx, _f, _o in PROBES:
                    cur[k] = None
                cur["ignite"] = 0   # rd175s 为窗口级特殊字段(观测面 None 圈之后归零)
                wins.append(cur)
            cur["arr"] = int(m.group(4))
        for k, rx, fields, _obs in PROBES:
            m = rx.search(line)
            if m and cur is not None:
                cur[k] = {name: cast(m.group(i)) for i, name, cast in fields}
        # rd175s 特殊:to 序列跨行收(分岔表「恒同 tid」判据的原料)
        m2 = IGNITE_RX.search(line)
        if m2 and cur is not None:
            cur["ignite"] = int(m2.group(1))
            cur["ign_to"].append(m2.group(2))
    return wins


IGNITE_RX = re.compile(r"rd175s: csw=(\d+) to=(0x[0-9a-f]+|NONE)")


def series(wins, key, field):
    """跨窗序列(缺窗跳过)。"""
    return [w[key][field] for w in wins if w.get(key)]


def monotone(seq):
    return all(b >= a for a, b in zip(seq, seq[1:]))


def frozen(seq, n=3):
    """序列最后 n 个值全相等 = 冻结(样本不足返回 False,由样本臂兜)。"""
    tail = [v for v in seq if v is not None][-n:]
    return len(tail) == n and len(set(tail)) == 1


def deltas(seq):
    """相邻窗差分;负增量(计数倒退=OCR 位混)弃为 None。"""
    return [b - a if b >= a else None for a, b in zip(seq, seq[1:])]


# ---------- L3 边注册表(每边 fn(wins, edges, realhw) -> (state, evidence, cls, knife)) ----------
# cls 词表: OK 阳性 未定 不足 无数据 观测


def _insufficient(state_need, have):
    return ("样本不足", "需 %s,得 %d" % (state_need, have), "不足", None)


def e1_clock_hb(wins, edges, realhw):
    hbs = [w["hb"] for w in wins]
    if len(hbs) < 2:
        return _insufficient("hb", len(hbs))
    if monotone(hbs):
        return ("通", "hb=%s 单调" % (hbs[-3:],), "OK", None)
    return ("断:时钟面病(hb 倒退)", "hb=%s" % (hbs[-6:],), "阳性",
            "查 hardclock 心跳自增路径")


def e2_clock_sched(wins, edges, realhw):
    tp = series(wins, "census", "t_add")
    runq = series(wins, "micro", "runq")
    hbs = [w["hb"] for w in wins]
    if len(tp) < 3 or len(runq) < 3:
        return _insufficient("census/micro", min(len(tp), len(runq)))
    hb_up = monotone(hbs)
    prog = (not frozen(tp)) or runq[-1] == 0
    if hb_up and prog:
        return ("通", "t+=%s runq=%s" % (tp[-3:], runq[-3:]), "OK", None)
    if hb_up and frozen(tp) and all(v > 0 for v in runq[-3:]):
        return ("断:火不化水", "t+ 冻 %s 且 runq 常驻 %s" % (tp[-3:], runq[-3:]),
                "阳性", "走分岔表(rd175s/rd175m)")
    return ("未定", "t+=%s runq=%s(hb_up=%s)" % (tp[-3:], runq[-3:], hb_up),
            "未定", None)


def e3_quant(wins, edges, realhw):
    thr = series(wins, "micro", "thr")
    tp = series(wins, "census", "t_add")
    if len(thr) < 3 and len(tp) < 3:
        return _insufficient("micro/census", max(len(thr), len(tp)))
    if not frozen(thr) or not frozen(tp):
        return ("通", "thr=%s" % (thr[-3:],), "OK", None)
    return ("冻结(佐证E2)", "thr 冻 %s" % (thr[-3:],), "观测", None)


def e4_disk(wins, edges, realhw):
    r = series(wins, "rump", "r")
    w = series(wins, "rump", "w")
    arr = [x["arr"] for x in wins]
    if len(r) < 3:
        return _insufficient("rump", len(r))
    if (not frozen(r)) or (not frozen(w)) or (arr and arr[-1] < 60):
        return ("通", "r=%s w=%s arr=%s" % (r[-2:], w[-2:], arr[-2:]), "OK", None)
    if all(b > a for a, b in zip(arr, arr[1:])) and frozen(r) and frozen(w):
        if realhw:
            return ("断:盘中断绝", "arr 涨至 %s, r/w 冻" % arr[-1], "阳性",
                    "查盘中断到达面(mask/断言重置)")
        return ("空闲语境待确认", "arr 涨 r/w 冻(QEMU boot 后空闲同形;--realhw 判断)",
                "未定", None)
    return ("未定", "r=%s w=%s arr=%s" % (r[-2:], w[-2:], arr[-2:]), "未定", None)


def e5_rpc(wins, edges, realhw):
    tp = series(wins, "census", "t_add")
    td = series(wins, "census", "t_del")
    if len(tp) < 3:
        return _insufficient("census", len(tp))
    if not frozen(tp) or not frozen(td):
        return ("通", "t+末%s t-末%s" % (tp[-1:], td[-1:]), "OK", None)
    if not realhw:
        return ("空闲语境待确认", "t+冻 t-冻(QEMU 空闲同形;--realhw 判断)", "未定", None)
    return ("断:水道淤(候选)", "t+冻%s t-冻%s" % (tp[-1:], td[-1:]), "阳性",
            "查 translator 死因/RPC 应答面")


def e6_control(wins, edges, realhw):
    n = len([w for w in wins if w.get("rump")])
    if n < 3:
        return _insufficient("rd172h", n)
    return ("通", "rd172h×%d" % n, "OK", None)


def e7_funnel(wins, edges, realhw):
    fn = [w["funnel"] for w in wins if w.get("funnel")]
    if not fn:
        return ("无数据", "日志无 rd177d(R44 前世代核)", "无数据", None)
    last = fn[-1]
    ds, dc = last["ds"], last["dc"]
    ratio = (dc / ds) if ds else 0.0
    e2_cls = (edges.get("E2_时钟→调度") or {}).get("cls", "")
    if ds >= STORM_DS and e2_cls == "阳性":
        return ("断:切换风暴(火空烧)", "ds=%d/窗=%.0f×健康上限 dc/ds=%.2f"
                % (ds, ds / HEALTHY_DS_MAX, ratio), "阳性",
                "查调度选择面空转(hb 涨而无实质进展)")
    if ds <= HEALTHY_DS_MAX:
        return ("通", "ds=%d dc/ds=%.2f" % (ds, ratio), "OK", None)
    return ("未定", "ds=%d dc/ds=%.2f(中间带,看 E2)" % (ds, ratio), "未定", None)


def e8_ring(wins, edges, realhw):
    picks = [w["pick"] for w in wins if w.get("pick")]
    if len(picks) < 3:
        return _insufficient("rd178", len(picks))
    dabs = deltas([p["ab"] for p in picks])
    dbas = deltas([p["ba"] for p in picks])
    ratios = [(a / b if (a is not None and b is not None and b > 0) else None)
              for a, b in zip(dabs, dbas)]
    valid = [x for x in ratios if x is not None]
    prevs = [p["prev"] for p in picks]
    recur = max(prevs.count(p) for p in set(prevs))
    ev = "Δab/Δba=%s prev复现=%d/%d针" % (
        ["%.1f" % x if x is not None else "OCR?" for x in ratios][-4:],
        recur, len(set(prevs)))
    if len(valid) < 2:
        return ("混形未钉", "OCR 弃窗后样本不足;%s" % ev, "未定", None)
    hi = sum(1 for x in valid if x > 2.0)
    lo = sum(1 for x in valid if x < 0.5)
    if hi >= 2 and lo >= 2:
        return ("谱=摆动谱=多任务混切环", ev, "阳性",
                "查多任务混切环(sched 轮转面)")
    if all(x >= 5.0 for x in valid):
        return ("谱=恒跨任务互切(IPC ping-pong 候选)", ev, "阳性",
                "查任务对互切(IPC 通道)")
    if all(x <= 0.2 for x in valid):
        return ("谱=排头连选", ev, "阳性", "查排头线程连选(优先级衰减面)")
    vs = sorted(valid)
    med = vs[len(vs) // 2]
    inband = sum(1 for x in valid if 0.8 <= x <= 2.5)
    if 0.8 <= med <= 2.5 and inband >= 0.7 * len(valid):
        return ("谱=健康混形(QEMU 基线带≈1.8)", ev, "OK", None)
    return ("混形未钉(需更多窗)", ev, "未定", None)


def e9_timeline(wins, edges, realhw):
    tls = [w["tl"] for w in wins if w.get("tl")]
    if len(tls) < 2:
        return _insufficient("rd179", len(tls))
    last = tls[-1]
    dr, dw, dsc = last["dr"], last["dw"], last["dsc"]
    e2_cls = (edges.get("E2_时钟→调度") or {}).get("cls", "")
    if dr == 0:
        return ("断:1s定时环断", "dr=0 →查 callout/timeout 面", "阳性",
                "查 callout/timeout 面")
    if dr >= TL_MIN_DR and dw == 0:
        return ("断:sched线程饿死", "dr=%d 而 dw=0 →环吃掉调度线程自身" % dr,
                "阳性", "查 sched 线程唤醒后未跑面")
    if dw >= TL_MIN_DW and dsc == 0:
        return ("断:救饿扫描奇偶门", "dw=%d 而 dsc=0" % dw, "阳性",
                "查救饿扫描奇偶门")
    if dr >= TL_MIN_DR and dw >= TL_MIN_DW and dsc >= TL_MIN_DSC:
        if e2_cls == "阳性":
            return ("通(轴)而E2断", "dr=%d dw=%d dsc=%d →病在 compute_prio/runq 插队面"
                    % (dr, dw, dsc), "阳性", "查 compute_prio/runq 插队面")
        return ("通", "dr=%d dw=%d dsc=%d" % (dr, dw, dsc), "OK", None)
    return ("未定", "dr=%d dw=%d dsc=%d(阈值 %d/%d/%d)"
            % (dr, dw, dsc, TL_MIN_DR, TL_MIN_DW, TL_MIN_DSC), "未定", None)


def e10_priority(wins, edges, realhw):
    pris = [w["pri"] for w in wins if w.get("pri")]
    if not pris:
        return ("无数据", "日志无 rd180(R48 前世代核)", "无数据", None)
    last = pris[-1]
    ppri, base, mn, mx = last["ppri"], last["base"], last["min"], last["max"]
    if mx >= MAX_U32:
        return ("空窗哨:全机无 RUN", "min=%d max=%d(=-1 无符号形) →熄火候盘候选"
                % (mn, mx), "阳性", "与 E7 联判(沉底熄火候盘形)")
    if mn == mx:
        if mn == 25:
            return ("通(全同级 25)", "ppri=%d base=%d" % (ppri, base), "OK", None)
        return ("全同级 %d(衰减到底轮转候选)" % mn, "ppri=%d base=%d" % (ppri, base),
                "阳性", "查优先级衰减面")
    spread = mx - mn
    if spread <= 8:
        return ("拉平带(区分度不足)", "谱 %d-%d ppri=%d base=%d" % (mn, mx, ppri, base),
                "阳性", "查衰减拉平病")
    if spread >= 20:
        return ("复别(梯度健康)", "谱 %d-%d ppri=%d base=%d" % (mn, mx, ppri, base), "OK", None)
    return ("窄带", "谱 %d-%d" % (mn, mx), "未定", None)


def e11_irqsrc(wins, edges, realhw):
    irqs = [w["irq"] for w in wins if w.get("irq")]
    if len(irqs) < 3:
        return _insufficient("rd182", len(irqs))
    i19s = [q["irq19"] for q in irqs[-3:]]
    rr = series(wins, "rump", "r")[-3:]
    rw_frozen = len(rr) == 3 and len(set(rr)) == 1
    if all(v == 0 for v in i19s) and rw_frozen:
        if realhw:
            return ("断:盘中断停飞", "irq19 零到达且 r 冻 %s →上游不发/PIC-APIC mask 面"
                    % (rr[-1] if rr else "?"), "阳性",
                    "查上游不发/PIC-APIC mask 面(真机)")
        return ("真机语境待确认", "irq19 零+r 冻(QEMU 空闲同形;--realhw 判停飞)",
                "未定", None)
    if any(v > 0 for v in i19s):
        return ("通", "irq19 在流(末窗 %d) bm=%s/%s"
                % (i19s[-1], irqs[-1]["bm1"], irqs[-1]["bm2"]), "OK", None)
    return ("QEMU 形", "irq19 恒 0 而 r/w 在流(虚拟盘不走 line 19,观测面)",
            "观测", None)


def e12_apic_route(wins, edges, realhw):
    aps = [w["apic"] for w in wins if w.get("apic")]
    if not aps:
        return ("无数据", "日志无 rd183(R52 前世代核)", "无数据", None)
    last = aps[-1]
    if last["p19_m"] == 1:
        return ("断:IOAPIC p19 mask 面", "vec=%s m=1 →pin 被屏蔽" % last["p19_vec"],
                "阳性", "查 ioapic_toggle/mask_irq 调用面")
    if int(last["p19_vec"], 16) == 0:
        return ("断:RTE 未配置", "vec=0 m=%d →注册路径断" % last["p19_m"], "阳性",
                "查中断注册路径(device intr 请求面)")
    return ("通(路由面完好)", "p19 vec=%s m=0 imr=%s/%s(路由无辜,堵点交 E13 设备面)"
            % (last["p19_vec"], last["imr1"], last["imr2"]), "OK", None)


def e13_ahci_dev(wins, edges, realhw):
    ahs = [w["ahci"] for w in wins if w.get("ahci")]
    if not ahs:
        return ("无数据", "日志无 rd184(R53 前世代核)", "无数据", None)
    cmds = [int(q["pci"], 16) & 0xffff for q in ahs]
    if all(c == 0xffff for c in cmds):
        return ("QEMU 空槽形(读数无效)",
                "pci cmd=ffff →00:1f.2 无设备(-M pc PIIX3),判读面在真机",
                "观测", None)
    last = ahs[-1]
    ghc = int(last["ghc"], 16)
    ie = int(last["p0ie"], 16)
    bit7s = [bool(c & 0x0080) for c in cmds]   # INTxDIS=cmd bit7=0x80(0x100 是 bit8=SERR#)
    flips = sum(1 for a, b in zip(bit7s, bit7s[1:]) if a != b)
    ev = "bit7 序列 %s(pci cmd=%04x p0ie=%s ghc=%s)" % (
        "".join("1" if b else "0" for b in bit7s), cmds[-1], last["p0ie"], last["ghc"])
    if flips >= 2:
        return ("断:INTxDIS 拉锯", ev + " →rd185 清 vs 写回手对抗", "阳性",
                "查写回手(rumpdisk 内 NetBSD pci 层 RMW)")
    if bit7s[-1]:
        return ("断:INTx 线被禁", ev + " →设备不发线中断(IOAPIC 无辜,见 E12)",
                "阳性", "查 PCI cmd 写手(rumpdisk init/BIOS 遗产)")
    if ie == 0:
        return ("断:端口中断使能关", ev + " →完成事件不触发中断", "阳性",
                "查 PxIE 写面(rumpdisk/ahcisata)")
    if not (ghc & 0x2):
        return ("断:AHCI 全局中断关", ev + " →ghc 无 bit1", "阳性", "查 GHC.IE 写面")
    return ("通(设备面就绪)", ev, "OK", None)


def e14_wake(wins, edges, realhw):
    has186 = any(w.get("wake186") for w in wins)
    has185 = any(w.get("wake185") for w in wins)
    if not (has185 or has186):
        return ("无数据", "日志无 rd185/rd186(R54 前世代核)", "无数据", None)
    if not has186:
        return ("修刀在位未注入", "rd185 印在而 rd186 无(链路未全就绪或 R54 世代)",
                "观测", None)
    idx = next(i for i, w in enumerate(wins) if w.get("wake186"))
    after = [w["irq"] for w in wins[idx:] if w.get("irq")]
    i19 = [q["irq19"] for q in after]
    if any(v > 0 for v in i19):
        return ("通(唤醒链通)", "dps-injected 后 irq19=%s →中断复飞" % i19, "OK", None)
    if len(i19) >= 3:
        return ("断:注入未触发 assert", "dps-injected 后 irq19 恒 0(%s)" % i19,
                "阳性", "查注入面(PxIS 位序/INTx assert 条件)")
    return ("注入后样本不足", "仅 %d 窗,候更多窗" % len(i19), "不足", None)


EDGES = [
    ("E1_时钟→hb账", e1_clock_hb),
    ("E2_时钟→调度", e2_clock_sched),
    ("E3_量化记账", e3_quant),
    ("E4_盘中断→盘", e4_disk),
    ("E5_RPC", e5_rpc),
    ("E6_心跳对照", e6_control),
    ("E7_漏斗", e7_funnel),
    ("E8_环形", e8_ring),
    ("E9_时序轴", e9_timeline),
    ("E10_优先级谱", e10_priority),
    ("E11_中断源", e11_irqsrc),
    ("E12_中断路由", e12_apic_route),
    ("E13_盘设备面", e13_ahci_dev),
    ("E14_唤醒链", e14_wake),
]


def branch_table(wins, edges):
    """E2 断时细化分岔(rd175 世代);返回判词行集。"""
    out = []
    e2 = edges["E2_时钟→调度"]
    if not e2["cls"] == "阳性" or not e2["state"].startswith("断"):
        return out
    last = wins[-1] if wins else {}
    ign = last.get("ignite", 0)
    tos = set(last.get("ign_to", [])[-4:])
    mb = (last.get("mq") or {}).get("mblk") if last.get("mq") else None
    micro = last.get("micro") or {}
    flags = set()
    if ign > 0 and len(tos) == 1 and "NONE" not in tos:
        out.append("分岔B:换人不换事(恒切 %s)→查 quantum/优先级" % tos)
        flags.add("B")
    elif ign == 0:
        out.append("分岔A:点火未被调(rd175s=0)→查 hardclock ast 路径")
        flags.add("A")
    if mb is not None and mb > 0:
        out.append("分岔C:水道淤(mblk=%d)→查 translator 死因" % mb)
        flags.add("C")
    elif mb == 0 and "B" not in flags and micro.get("run", 0) > 0:
        out.append("分岔D:内核态自旋(rd175m=0 且 run>0)→查持锁循环")
        flags.add("D")
    return out


def joint_verdict(edges):
    """跨边联判:熄火候盘形(E7 通 × E10 空窗)。"""
    out = []
    if (edges["E10_优先级谱"]["cls"] == "阳性"
            and edges["E10_优先级谱"]["state"].startswith("空窗")
            and edges["E7_漏斗"]["state"] == "通"):
        out.append("联判:沉底熄火候盘形——ds 塌落非治愈,环睡等盘,系统 hang")
    return out


def judge(wins, realhw=False):
    edges = {}
    for name, fn in EDGES:
        state, ev, cls, knife = fn(wins, edges, realhw)
        edges[name] = {"state": state, "evidence": ev, "cls": cls,
                       "knife": knife}
    knives = [e["knife"] for e in edges.values() if e["knife"]]
    verdict = branch_table(wins, edges)
    knives += [v.split("→")[-1].strip() for v in verdict if "→" in v]
    verdict += joint_verdict(edges)
    for name, e in edges.items():
        if e["cls"] == "阳性":
            verdict.append("%s %s(%s)" % (name, e["state"], e["evidence"]))
    if not verdict:
        verdict = ["主链连通(E2 通)——水火既济面,无需下一刀"]
    return edges, verdict, knives


def classify(edges, gated=False):
    """退码类别:OK/阳性/未定/不足/故障。
    gated=True(门形):对照边(E1/E6)全 OK 才放行,否则=阳性(FAIL 退1)。"""
    names = GATE_EDGES if gated else list(edges.keys())
    cls_set = {edges[n]["cls"] for n in names if n in edges}
    if not cls_set or cls_set == {"无数据"}:
        return "故障"
    if gated:
        return "OK" if cls_set == {"OK"} else "阳性"
    if "阳性" in cls_set:
        return "阳性"
    if cls_set & {"未定", "不足"}:
        return "未定"
    return "OK"


EXIT_OF = {"OK": 0, "阳性": 1, "未定": 2, "不足": 2, "故障": 3}


def run_judge(lines, realhw=False, win_secs=30.0, hb_slice=None):
    wins = windows(lines, win_secs)
    if hb_slice:
        lo, hi = hb_slice
        wins = [w for w in wins if lo <= w["hb"] <= hi]
    if not wins:
        return None
    edges, verdict, knives = judge(wins, realhw)
    exit_cls = classify(edges)
    return wins, edges, verdict, knives, exit_cls


def render(wins, edges, verdict, knives, exit_cls, nwin=6):
    out = []
    out.append("窗口数=%d (hb %d→%d)" % (len(wins), wins[0]["hb"], wins[-1]["hb"]))
    for w in wins[-nwin:]:
        out.append("  hb=%-4d census=%s rump=%s micro=%s dual=%s fn=%s pick=%s tl=%s pri=%s irq=%s"
                   % (w["hb"], w["census"], w["rump"], w["micro"], w["dual"],
                      w["funnel"], w["pick"], w["tl"], w["pri"], w["irq"]))
    out.append("")
    out.append("== 图账连线 ==")
    for name, _fn in EDGES:
        e = edges[name]
        out.append("  %-14s [%s] %s   %s" % (name, e["cls"], e["state"], e["evidence"]))
    out.append("")
    out.append("== VERDICT(退码类别=%s) ==" % exit_cls)
    for v in verdict:
        out.append("  " + v)
    if knives:
        out.append("== 下一刀(查什么,结论归勘定役) ==")
        for k in knives:
            out.append("  - " + k)
    return "\n".join(out)


def to_json(wins, edges, verdict, knives, exit_cls):
    return json.dumps({"tool": "rd175_ledger v4", "windows": len(wins),
                       "hb": [wins[0]["hb"], wins[-1]["hb"]],
                       "edges": {k: {"state": e["state"], "cls": e["cls"],
                                     "evidence": e["evidence"]}
                                 for k, e in edges.items()},
                       "next_knives": knives, "verdict": verdict,
                       "exit_class": exit_cls}, ensure_ascii=False)


def load_lines(path, since=None, until=None, hb_slice=None):
    with open(path, errors="replace") as f:
        lines = f.read().splitlines()
    if since or until:
        stamped = sum(1 for l in lines[:100] if l[:2].isdigit() and l[2] == ":")
        if stamped < 30:
            print("警告: 日志行首似无 HH:MM:SS 时间戳,--from/--to 按行首 8 字符切可能错滤",
                  file=sys.stderr)
    if since:
        lines = [l for l in lines if l[:8] >= since]
    if until:
        lines = [l for l in lines if l[:8] <= until]
    return lines, hb_slice


# ---------- L4 golden 罐(回归门;判据/机械改动必过) ----------
def _mklog(wins_spec):
    """wins_spec: 每窗 dict(hb,census,rump,micro,funnel,pick,tl,pri,irq,ignite,mq,arr)"""
    lines = []
    for spec in wins_spec:
        arr = spec.get("arr", 0)
        lines.append("rd171h: hb=%d pend=0 unack=0 arr=%d" % (spec["hb"], arr))
        if "census" in spec:
            lines.append("rd173c: t+=%d t-=%d mr=0" % spec["census"])
        if "rump" in spec:
            r = spec["rump"]
            lines.append("rd172h: hb=%d ro=0 wo=0 peak=0 r=%d w=%d op=0 of=0"
                         % (spec["hb"], r[0], r[1]))
        if "micro" in spec:
            m = spec["micro"]
            lines.append("rd174: tasks=65 thr=%d run=%d wait=0 susp=0 runq=%d"
                         % (m[0], m[1], m[2]))
        if "ignite" in spec:
            lines.append("rd175s: csw=%d to=%s" % spec["ignite"])
        if "mq" in spec:
            lines.append("rd175m: mblk=%d mblknow=0" % spec["mq"])
        if "funnel" in spec:
            lines.append("rd177d: ds=%d dsh=0 dc=%d" % spec["funnel"])
        if "pick" in spec:
            p = spec["pick"]
            lines.append("rd178: ab=%d ba=%d prev=0x%d" % p)
        if "tl" in spec:
            lines.append("rd179: dr=%d dw=%d dsc=%d ptask=0x10" % spec["tl"])
        if "pri" in spec:
            lines.append("rd180: ppri=25 base=25 min=%d max=%d" % spec["pri"])
        if "irq" in spec:
            lines.append("rd182: irq10=0 irq19=%d bm=ff/ff" % spec["irq"])
        if "apic" in spec:
            a = spec["apic"]
            lines.append("rd183: p19 vec=%02x m=%d t=1 p=1 dm=0 d=00 | p10 vec=3a m=%d"
                         " | imr=ff/ff" % (a[1], a[0], a[2]))
        if "ahci" in spec:
            h = spec["ahci"]          # (pci, p0ie, ghc)
            lines.append("rd184: ghc=%08x p0is=00000000 p0ie=%08x p0cmd=00044016"
                         " p0ci=00000000 pci=%08x" % (h[2], h[1], h[0]))
        if "wake185" in spec:
            lines.append("rd185: p0 is=%08x ie=%08x -> cleared/set" % spec["wake185"])
        if "wake186" in spec:
            lines.append("rd186: dps-injected serr=%08x" % spec["wake186"])
    return lines


def _std(wins_spec):
    """通态底板:逐窗递进的健康序列。"""
    out = []
    ab = ba = tp = td = r = w = 0
    for i, extra in enumerate(wins_spec):
        hb = 3 * (i + 1)
        tp += 5
        td += 2
        r += 10
        w += 4
        ab += 18
        ba += 10
        d = {"hb": hb, "arr": 0, "census": (tp, td), "rump": (r, w),
             "micro": (30, 2, 0), "funnel": (23000, 3300), "pick": (ab, ba, 16),
             "tl": (30, 30, 15), "pri": (25, 25), "irq": 5,
             "apic": (0, 0x43, 1), "ahci": (0x02b00007, 0x3f, 0x2)}
        d.update(extra)
        out.append(d)
    return out


GOLDEN = []


def _case(name, wins_spec, expect_exit, expect_edges=None, gated=False):
    GOLDEN.append({"name": name, "wins": wins_spec, "exit": expect_exit,
                   "edges": expect_edges or {}, "gated": gated})


_case("通态-六窗水火既济", _std([{} for _ in range(6)]), "OK",
      {"E2_时钟→调度": "通", "E7_漏斗": "通", "E9_时序轴": "通", "E10_优先级谱": "通"})
_case("断态-火不化水+分岔B",
      _std([{"census": (100, 50), "micro": (30, 2, 65), "ignite": (500, "0x123"),
             "mq": 0, "tl": (30, 30, 15)} for _ in range(6)]), "阳性",
      {"E2_时钟→调度": "断", "E5_RPC": "断", "E9_时序轴": "通(轴)而E2断"})
_case("样本不足-两窗", _std([{} for _ in range(2)]), "未定",
      {"E2_时钟→调度": "样本不足", "E5_RPC": "样本不足", "E6_心跳对照": "样本不足"})
_case("E7-切换风暴(A机病形)",
      _std([{"census": (100, 50), "micro": (30, 2, 65), "funnel": (56300000, 48000000)}
            for _ in range(6)]), "阳性",
      {"E7_漏斗": "断"})
_case("E8-摆动谱(两侧极端各≥2窗)",
      _std([{"pick": (10, 10, 16)}, {"pick": (50, 12, 16)},   # Δ 20.0(hi)
            {"pick": (54, 50, 16)}, {"pick": (94, 52, 16)},   # Δ 0.105(lo) / 20.0(hi)
            {"pick": (96, 90, 16)}, {"pick": (136, 92, 16)}]), "阳性",
      {"E8_环形": "摆动"})
_case("E9-dr0-定时环断",
      _std([{"tl": (0, 0, 0)} for _ in range(6)]), "阳性",
      {"E9_时序轴": "断"})
_case("E10-空窗+E7通=熄火联判",
      _std([{"pri": (0, MAX_U32)} for _ in range(6)]), "阳性",
      {"E10_优先级谱": "空窗"})
_case("gate-对照边样本不足", _std([{} for _ in range(2)]), "阳性",
      {"E6_心跳对照": "样本不足"}, gated=True)
_case("E12-p19 mask 面", _std([{"apic": (1, 0x43, 1)} for _ in range(6)]), "阳性",
      {"E12_中断路由": "断"})
_case("E13-INTxDIS 拉锯(清/写回/再清)",
      _std([{"ahci": (0x02b00087, 0x3f, 0x2)}, {"ahci": (0x02b00007, 0x3f, 0x2)},
            {"ahci": (0x02b00087, 0x3f, 0x2)}, {"ahci": (0x02b00007, 0x3f, 0x2)},
            {"ahci": (0x02b00087, 0x3f, 0x2)}, {"ahci": (0x02b00007, 0x3f, 0x2)}]),
      "阳性", {"E13_盘设备面": "拉锯"})
_case("E13-QEMU 空槽形(读数无效不误报)",
      _std([{"ahci": (0xffffffff, 0, 0)} for _ in range(6)]), "OK",
      {"E13_盘设备面": "QEMU 空槽形"})
_case("E13-INTxDIS 置位(静态断)",
      _std([{"ahci": (0x02b00087, 0x3f, 0x2)} for _ in range(6)]), "阳性",
      {"E13_盘设备面": "断"})
_case("E14-唤醒链通(dps 后复飞)",
      _std([{}, {"wake186": 0x0, "wake185": (0x0, 0x3f), "irq": 3},
            {"irq": 5}, {"irq": 7}, {}, {}]), "OK",
      {"E14_唤醒链": "通"})
_case("E14-注入未触发(dps 后仍零×3)",
      _std([{}, {"wake186": 0x0, "irq": 0}, {"irq": 0}, {"irq": 0},
            {"irq": 0}, {"irq": 0}]),
      "阳性", {"E14_唤醒链": "断"})


def selftest():
    ok = True
    for c in GOLDEN:
        lines = _mklog(c["wins"])
        r = run_judge(lines, realhw=True)   # 罐=真机语境判读(E4/E5/E11 语境分层后断词生效)
        if r is None:
            print("[FAIL] %s: 无窗" % c["name"])
            ok = False
            continue
        _wins, edges, _v, _k, exit_cls = r
        cls = classify(edges, gated=c["gated"])
        bad = []
        if cls != c["exit"]:
            bad.append("退码 %s≠%s" % (cls, c["exit"]))
        for ename, sub in c["edges"].items():
            got = edges.get(ename, {}).get("state", "<无边>")
            if sub not in got:
                bad.append("%s[%s]∉[%s]" % (ename, sub, got))
        if bad:
            print("[FAIL] %s: %s" % (c["name"], "; ".join(bad)))
            ok = False
        else:
            print("[PASS] %s" % c["name"])
    print("SELFTEST: %s (%d 罐)" % ("PASS" if ok else "FAIL", len(GOLDEN)))
    return ok


# ---------- CLI ----------
def _split_args(argv):
    subs = {"judge", "compare", "gate", "selftest"}
    if argv and argv[0] in subs:
        return argv[0], argv[1:]
    return "judge", argv


def main(argv=None):
    argv = list(sys.argv[1:] if argv is None else argv)
    sub, rest = _split_args(argv)
    ap = argparse.ArgumentParser(prog="rd175_ledger.py", add_help=True)
    if sub == "selftest":
        sys.exit(0 if selftest() else 1)
    if sub == "gate":
        rest = ["--gate"] + rest   # gate 子命令 = judge + 门形退码(对照边 E1/E6)
    if sub == "compare":
        ap.add_argument("logA")
        ap.add_argument("logB")
        ap.add_argument("--json", action="store_true")
        a = ap.parse_args(rest)
        ra = run_judge(load_lines(a.logA)[0])
        rb = run_judge(load_lines(a.logB)[0])
        if ra is None or rb is None:
            sys.exit(3)
        _wa, ea, _va, _ka, ca = ra
        _wb, eb, _vb, _kb, cb = rb
        out = ["== 轮间差分(A→B) =="]
        new_bad = []
        for name, _fn in EDGES:
            sa, sb = ea[name]["cls"], eb[name]["cls"]
            mark = ""
            if sa != sb:
                mark = "  ← 变"
                if sb == "阳性" and sa != "阳性":
                    new_bad.append(name)
            out.append("  %-14s %s→%s %s|%s%s"
                       % (name, sa, sb, ea[name]["state"], eb[name]["state"], mark))
        print("\n".join(out))
        if a.json:
            print(json.dumps({"tool": "rd175_ledger v4 compare",
                              "new_broken": new_bad,
                              "exit_class_A": ca, "exit_class_B": cb,
                              "edgesB": {k: v["cls"] for k, v in eb.items()}},
                             ensure_ascii=False))
        sys.exit(1 if new_bad else 0)
    ap.add_argument("log")
    ap.add_argument("--from", dest="since", default=None)
    ap.add_argument("--to", dest="until", default=None)
    ap.add_argument("--hb", dest="hbrange", default=None, help="hb 切片 A-B")
    ap.add_argument("--windows", dest="nwin", type=int, default=6)
    ap.add_argument("--json", action="store_true")
    ap.add_argument("--gate", action="store_true",
                    help="门形:只按对照边(E1/E6)定退码")
    ap.add_argument("--realhw", action="store_true",
                    help="真机语境:irq19=0+r/w 冻判停飞(QEMU 空闲同形不误报)")
    a = ap.parse_args(rest)
    hb_slice = None
    if a.hbrange:
        p = a.hbrange.split("-")
        hb_slice = (int(p[0]), int(p[1]))
    try:
        lines, hb_slice = load_lines(a.log, a.since, a.until, hb_slice)
        r = run_judge(lines, realhw=a.realhw, hb_slice=hb_slice)
    except OSError as e:
        print("量具故障: %s" % e, file=sys.stderr)
        sys.exit(3)
    if r is None:
        print("量具故障: 无探针行(确认日志含 rd171h)", file=sys.stderr)
        sys.exit(3)
    wins, edges, verdict, knives, exit_cls = r
    out_cls = exit_cls
    if a.gate:
        out_cls = classify(edges, gated=True)
    print(render(wins, edges, verdict, knives, out_cls, a.nwin))
    if a.json:
        print(to_json(wins, edges, verdict, knives, out_cls))
    sys.exit(EXIT_OF[out_cls])


if __name__ == "__main__":
    main()
