# CHANGELOG

## 0.0.1(2026-12-05)

- **立仓**:bitbang6 新址,自 `bitbang/moonbit-hurd` 迁位。项目名
  `thy1016/moonbit-hurd`(用户勘正为准;remote gitlink `thy7/mbt.hurd`,
  双名并存)。骨架五件(AGENTS/README/spec/CHANGELOG/moon.mod 注记体,
  零依赖)+排他面预埋(.gitignore:参考树三棵/.workspace/茗篇/tmp)。
- **血统**:bitbang2 架构契约 15 律;moonmat 家族形评审(2026-12-05)
  ——分生态包不分生态仓,簇间依赖走 `/servers/*` 命名+.defs 契约,
  家族仓拆分候触发条件(spec §五)。

## 迁址并卷(2026-12-05,1da6787)

- 全树居 `moonbit-hurd/`(用户手迁);AGENTS 双卷并一(立仓契约三节
  +血统/卷位地图/门控/git 纪律 并入战役卷,436→492 行);**const.md
  常卷立**(七节工作纪律,范本 moonanthos);坑账归居律立(本仓坑账
  进本卷 AGENTS,不进主仓);涟漪修正(spec/moon.mod 邻径 ../../bitbang2)。

## S1 virtio 运力达成(2026-12-05,37 对照径终局靴)

- **三读数齐**:`config_init e=0` + 1af4 被 virtio0 认领 +
  **`ld0 at virtio0`**(features 0x10002e54 + virtqueue 1MB +
  中断挂接);wd0/wd1 照常,零 panic。
- 手写 ioconf 路线三根因全拔:①cf_loc×带 locator 接口属性空解
  引用;②cfparent_match 父驱动 cd_attrs 门;③**同版次异布局**
  (guest librump 3 月 vintage cfiattrdata +8 字段,K2 锻形定谳)。
  五靴二分 G/I/J/K1/K2 全谱 + 反汇编三证,实录 =
  `.workspace/s1_virtio_campaign_report.md`;坑账 = AGENTS vbench/S1
  节;方法论 = ming_hurd §四24/26;立项判词 = 茗篇 §13.8。


## S2 楔案定谳(2026-12-05/06,PCI-INTx 建立路径 vintage 回归)

- S2 盘线转运靴暴露楔:vbench/entry3 靴 `interrupting at pausebreak`
  (INTx 建立印)后死寂,openrc 永不到。六刀+仪器链定谳:确定性楔
  (5/5 逐字节全等;盘/器件态/时序/fstab/TCG 全排除);ahci 对照
  同楔 = **INTx 路径 vintage 级全断**(2023 同路活,回归);IRQ0=0
  时钟死城;614 异线键认线不认亲死锁环。S1 判词勘误:三读数 =
  console 行 ≤7.7s,vbench slot 从未上过用户态(对等检验:通知单
  = stock 全容)。S3 NIC 同受辖;立案 S2.5(libirqhelp/gnumach
  交界手术)候令。实录 = `.workspace/s2_wedge_campaign_report.md`;
  坑账 = AGENTS vbench/S2 节;方法论 = ming_hurd §四29-31;
  即刀即账律入 const §4。

## 定名与治理基座(2026-12-06)

- 产品名演进定名 **Fengling Domain**(项目代号 FlyDomain,曾用名
  FenglingOS;`8ed90bd`)。
- 上游钉面 `upstream.lock` 立文件(三树 commit + 工具链 + sysroot
  唯一真源,`0290fa1`);顶层补丁队列 `patches/` 立制(quilt 形制,
  立新不搬旧,`9af5c3f`)。

## 补丁首件与 README 开源脸(2026-12-07)

- `patches/gnumach/0001`(rtl8139 收包短帧下溢三修)立于队列,
  红臂判词在案,绿臂候内核交叉工具链证后转正(`71250ab`)。
- README 开源脸回灌(命名/致敬/血统明示/缘起/架构/官方用语,
  `fd88c0b`);血统明示 Linux 误伤当日修复(`f2f8081`)。

## 开源驳回案一轮修正与合规门(2026-12-08)

- 黑客松初审以「GPLv2 §1 随附副本缺位」驳回——**勘定成立**,
  当日修正:GPL-2.0 全文落仓根 `COPYING.GPL-2.0`(`6df35fb`),
  README 许可节逐句对齐盘面(五 GPL 件 + 八 BSD 件实点名),
  §2a 改件通报与无头派生件来源注补齐(`8ddf75a`)。坑账律 =
  混许可树每族许可全文必须在树,声明 ≠ 副本。
- 自动化合规审查门 compliance_audit 立制(十项审查面,FAIL 即
  阻断),纪律入 const §7(`3b299ff`);README 治理件地图行
  (`79d054b`)。

## 血统纪律(2026-12-09)

- `patches/README` 三刀:判词头增来源血统行(借道发行版的补丁
  溯上游取原补丁)、GPL-3.0-only 件禁入线、stale 边界修正
  (`f09657b`)。

## 开源驳回案二轮处置(2026-12-10)

- 二审独立驳回点 = 随仓静态 ELF(取证产物)内嵌 NetBSD 代码而
  未随附 BSD 条件 2 所需权利人声明——**勘定成立**,当日拍 A
  处置:tmp/ 88 件证据面整体出树(`3b1cb65`,判词留坑账,raw
  证据留本地,零知识损失);纪律升格 = 取证二进制零容忍入仓
  (合规门 FAIL 档)。

## 二进制分发方针与口径纪律(2026-12-10)

- README 增「二进制分发」节:仅源码分发、静态/动态双形态、
  当前不产生二进制再分发义务、将来 Releases 随附 NOTICE 与
  源码指针(`cf6b122`/`044130f`)。
- AGENTS 口径纪律一条:官方口径真源 = README,衍生件单向跟随,
  可机判口径走合规门数据面(`acce3df`)。

## 史面手术:tmp/ 史域剥除(2026-12-10)

- 判据:取证二进制零容忍律延及史面——87 blobs 4.58MB(主件
  b13-virtio-556.static 3.9MB)经四笔入史(`571ec38`/`652519e`/
  `a4e5d49`,出树笔 `3b1cb65`),两岸远端已含;公开前滤 = 唯一
  全效窗口。两正本 md5 双面全等后动刀,零知识损失;回滚底 =
  `../moonbit-hurd-pre-filter-20261210.bundle`(全量)。
- 手术:`git filter-repo --path tmp/ --invert-paths --force`——
  16 commit 换号,72 笔全保零空笔(四触点笔各有 const/AGENTS
  足迹,判词叙事保全);Dec-7 main→master 单轨役的旧 filter-repo
  元数据(already_ran)拦路实证,清障后一刀成。
- 涟漪回灌:治理件 12 号经 commit-map 机械换号(CHANGELOG/
  AGENTS/本地茗卷两件);force 双推候令——旧推送候令清单作废
  (号已全变)。

## 构建指南首件 BUILDING.md(2026-12-10)

- M1 文档套件首件从零建:sysroot 组装 → moonc 夜版重放
  (`-llvm-target i686-pc-gnu`)→ runtime 26 件编译(PASS 19/26
  判词谱)→ 目标侧静态链接,四验收判据;版本纪律一律读
  `upstream.lock` 不复述。数据面最小化入库:全链为本地运维脚本
  (`.workspace/`,不入仓)的公开誊真,不批量收编脚本。
- 涟漪:README 治理件地图立构建指南行 + 分发节「构建步骤」指针
  回加(收 044130f 前向虚指删引的回环账);文档门治理件点名表
  同步 +BUILDING.md(本地数据面)。

## 复现代打场首走(U22SEV-PROD,2026-12-10)

- 第三方视角照 `BUILDING.md` 全链首走:Ubuntu 22.04.5 纯净根 +
  **网装漂移版**工具链(0.1.20261209/rc2)+ **索引现值** sysroot
  (2.43-9)——`i686.o` 与 runtime 19/26 双绿,验收 1-3 全过
  (4 = 目标侧,候启动文档)。两维漂移下链仍走通 = re-test 律
  一次正例。
- 修刀回灌 BUILDING.md 四处:装法现径(`/install/unix.sh`;旧径
  403 实证)+ `MOON_HOME` 专径装法 + `moonc -v` 正身 + clang 14
  装法一句 + sysroot 滚动漂移注 + runtime 缺口谱勘误(**7 缺非
  6**,socket 咬 TCP_KEEPALIVE = `__GNU__` 臂族,钉/新两树同挂
  证旧谱漏计)。
- 坑账五笔回灌 AGENTS 交叉链面(10-14);WSL 代打场闲置掐机
  运维注随册。
