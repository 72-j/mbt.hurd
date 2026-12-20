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

## 复现面三证闭环与三审补齐(2026-12-11)

- 三审驳回「无 hello 源码与交叉构建入口」当日补齐:examples/hello
  入仓(`727733c`)+ scripts/ 交叉构建五件(`c88c8e4`/`db0ab3e`,
  口令环境变量注入,仓内零凭据)+ BUILDING §1/§4/§5 复现章。
- 官方镜像离线解剖勘定(debian-hurd-i386-20250807.img):开机
  自动配网六证(interfaces dhcp / S10networking / dhclient / 构建期
  租约与 syslog 全录 / resolv.conf / socket/2 被动翻译器烙印);
  实跑缺口 = PermitRootLogin 缺省拒 root 密码 + sshd restart 不真
  生效(整机 reboot = 定谳刀);§4 走通实录五段照抄形入卷。
- 三环境判词同谱全绿:DEPLOY-GATE(暖环境)/ REPRO-GATE(U22SEV
  第三方冷链)/ official-image(官方镜像第三证),均 `hi` +
  exit=0——复现面全闭环;三轮审核处置录归卷申报书 §七。

## 冻场取证八律与图账判读面(2026-12-12)

- rd113 冻场取证八律沉淀(`8cd3914`,AGENTS 坑账段):锁结构直读 /
  容器基差 / 自由栈幻影 / 等待桶普查 / TH_SUSP 舞步 / gdbserver
  攻城锤 / 重探针单飞 / 分岸律——全展开住工程手册 rd113 块。
- 图账 graphled 判读面落成(判读签名 30 词 + judge 双面律 + 状态律
  check 把守);rd114 kmsg 解剖·丢失唤醒机制定谳;rd118-119 IRQ
  递达双层根因(device_intr_ack COPY_SEND 静默丢)+ fsys_getpriv
  链断定谳;rd120 重刀-lite 全链(ds_ 双卫兵 / IRQ 链通 / bufq 单刀)。
- rd121 ENXIO 战役:**引导链贯通——amd64 自拼线自 rd110 冻结以来
  首个到 shell 的靴**(ENXIO 双层根因;全展开住手册 §rd121)。

## 持久化可靠与交付态(rd122-132,2026-12-13)

- 拍令群十役(`6a3d073`,AGENTS 坑账段):rd122 根治线(s_state
  判读相反定谳 + 干净关机自持环 CONFIRMED);rd123-124 多用户
  交付链终形 runsystem→rc→runttys→ttys→getty→login>(serial
  log 法器);rd125 认证正向活体终验(login root→bash→`id uid=0`,
  amd64 线首例)。
- rd126-127 fsck 链根治(位面标准刀 = clean 态只认停机 e2fsck 会话;
  设备链死点定谳 + 绕开形);rd128 日常面(procfs / mtab / ps 复证
  器);rd129 rd117-②③ 收口;rd131 三跑定稳——**固化判词限
  QEMU IDE 面**。
- rd130 ERANGE 根因行级定谳:ext2fs `xattr_entry_replace` size_t
  下溢,缩短 translator 记录替换必 ERANGE——上游条件触发型真 bug,
  修形候选一行挂账不部署。纪律 19-23 落册。

## 网络面交付与 ssh 自动化(2026-12-13,rd145-153 系)

- rd145-152 USB booter 制盘线(wipefs/partprobe 三件套+grub-mkimage
  prefix 硬编码根治盘序错位+GRUB console 输入损伤形=免打字绕形;
  61 笔记本 BIOS USB boot 兼容性挂账,syslinux 路重启条件)。
- rd153 系网络面全链交付:rumpnet settrans 路 wm0 全绿(64-bit DMA+
  IRQ11 delivery port 直证=战略线②第二证);devnode 桥=缺件正主
  (官方三连中间一刀);pfinet 官方四步 TCP-OK 实包;网络安装 ssh:
  apt 验签绿(keyring 档案池正源)+dpkg 簿手术+dropbear 等值替换
  (openssh-server sid libpam0g 缺=port 滞后)+passive 级联自举=
  boot 自动起栈——ssh 终验 GNU 0.9 x86_64/SSH-DELIVERY-OK
  (rd150 三问全落地)。
- 纪律 25 判词改形律落册(判词随证据修正,改判三件齐落)+悬空门
  首役立功(图账状态律实弹首拦);茗篇 hurd_net_delivery_ming.md
  (主律+七律三读法)+工具化 .workspace/hurd_ssh_setup
  (hurd_ssh_setup.mbtx,HURD-PROVISION 礼服跑 PASS,异机双隧道形)。

## 真机 AHCI 探针与 MoonBit 上机(rd154-163,2026-12-13/14)

- rd154 真机 AHCI 探针:61 机卡点钉死 `bus_space_map(0xfeb4f000)
  FAILED`=授权洞同形嫌疑;A 机 IDE 面跨机复现补位。
- rd157 MoonBit 客机簇试点;rd158-162 mig 大役一二波:解析器成形
  +CORPUS-RUN 119/119+REGEN≡DISK user 侧 byte-exact(四簇全);
  坑账七条入 AGENTS(`ebdccd6`),moon.work 形坑账四条(`3fbf037`)。
- rd163 MVP 三段全 PASS:x86_64-pc-gnu 重放+build_runtime_x64
  19/26+host cross64 静态链 1.4MB「for GNU/Hurd」ABI;step0 hello
  两行印 RC=0(**M3 ③ 之 64 位 hello 实质达成**);MVP/MVP2 两跳
  mig RPC 行为级真跑(proc_getprivports→host_reboot→kdreboot);
  孵化毕业入正树 moon.work 形(`99d6a1b`)。

## miggen 成形与 mbt-reboot 毕业链(rd164-169+接管役,2026-12-15)

- rd164 mig 三波 server 侧四切全毕=REGEN≡DISK **双侧** byte-exact;
  rd165-166 布局引擎相1+2(Layout 账数据驱动,硬表退役;限定符
  两脸 waittime/msgseqno+POLYMORPHIC 脸)。
- rd167 名实改判 mbt-poweroff→mbt-reboot(`3e4c920`:行为名诚实,
  gnumach 无 ACPI S5 掉电面挂账;const §8 名实一致律+名字阶梯;
  moon.work 成员名不随改=workspace 找不到件坑)。
- rd168 step4 盘脱小刀(`ca1b5dd`):FSCLEAN 段入状态机;结构损伤
  清零 PASS/clean 位非确定落盘=gnumach 设备缓存竞态假设挂账。
- 接管役(`f197b47`):miggen 自家桩接 mbt-reboot 链——md5 三方
  闭环(gen≡emit≡真 mig 参照件)+QEMU REBOOT: PASS 全过自家桩
  真 RPC;const §9 生成链产物安放律(`4ad3ba9`)+scripts 五件
  收编(`f6a8aa4`:build_runtime_x64/串口判读 driver×2/overlay/
  一键发车)。
- rd169 migforge 工具沉淀(tools/ 忽略区):forge/jars/list 三令
  +五件 defs 面;字节零手抄直转器;shutdown.defs 重锻 server 对
  byte-identical migref4(3324/951)。

## 真机 AHCI 深水大役(rd170-171,2026-12-15~18)

- 真机四轮勘定(`891f0a0`):61 AMD FCH IDENTIFY 死点/A 机
  piixide lost interrupt 死循环/A 机 AHCI 半败——三谱同咬 ATA
  完成中断面;rd170 重链十一发收敛账(undefined 832→0,交集法
  改名管道+MIG -x c+objcopy 用户侧改名)。
- 段手术+修形刀(`3939190`/`d073a85`):rd170 死因=RDI 桩编译
  重排静态面,P 刀序列五刀闭环;注盘前自动门三件(gate v2 判据
  分层:重排指纹/地址漂/ata 手术面)。
- R2-R10 仪器化链(`54ac704`/`9b1c606`/`615552b`/`47aa4eb`/
  `a4e730b`):A 谱死因定谳(IDENTIFY=CMD_ERR ret=1+TFD=0150
  锁存=设备侧数据相错误,三态判排除 DMA 假完成);GP 刀五试同
  指纹=真机双缺陷候选(中断面死+DMA 错址);R9 真机内核 flash
  闭环首跑(debugfs 注 /boot scar);R10c 路由表+EOI 印。
- R29-R39 A 决胜轮链(`e6e1336`):remap 19→10/mask-ack 槽位律
  (排队即屏蔽键落垃圾槽→EOI 重发活锁·零 sent 指纹)/QEMU 盲
  分支律/[3G,4G) 全带禁发;QEMU 攒役三轮全绿(md5 同源);const
  §10 工作流纪律立(`7a62b4d`)。
- 脏盘渐近减速律+心跳刀(`d419324`):同核同拓扑单变量=盘脏→
  行量 4.7×/中断量 4.9×=ext2fs 脏恢复扫描;真机慢盘=小时级
  渐近减速假死;黑屏≠没启动;心跳刀四分岔器。

## C8 收编债清偿与冻结证据三柱(2026-12-18)

- **C8 收编债清偿役(`b928d76`,§六判据 P1 达成)**:patches/
  gnumach/0004=rd116-rd171 x64 全量收编(上游钉 52f226e3 之上
  11 文件 316 行,apply --check PASS)+series 登记件+supersede
  0002/0003+`scripts/x64_gnumach_round.sh` 轮驱动(构建→nbd
  注盘→QEMU 车验→机械化判读)+BUILDING §5=64 位演进线章——
  **64 位链仓内可复现自此成立**。
- 冻结证据三柱收齐:HELLO64-GATE 现日复验 PASS(`53abce3`,
  STEP0-RC=0;R29-39 仪器族零回归+交互 shell 健康;driver=
  scripts/serial_console_step0.py 串口直驾形)+mbt-reboot R39
  复验 REBOOT-PASS(`09e4875`:六行状态机全序+三级 mig 链+VM
  自退铁证;盘 FSCLEAN 净收尾)——64 位产品面双件现日态齐;
  全录 .workspace/hello64_reverify_report.md。

## 2026-12-19(#11 役随批)

- `patches/gnumach/0004` 更名扩段:rd116-rd171 → **rd116-rd173**——收编
  R41/rd173 增量(vm_page.c `vm_page_manage` [3G,4G) 旁路拒发+`rd173_mref`
  计数;kern/task.c create/terminate 普查印带指针;i386 hardclock.c 十秒
  普查行 `rd173c: t+/t-/mr`;pmap.c 异常印带 `task=`)。生成形 = b 树
  `*.rd173base` 备份(= 老 0004 态)→现树 git diff;钉 52f226e3 之上
  `git apply --check` 全过。series/BUILDING §5 引用同笔更新。
- 判读谱(QEMU 三拓扑+600s 泡 GREEN):census 恒 `t+=67 t-=27 mr=0`;
  A 真机 #11:`mr=107410`≈410MB(R37 旁路漏量实物,异构形仿真致盲面)。

## 2026-12-20(#27 终局役:HM-MED-001 愈)

- `patches/gnumach/0004` 更名扩段:rd116-rd173 → **rd116-rd186**——收编
  rd174-186 增量(+236 行/6 文件:hardclock/task/ast/sched_prim/intr/
  model_dep)。生成形 = b 树现文件 pristine 重放:钉 52f226e3 之上
  `git apply --check` PASS+六文件 md5 保真双验。series/BUILDING §5
  引用同笔更新。
- 刀族内容(HM-MED-001 三层病灶链终局):R49 让出罚金 4096(调度稀释
  愈,#22 定谳)→rd180 优先级谱/rd182 irq10/19 分桶/rd183 IOAPIC RTE
  读数/rd184 AHCI 设备面窗读(model_dep.c boot 上下文 ABAR MMIO 映射
  ——映射时机律:MMIO 映射禁中断上下文)→**rd185 AHCI 开闸刀**
  (INTxDIS bit7=0x80 清+PxIE 置 0x3f+PxIS W1C 清;初版 0x0100 位错
  =bit8 SERR# Enable,图账 golden 罐照出——"判读机械与刀判据同构时,
  量具即刀的编译器")→rd186 唤醒自测刀(DPS 软件置位=INTx assert)。
- #27 真机终判(A 机 THY-ZEN,R56=f3d0455b):cmd 0x0087→0x0007(无
  写回手)+p0ie=3f 魔数+**irq19=50/窗史上首飞**+盘 r/w 复动+20min 稳;
  验尸 cam-mark.log=rc2-enter 15:08:05→rc2-done 15:12:05(240s),
  **MoonBit hello 真机第 10 过**(step0.rc=0),dropbear 起活(PID 57
  ——下靴 LAN ssh=login+输入通路射程)。三层病灶链(调度稀释→盘中断
  停飞→kernel 位错挡刀)全愈,HM-MED-001 收案。

## D1 网络登录路 PASS(2026-12-20,同驱银行 e2e)

- **判词**:QEMU rtl8139(同驱银行,re(4) 兼 RTL8139C+;真机 RTL8111 同一
  驱动二进制 rumpnet.static.re)全链验收成——grub 链插 rumpnet(rumpdisk↔
  exec 间,net-task 交接)→/dev/re0→pfinet→/servers/socket/2→dropbear→
  **host ssh 拿 root shell**(`D1-SSH-SHELL-OK`/`GNU-Mach 1.8/Hurd-0.9
  x86_64`);横幅 `SSH-2.0-dropbear_2026.95` 真。
- **三修刀**:①死组件病——net/netinet/local_component+rump_dev.o
  零全局定义件静态库按需取件永拽不动(if_indexlim panic+FACTION_DEV 缺=
  pci 不枚举),五件显式入链(link_set 11→19);②intr RPC 楔死——
  ds_device_intr_register 恒 D_INVALID_OPERATION 且 demuxer 不匹配=无回复
  永挂,rd120c 语义:main.c 存 raw -d 入 rumpdisk_dev_master_arg,intr
  注册/ack 直走 kernel master(新补丁 patches/rumpnet/0001);③socket/2
  symlink inode 旧 wm0 被动记录(settrans 写 symlink inode=EIO)→宿侧
  S03net-up(active-start 免被动写)+S04db-restart。
- **工具面**:rumpnet-final/(二进制+link4/5/6.sh 链代+d1 剧本族)落
  b:~/kvm/stage/;步进账=ctx.md 12-20 晚三档(本地卷);D1 探针印版
  二进制候 D2 前净版重链。
