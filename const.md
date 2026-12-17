# moonbit-hurd 常卷(宪法级常量与工作纪律)

版本:v0.0.4(立 §10 工作流纪律+§4/§5/§7 工作流面抽离归题,2026-12-17;
v0.0.3 增 §9 生成链产物安放律,2026-12-15;v0.0.2 增 §8
命名与仓律,2026-12-15;v0.0.1 立卷,2026-12-05)
血统:bitbang2 契约 15 律→bitbang6 立仓;战役卷 = `.mingspace/`;
范本 = `bitbang5/moonanthos/const.md`(条款形制);家卷 = `AGENTS.md`
(坑账五节+契约);实验实录 = `.workspace/`

---

## 1. 仓形定谳(三条)

1. **单仓自持,三面一仓**——MoonBit 簇面(contracts/server-kit/
   clusters,候立)+ C/rump 装配面(.playground/vbench)+ VM 运维面
   (.workspace/scripts)同居一仓,互依家族形不拆;簇间只经
   `/servers/*` 命名与 `.defs` 契约相认(拆仓候触发条件,spec §五)。
2. **手写 ioconf 路线**(S1 定谳)——不造 config(8) 工具,ioconf
   三符号按生成器发射形手写;数据结构必须对**链接库 vintage**
   布局锻形(同版次异布局律,AGENTS 坑账 vbench/S1 §1-2)。
3. **对照径验证制**——一切判据取自 devref 对照径;圣盘
   (`~/kvm/hurd-i686-preview.qcow2`)与生产 VM 分毫不动(红线,
   §13.8);生产 VM 只经脚本管。

## 2. VM 实验纪律

- **同靴测试规程**——部署件在活 VM 永生(页缓存蒸发案:部署只
  活页缓存,panic+quit 后蒸发,e2fsck clean ≠ 落盘),「部署成」
  判据 = **跨净重启复读**;净关机实证正形 = `notifying … of
  reboot` 全链 + `rebooting Mach`。
- **盘在用即拒**——护栏装在原语上;起 VM 前先收旧(qemu-nbd/
  qemu 同盘互斥);只收自起 VM。
- **IF 位判死活**——EIP 静止两义:CPL=0/HLT=1/IF=1 = 空闲
  (rumpdisk 用户态毙,gnumach 无活可干),IF=0 = 内核死停;
  同 EIP 两义,HLT/IF 联判,勿见静止就拍死。
- **大流量与用户实时链路共存**——用户桌面/远程链路是实验环境
  的一部分,压测错峰降速。
- **换装前快照制**(2026-12-06 用户令;评审判词:价值在取证+对照+
  boot 链不可逆,不在免重建——重建仅 3 分钟)——boot 链/组件换装
  前**两层备份**:件级 = 换装目标留 `.pre-<时间戳>`(guest 活着时
  滚回最便宜);盘级 = `qemu-img` 内部快照(秒级,不产第二盘文件,
  天然防残骸堆积),**必关机态做**(「盘在用即拒」延伸);崩盘
  **先 snap 坏态再修**(坏盘即证据)。三纪律:①命名即台账(役次
  标签+日期,一行台账随手记);②滚动生命周期(每役留最近 2-3,
  役毕判词落定即清旧,清扫只扫快照);③圣盘绝缘(备份件只在工作
  盘谱系内回流,任何盘不得晋升圣盘位)。件级自动化**已落 .workspace 运维域**(2026-12-06 本窗:deploy_component 函数+mb-hurd .pre 内联+qemon.py 快照桥四子令
  [snap/list/revert/del+圣盘硬拒+关机态断言]+vbench vb-build 部署位同律内联,prune=keep 3)。

## 3. 投递与取证纪律

- **投递通道 = IDE raw 盘**(串口 echo/heredoc 批量输运判死):
  宿主 `dd bs=512 conv=sync` → 挂 `if=ide,index=1` → guest
  `dd if=/dev/wdN` + `head -c 原长` → **md5 逐轮全等**才算送达;
  包尺寸变,链脚本 count/head -c 两参同步改。**投递三闸**
  (2026-12-06 S2 楔案轮增):包 md5(宿主)→ 烧盘读回 md5 →
  guest 取件 md5,三点全等才发靴;闸值三处随包同步
  (md5/count/head -c)。
- **成对印钉崩点**——组件函数入口/出口各一印,一靴读遗言序列;
  零输出 = 硬崩非错误返(frob 注册径 printf 在册);控制台印可能
  缓冲丢失,判崩点须多靴交叉。
- **库真身掏出术**——guest 预编库解剖 = qemu-nbd 只读挂盘 →
  cp 出 → 宿主 nm/objdump/readelf;免串口,免 guest 工具链。
- **证物打捞**——串口现场/pcap/截图/掷数入 `tmp/`(清单 README
  随行);掷数实验先留 pcap(崩例抓在 pcap 面前,§13.8 候令⑨)。

## 4. 装配纪律(S1 五靴沉淀)

- **库 vintage 布局对拍**——手写内核数据结构链接预编库前,必
  反汇编对拍(`objdump -d` 偏移 + `readelf -r` 重定位);版次
  字符串相同 ≠ 布局相同。
- **编译产物立即回灌 stage**——陈对象影子戏三案(源改+重编后
  忘回灌 = 「无印」误当「组件未跑」证据);stage md5 与 build
  对拍才投递。
- **单变量对照靴**——崩案排查每靴只动一个变量,五靴二分
  (G/I/J/K1/K2 谱)收敛唯一死因;负结论过废轮审计三问再入库。

## 4.5 机制律(vbench/S2.5 六钉,2026-12-06 破案沉淀;实证=curlwp 破案)

1. **rumpns 命名空间律**——guest 库 kernel 符号 = 全 rumpns_ 改名制
   (例外 = rump_*/rumpdev_*/rumpuser_* API 与 stub 面);overlay
   必须**定义面+引用面双镜像**改名(裸名 overlay 与成员不同名 =
   shadow 永不生效 = 印死代码;实证 = 拍丁 VBCF 印从未活翻案)。
   twin 闸 = 活库 grep 自裁(库在 grep 在,换 vintage 自适应)。
2. **whole-archive 手术律**——-Wl,--whole-archive 块内成员无条件
   拉出,先链者赢 shadow **原理性无效**;块内 overlay 唯一形 =
   **归档手术**(拷库+ar d 摘成员+-L 前置+手术净闸);group 块
   (惰性拉出)= 镜像 shadow 即可,免手术。
3. **编旗一致性律(律 6,实证=curlwp 破案)**——overlay 编旗必须与
   链接库真身的**编译时语义全集**一致。实证三连:
   (a) NOP 锁——KERNEL_LOCK 族守卫(MULTIPROCESSOR||MODULAR||
       _MODULE)缺 → 锁=NOP 臂+LOCKED_P 恒真 → 裸奔靴(断言形
       panic/死锁形静默楔两态);修 = -DMULTIPROCESSOR。
   (b) **curlwp 模式**——RUMP_CURLWP=HYPERCALL(10501,缺省)vs
       硬件形(machine klink→arch cpu.h 的 x86_curlwp=%gs 裸读
       builtin):错模式 curlwp = 锁判断静默错乱(_kernel_lock 收
       错 lwp)→ 主仆线程内核锁死锁环(attach 持锁 ↔ I/O 等锁)。
       **无 panic 无断言 = 纯静默楔,比 NOP 锁更隐蔽**(定位代价
       = 赋值块语句级四印+preprocessed -E 直证)。
   (c) 头集 vintage——头闭包(sys/sys+rump-sys+machine)三源合流,
       混合 = 内伤(compile 绿≠语义对;cfattachiattr ABI v1.315+
       变更实证)。
   统一判据:**编旗 = 对拍 archive 符号面与真身 build 形,禁凭
   记忆**;preprocessed(-E)直证 = 展开形态终审。
4. **fixture 孪生闸律**——改名 = guest 侧活库 grep 自裁(mirror=
   定义+引用双面;已改名符二轮 grep 不中自动跳 = 幂等);post-link
   裸名残留闸(三 shadow 符 grep,在场即 FAIL)为 shadow 生效的
   机器门。
5. **产物路径律**——重编产物 cp 前核 mtime+旗组世代(同径旧件
   = 编旗世代错配的隐形回退,实证 = sa 件 x86 形回退冻结复现)。
   扩条(2026-12-06 楔点 6 役):**装配脚本的成员清单 = 编译行的
   存在性证明**——ls 验收行陪跑件无同脚本编译行 = 生成动作根本
   不存在,源编辑时刻起永远陈货;闸必须阻断,红闸放行 = 空靴连打。
6. **仪器路径律**——印位 = 真实执行路径(枚举走 mapply→config_
   match→ca_match,config_probe 不在此径=印死代码);印位前先
   preprocessed/-E 或路径源读定径。
7. **组成对照律(律 9,2026-12-06 楔点 6 实证)**——静态链 =
   按需拉取制,真身 .so = 整舱制,两制组成天然分叉;**组件注册员
   (kauth 监听器/secmodel 等无符号需求面的登记件)静态形必须显式
   入舱**(ar p 抽取直链;成员已 rumpns 域禁二次改名);**缺省臂
   反向陷阱 = 注册面「零模型→放行/有模型沉默→拒」,缺席开口件
   翻转缺省语义非中性**。门 = post-link 注册员符号组成闸
   (vb-build.sh suser-gate 形)+ 同位同参直探印运行时对拍。

## 5. 收尾链固定序(→ 并入 §10 工作流纪律,2026-12-17 用户令抽离归题)

## 6. 两岸规格(dev / THY-ZEN 33)

- **33 岸(THY-ZEN)**:ssh 别名 `33`(thy@REDACTED-LAN-IP);**静态座**
  ——路由器 MAC↔IP 绑定,2026-12-08 定座;机史 37→173→184→**33 定座**
  全 DHCP 漂移时代(史称 173=本机,统一口径:A 机=xen=.33;
  B=43;ed=23 本地端口转发)(野 dhclient 与 NetworkManager 双客户端
  打架案,已清,判词:机上
  手动 dhclient 用毕即杀,勿 daemon 化留堂);**免密 sudo 在册**
  (`sudo -n true` 静默过=可用);thy 在 kvm 组;`~/kvm/qemu102`
  wrapper;VM `-m 1536M`(3.8G RAM 实读);LAN scp ~13MB/s。
- **两岸同构**:`~/kvm/` 布局同形(scripts/盘/sysroot),脚本两岸
  同跑同判;dev 必带对照径旋钮(HURD_GUEST_PORT 等)。
- **探针场**:易失现场 `/tmp/hurd_probe/`(dev)/ `/tmp/`(43)——
  价值件打捞后即可清。**打捞律(2026-12-10 工具化)**:打捞器 =
  `tools/salvage_tmp.sh`(三档:全量/`--code` 手写代码/`--loose`
  散件全谱;逐件 md5 双面对拍+MANIFEST+还原说明;先归后清,只拷
  不删,清源另令),打捞批归宿 = `~/kvm/stage/salvage/<时戳>/`。
  **中转大件走盘位律(2026-12-08)**:
  盘镜像/装具包等大件中转一律 `~/kvm/stage/`(dev 根盘)——dev
  /tmp=16G tmpfs 零 swap(32G 扩容案否),tmpfs 烧内存+wsl
  shutdown 火化;分治=价值散件→打捞批,役证据正本→仓 tmp/(本地),
  大件→stage/。
  **B /tmp 政策(2026-12-09 硬重启后用户改)**:tmpfiles.d age 形
  `d /tmp 1777 root root 30d`=30 天闲置才清,boot 不再全清(旧
  D 旗退役);硬重启仍险,大件走 stage/ 纪律不变。
- **舰队机册律(2026-12-08 立项役立)**:机册全卷住本地 ops 卷
  (`~/ops/fleet_register.md`,LAN 面与定座面永不进公开仓);主键
  =machine-id 前 8 位(**MAC 不可作身份**:dev/ed 两 WSL 合成 MAC
  撞号实证);四机角色定谳=dev 元仓/A 役机(裸机 KVM 宿主)/
  B 判词靴战场/ed 金源库;盘谱系维=ed GOLD.md 世代账(圣盘律条
  对应)。定座:A✓B✓(均 2026-12-08,路由器静态绑定)/ed 候(经
  本地转发可达,优先级低)。
- **圣盘金源律(2026-12-08 用户令立)**:标准镜像正座 **ed 侧
  `~/kvm/gold/devref-gold.qcow2`**(异构硬件隔离+大固态)+金源卷
  `~/kvm/gold/GOLD.md`(世代账/派生律/验证协议)。**圣盘永不直靴**
  (qemu 持盘锁律);工作件=overlay 派生(`qemu-img create -b`)或
  raw 手术件,用毕可弃;新金源候选过三关(md5 三闸+debugfs
  in-image 勘验+靴验 login 控制腿)另立世代。G1=e469f216
  (28092bc5+stock 内核,login-verified 血统;B/ed 双证同物);
  A 工作代 d5cdb9ee(5a6317f7 在盘)非金源料。金源卷含 LAN 面
  与盘位者不进公开仓(消毒律同款)。

## 7. 下载物与参考树

- **`.playground/` 三树不可信**(gnumach/hurd/netbsd-rump):独立
  目录、`python3 -I`、不执行不编译、量具走参数。
- **上游取件走 Savannah cgit**(github 走 127.0.0.1:1080 代理且
  代理已死);源码位勘证先于假设(rumpdisk 源在 hurd 主仓,S0
  独立仓假设作废先例)。
- **upstream.lock 单文件钉面**(2026-12-06 立,四钉一轨第一钉;源 =
  混合开发评审茗篇 §三):三上游 commit + 交叉链夜版工具链 + sysroot
  五 deb 的**唯一真源**在仓根 `upstream.lock`(TOML);任何脚本/门核对
  版本只读它,不读卷面、不读 PATH;改钉 = 役次 commit 注明为什么。
  交叉链只认 lock 的夜版钉(`~/kvm/moon-nightly`),不认 PATH 上
  stable(PATH 已漂 v1.0.0-rc1+3c0520448 实录);glibc 动即重勘
  floatn 谎言旗(lock 内关联注记);guest 位候勘(VM 空窗补钉)。
- **patches 补丁队列顶层制**(2026-12-06 拍 B 立骨架,四钉一轨第二
  钉;源 = 混合开发评审茗篇 §三):内核/服务器补丁住仓根
  `patches/<树>/NNNN-名.patch` + `series` 定序唯一真源;入库门 =
  红绿臂双证 + 判词头 + 最小化;上游升钉 = 补丁堆重放。**立新不搬
  旧**:vbench 旧补丁六件留原地不搬(其消费面在 vbench build 链内
  自洽),收编候 vbench 役程役毕自决。

## 8. 命名与仓律(2026-12-15 用户令立;源 = 开源仓界评审)

- **目录语义律**:`.workspace/` = **工作孵化区**(役产模块/运维域/
  实验报告;git 忽略是设计而非疏漏;件考验毕业才迁出,孵化原件
  留档案);`.playground/` = **游乐场测试区**(非生产树区;§7 三树
  不可信律在其上继续生效)。
- **`mbt-*` 命名律**:开源工具名以 `mbt-` 前缀标 MoonBit 血统
  (与生态词表 moonx/mbtx 同族);**名实一致律**(2026-12-15 名实评审
  立):发布名=行为名,不预支愿景——首件 = **mbt-reboot**(硬复位器;
  gnumach 无掉电面,ACPI S5 挂账);**名字阶梯跟能力阶梯**:
  mbt-reboot(现形)→mbt-shutdown(盘脱+通知编排后)→mbt-poweroff
  (ACPI 兑现日);役内代号/史料卷不回改(mb-poweroff 仅存史料);
  源码模块名 mbt-reboot/发布名/运行件名/驱动判据串同口径。
- **Tier 1-2-3 仓律**(开源仓界按**发布节拍×受众**划,不按组件数):
  - **Tier 1 独立仓** = 外部受众+独立发布节拍+独立 issue 面
    (旗舰件;数量=个位数);
  - **Tier 2 域伞仓** = 同域工具族一仓(moon.work workspace 形;
    成员工具共享 CI/体例骨架,逐包 registry 发版;首立候 =
    mbt-hurd,mbt-poweroff 为第一员);
  - **Tier 3 孵化区** = .workspace / bitbang2 孵化带(现役形);
    考验够了才毕业,不毕业不占仓。
  - 数字锚:仓总数跟维护容量走(小团队健康仓 = 两位数;到百仓 =
    换赛道信号即 org 级自动化,不是加仓许可)。
  - 旁证:LLVM 多年 polyrepo 后 2019 回迁 monorepo(跨仓原子变更
    /版本偏斜成本实证);本仓系 polyrepo 版本偏斜税有实账
    (moongard 升钉连动/moonnat 发版阻塞消费方)。


---

## 9. 生成链产物安放律(2026-12-15 用户令立;源 = miggen 接管役评审)

- **判据随生成 owner,产物随消费 owner**——生成器罐面只住 golden
  判据件(byte-exact 对拍靶);部署产物住消费仓 `gen/`(**纯生成器
  输出目录,手写件禁入**;byte-exact 件禁加工头注——加工即破
  REGEN≡DISK 罐对拍;账走邻近 README:再生令+判据串+对拍令)。
- **md5 三方闭环再生门**——golden(生成器罐面)≡ 发射输出 ≡
  消费仓 gen/ 件,md5 相等 + 罐绿双判;任一漂移 = 陈货/伤面显性
  (盘面=HEAD 双判的产品面落地)。
- **同笔 commit**——gen/ 产物与产生它的改动(shim/接线)一刀入库。
- 适用 miggen 全部产物族(trivfs 簇/服务器桩/C 存根):每新产物族
  各认各的消费 owner 仓,判据恒住生成器侧。

## 10. 工作流纪律(2026-12-17 用户令立;git 推送/收尾链/记账/合规门/
诊卡五面抽离归题——自 §7 两件、§4 一件、§5 一件)

- **双仓推送候令**(2026-12-07 双仓落地,替 gitlink 单仓旧形):origin
  = gitlink `thy7/mbt.hurd` 镜像 + github `72-j/mbt.hurd` 默认仓
  (ssh.github.com:443);**master 单轨**(github 默认分支已切 master,
  main 已删),两岸同点;推送 = 双推一句 `git push origin master &&
  git push github master`,唯候令;发版语义 = git commit 判词链
  (registry 未上,无 publish 面)。
- **每役自动 commit**(2026-12-06 用户令,商量制本仓修正):每役毕
  **自动 commit**(pathspec 文件级,不候令);**坑账自动回灌**(AGENTS
  坑账节 + todo 活卷,即刀即账);**方法论两到三役沉淀一回**茗篇
  (§四精馏,不逐役);**唯推送候令**。commit 前域定门按触达面自选。
- **推送候令清单**(2026-12-06 用户令,源 = 混合开发评审茗篇 §三
  回灌):每役收尾除自动 commit 外,附一行**推送候令清单**——列
  commit 号 + 为什么该推(役次/判词一句话);推不推仍用户拍,商量制
  在推送面不破。
- **收尾链固定序**(2026-12-05 用户令;自 §5 抽离归题 2026-12-17):
  1. **坑账回灌本卷 AGENTS**(归居律:本仓坑账一律进
     `moonbit-hurd/AGENTS.md` 坑账节,**不再进主仓 AGENTS**)。
  2. **方法论回灌茗篇**(`.mingspace/ming_hurd.md` §四;
     评审级定谳入 `hurd_os_cluster_review_ming.md` §节)。
  3. **实验报告回灌 `.workspace/`**(一役一报告,验收判词+五靴谱
     +工件清单形,范本 = s1_virtio_campaign_report.md)。
  4. **todo 回灌**(`todo.md` 卡勾/新卡;全程按即刀即账,收尾只清点)。
  5. commit 走商量制(候用户令;pathspec 文件级精确)。
- **即刀即账(打勾记账/打岔销账)**(2026-12-05 用户令;自 §4 抽离
  归题 2026-12-17)——探索期每刀(探针/对照/旗梯)判词落定**即时
  回填** `todo.md`,不攒批不事后补账。形制:成=`[x]`;排除=
  `~~岔销~~`+排除戳;在途=`[ ]`+执行件号;变体假设先立台账编号
  (C1..Cn/F1..Fn)再开刀,刀与台账一一对应;判词两分支随行(定谳/
  排除各记其刀)。对照实验先报台账再动手(S2 楔案 C1-C5/F 梯首例)。
- **合规门纪律**(2026-12-08 用户令,驳回案沉淀;自 §7 抽离归题
  2026-12-17):**每次动许可面文件后跑一遍合规门,COMPLIANCE:FAIL
  即阻断**(不 commit 不推送,修绿再走)。门 = `moon run
  moonbit-hurd/tools/compliance_audit.mbtx`(bitbang6 根);审查面
  十项 = 许可全文在树(Apache + COPYING.GPL-2.0)/声明=盘面(README
  点名族表)/§2a 改件通报/派生件来源注/BSD 自含/零建造 blob/内部
  卷零跟踪/凭据形状扫;WARN 两档(evidence-blobs 取证 blob +
  abspath 消毒建议)不阻断,处置候拍。门住 tools/(本地工具区,git
  忽略不入仓,2026-12-10 用户令);改门判据 = 改数据面清单(改件/
  派生件登记),不改判级。重报前必绿。
- **诊修卡 CL-MED**(2026-12-17 用户令立;源 = 老中医四诊役流评审):
  一案一单 `HM-MED-<seq>`, 五段门 S1 生长立案→S2 勘定→S3 修复→S4
  验收→S5 归档销案(销案锚=机械可解析证据,无锚=未销);单件住
  `.workspace/med-cases/`,模板=`.workspace/templates/MED-CARD-GEN.md`,
  模板 §四=索引面(状态轴两处同笔更新);四诊=望(观测面)/闻(指纹
  分型)/问(真值三件,禁预译)/切(印刀把脉);**判等门三件**(同系统
  面+同症状族+前轮锚件谱 mtime/md5)=复诊追加前置门,件谱现读禁凭
  记忆;**换件双 md5 对拍律**随换件轮;**时机律**(2026-12-17 定):
  原话/锚/机械律当刻灌(易腐+免冷却),律文/commit 候拍批灌(茗篇
  冷却+商量制);体检哨五条治未病(轮账五计数/指纹族/双md5/overlay
  台账/流水落盘),突增=主动开单不等报案。诊断工具面=tools/
  graphled(图账,判词单源)+farm(内核农场,跑制单源)。
