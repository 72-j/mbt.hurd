---
name: hurd-upstream-watch
description: 获取 GNU Hurd 上游最新进展——bug-hurd 邮件列表归档检索、qemu-devel 补丁追踪、上游信号×本家战役读数对拍。Use when 需要查上游判词(IRQ/驱动/内核面)、给本家勘定读数找上游对照、或拉社区 roadmap/最新补丁谱。
---

# Hurd 上游进展雷达(bug-hurd 归档检索 × 本家读数对拍)

缘起:rd104「线错配机制级铁证」与 bug-hurd 2026-09 piix3 线程撞题——
本家从 QEMU 实验方向、社区从真机方向,各自打到同一机制。上游信号 =
本家判词的**独立对照源**,也是坑不重踩的前人地图。

## 一 · 核心信源(URL 形,可直接 WebFetch)

| 信源 | 形 | 用法 |
|---|---|---|
| bug-hurd 月档 | `https://lists.gnu.org/archive/html/bug-hurd/YYYY-MM/` | 目录页按日期/标题扫线程 |
| 单信页 | `.../YYYY-MM/msgNNNNN.html` | 归档内逐封直读(线程内跳转链接在页内) |
| qemu-devel 档 | `https://lists.gnu.org/archive/html/qemu-devel/YYYY-MM/` | QEMU 侧补丁(MADT/IRQ 面) |
| 上游 git | Savannah `git.savannah.gnu.org/cgit/hurd/gnumach.git`(钉面以仓 `upstream.lock` 为准) | 补丁落地态核对 |

## 二 · 三把搜索刀(按准度序)

1. **直 browse 归档(最准)**:开月档目录页,按日期或标题找关键词
   (piix3 / irq / rump / virtio …)。线程首封定题,回复链看页内
   next/previous 链接。
2. **搜索引擎(最快)**:`Michael Kelly piix3 ide disk controller bug-hurd`
   / `site:lists.gnu.org bug-hurd piix3 compat legacy IRQ` /
   `"pciide_machdep_compat_intr_establish" rump "legacy only"`——
   **函数名+错误串**双引号精确形是勘机制类线程的钥匙。
3. **补丁追踪(补充线索)**:跨列表搜 `[PATCH hurd]` / `[PATCH]
   hw/i386/...` 标题形——同一补丁常在 bug-hurd 与 qemu-devel 双发,
   双列表都要扫。

## 三 · 种子线程册(已勘实证;2026-12-11 勘定)

**piix3 IDE 真机线错配链(与本家 rd104 同题)**:

| 封 | 人/日 | 要点 |
|---|---|---|
| `2026-09/msg00031` | Michael Kelly,09-08 | 真机 piix3 ide 盘控制器报告(线程首封) |
| 同线程 | Michael Kelly,09-25 | 自写 QEMU patch:`hw/i386/pc_piix.c: Add IRQs 14,15 as MADT overrides` |
| 同线程 | Damien Zammit,09-26 | NetBSD 用 `-M q35` 绕 piix3;QEMU 缺 IRQ 14/15 的 MADT override |
| 2025-06 | Damien Zammit | `[PATCH hurd] acpi: Ignore irq 9 requests because PIIX3 ACPI is wrong` + 同名 pc_piix.c 补丁(qemu-devel) |

**2026-12 新帖(rump 中断面换械信号)**:

| 封 | 人/日 | 要点 |
|---|---|---|
| `2026-12/msg00037` | Tristan,12-04 | **x86_64 Hurd 真机(ThinkPad T400) rump hdaudio 声音跑通**——Guix rumpkernel 0-20250111;关键句:「rump's PCI code on the Hurd needs **libirqhelp**」——upstream Hurd 侧 rump PCI 中断建立已迁 **libirqhelp**(irqhelp_setup_interrupt 形,Mach 端口通知线程),本家正在动刀的 irqs 链+intrthread+sem 结构=旧世代形态 |

**对拍判词**(rd108 后修正):社区两向(真机/QEMU 模拟)与本家
rd104(install unmask irq=9 活体读数)三方同 mechanism——rump 的
compat 路径丢 legacy 上下文。本家 rd108 咬停实证:**compat 路传
下来的线号=14**(非 9)——qemu 填 9 的 PCI conf 0x3C 直读是非
compat 器件的读数;本家 install irq=9 的主人=引导链先行组件
(pci-arbiter/acpi,SCI=9 特征)。真伤在 establish 流的 arg/令牌
层(boot 期令牌律)。upstream 的 libirqhelp 迁移=本家 rd109+ 的
架构级参照(不改钉,候令)。

## 四 · 对拍归位律(上游信号 × 本家读数)

- **撞题三问**:①上游症状与本家读数是同一机制层吗(寄存器/IRQ/
  驱动/调度)?②上游判的绕法(q35 拓扑/补丁)在本家在役拓扑
  (pc+rtl8139 唯一活形)适用吗?③上游补丁落了没有(Savannah
  cgit 核)——落了 = 本家可引,没落 = 本家自家补丁队列对位候选。
- **撞题不等于免验**:社区读数 = 对照源非替身——「社区已通 ≠
  本家已通」分层律照用(AGENTS 在册);上游好话进卷必须带 URL+
  日期,勘证先行。
- **反向贡献**:本家活体读数(install unmask irq=9 ×2 类)若上游
  讨论缺环,整理成英文回帖是社区位(外发须明示,候用户令)。

## 五 · 纪律

- 上游钉面恒以仓 `upstream.lock` 为准——列表里的进展是「待升
  级信号」,动了钉 = re-test 全量(在册律);
- 归档引用格式:`bug-hurd 2026-09/msg00031(Kelly,09-08)`——
  URL+人+日期三件套,可复核;
- 本技能种子册是**快照不是正源**——每次用 §二 的刀重新拉当月
  归档核新帖,勿只吃册内旧账。
