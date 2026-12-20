# moonbit-hurd —— MoonBit × GNU/Hurd 战役之家(bitbang6 内,2026-12-04 立宅;2026-12-05 自 `bitbang/moonbit-hurd` 迁址毕并卷)

定位:MoonBit 交叉编译链(i686-gnu)× Hurd 运行环境(QEMU/Gentoo
preview 件)两线合流的常设家(2026-12-04 用户令:茗篇/报告/脚本
自此归家)。卷位:茗篇判词正源 = `.mingspace/ming_hurd.md`;分簇评审 =
`.mingspace/hurd_os_cluster_review_ming.md`(基于 Hurd 的现代 OS·DI
分簇,1 容器 + 7 簇 + 3 缺簇,2026-12-05);FFI 面盘点 =
`.mingspace/hurd_ffi_inventory_ming.md`(MIG `.defs` 全量:Mach 必绑
182 / Hurd 正卡 304 / libc 2266,引导闭包 ≈421;§九 = ⑬ 生成器勘定,
§十 = G1 进度勘定(extern 发码 i686 物面 PASS:必带 `= "C名"`
显式形/libmachuser 真名/G1.c 蓝本;guest 环候空窗,2026-12-05);
FFI 绑法评审 =
`.mingspace/hurd_ffi_binding_review_ming.md`(分层对/源头错(bindgen
绑头文件 ✗,真源 .defs)/三难漏(权利所有权·阻塞色·错误三态)/
工具换(MoonBit extern 形);四层架构,2026-12-05);许可证合规评审 =
`.mingspace/hurd_license_compliance_ming.md`(量具
`license_surface.py` 三树实量:翻译器库 GPLv2+ 非 LGPL(专有翻译器
此树已死)/ Linux 双森林 48.5 万行(gnumach/linux + pfinet/linux-src,
后者用户态)/ rump 树杂 GPL 驱动 9 件逐驱动验 / Apache-2.0(MoonBit)
× GPL 红线 = 分发时升选 GPLv3+,Linux 血统件永不入 MoonBit 二进制,
2026-12-05);**开源驳回案(2026-12-08,黑客松初审)**:GPLv2 §1 随附
副本缺位被驳——混许可树**每族许可全文必须在树(声明 ≠ 副本)**,
`COPYING.GPL-2.0` 落仓根;README「许可全文随文件在舱」系未实勘的
虚言,已改真话;派生件名单漂移同案修正(五 GPL 件 + 四 BSD 件实况,
`pci_user-gnu.c` 旧名除名);审计盲区教训 = §1 副本义务要进核查项,
许可承诺出口前逐句对盘面;**复审二轮(同日)**:§2a 改件通报
(block-rump.c 四笔仪器化无「改动+日期」通报,已补显著注)+
无头派生件(pci_user-64.h = NetBSD 原件本无头,再分发即应带——
已前置来源+2-clause 头+适配注)+ 名单深扫漏件(BSD 四→八件;
**头 12 行扫描是盲区,许可族识别必须全文件深扫**)——三刀齐补,
重报前口径 = 扫全/声明真/改有注;**官方二审驳回(2026-12-10)**:
随仓静态 ELF(`b13-virtio-556.static`)内嵌 NetBSD virtio.c v1.85
(RCSID+函数/诊断串),BSD 条件 2 要求二进制随版权+条件+免责,全树
零 Fritsch/Fiveg/Minoura 声明 → 独立失败;b13heads.tgz 成员(上游
头文件包)同查。根因 = 打捞役 force-add 越过 `.gitignore` 的
`tmp/` 入库取证件,与结构表「tmp 本地不入仓」「零二进制 blob」
两声明打架;合规门 12-08 已 WARN「取证 blob 候拍」——**WARN 不
处置,官方替拍**。拍 A 处置:tmp/ 88 件全出树(判词/坑账留
AGENTS/todo,raw 证据留本地盘,零损失);律 = **证据件本地律**
(取证 blob 零容忍升 FAIL,tmp/ 入 internal_prefixes;打捞入库
一律 force-add 越 ignore = 违宪动作,证据面入库须先改律后动刀);
史面 blob 仍在 git 史(候令重操作 filter-repo,不与本役捆绑);
`.mingspace/fenglingos_naming_ming.md`(FenglingOS:名可立/意有主/典宜降/
定义须改——Hurd 非微内核,正形 = Mach 内核 + Hurd 协议 + MoonBit 服务器;
现代性 = 架构真/基线旧/后端真/无缝假(末层 = LLVM IR 非 C 子集);§六 =
落地路径对拍(骨架对/缺一段(协议层)/靶偏一(网络先打 pflocal 非 pfinet)/
并发虚(async 在 `__GNU__` = 绿地:runtime `epoll.o` 零符号空壳、后端只有
epoll/kqueue/IOCP,须补 `io_select` 臂;同步面先行);**评审日只评未改名;同日用户令回灌 README(命名/致敬/
血统明示/缘起/架构/官方用语)并二次加工(去外链/去茗篇引用/去切口话;
「测试门与演进位」节与「不作卖点」条为用户手删,不恢复)——产品名
FenglingOS / 项目代号 FlyDomain(仅代号,内核非 Linux)/ 项目名
`thy1016/moonbit-hurd` 三名并存,仓名不动,2026-12-06**);图账使用体验
评审 = `.mingspace/graphled_usage_review_ming.md`(rd120-121 两役落账
实录:check 把守价值实证——拦「假设 established 直写」与「superseded
缺收束边」两次体例错/摩擦五项全文档级(状态枚举无文档/ falsifies 名实
差=收束语义/gen 手写双路径/check 单条截断/candidates 判读工具未成
习惯)/账面结构哲学勘定(过程态三值与结论态分账、状态变迁役背书),
2026-12-13);实验
时序报告 =
`.workspace/hurd_env_report.md`(环境战)+
`.workspace/cross_chain_report.md`(交叉链战);脚本 =
`.workspace/scripts/`(十二件 + `source_measure/` 量具四件);参考源码树 =
`.playground/`(gnumach / hurd / netbsd-rump 三棵,只读参照);本文件 =
家内操作契约,进此目录干活的会话先读这份。

## 立仓契约(2026-12-05 bitbang6 立仓卷并入;迁址毕)

GNU/Hurd 现代化改造与 MoonBit 簇试点仓(2026-12-05 立仓;自
`bitbang/moonbit-hurd` 迁址 bitbang6,**全树居 `moonbit-hurd/`,
仓根 = `~/bitbang6/`)。**三面一仓**:MoonBit 簇面(`contracts/
server-kit/ clusters/`,候立)、C/rump 装配面(`.playground/vbench/`
实验区,S1 毕业后按簇位收编)、VM 运维面(`.workspace/scripts/`
两岸十三件)。区约:**单仓自持**,互依家族形不拆(2026-12-05 评审;
拆仓候触发条件,见 spec §五)。

**口径纪律(2026-12-10)**:官方口径真源 = `README.md`(名/定义句/
术语/许可声明/分发方针)——对外叙事只在 README 立言;衍生件(申报
材料、对外回执、本地评审卷)引用不改写措辞,README 先改、衍生单向
跟随;可机判的口径(许可名单等)走合规门数据面(compliance_audit
清单),不进散文。层级 = 盘面事实 > README 口径 > 衍生引用:README
对外声明逐句对盘面为真(驳回两案教训),动许可/分发节后跑门(const
§7)。

## 血统

- **bitbang2 架构契约 15 律**(真源 `../../bitbang2/AGENTS.md` 新项目
  架构契约;入门位明星仓 moongard):gen 宪法 0-5 / 架构律 1-6 /
  验证律 7-12 / 基建律 13-15。本仓 MoonBit 件立项即受约束——port
  让位(核自持 port trait,Mach IPC/rump/C stub 全住 adapter)、
  表驱动(cluster.toml 词表=数据)、守恒律双口径在簇面落形。
- **moonbit-hurd 茗篇卷**(`.mingspace/`,本地):hurd_os_cluster_review
  (簇评审+§10 代码量实测+§13 64 路评审+§13.8 virtio 立项)、
  ming_hurd(坑账+§四 方法论)、hurd_seal_gate_ming(seal 体系转抄);
  旧 AGENTS 卷随迁并卷(即本卷)。
- **上游参考树**(`.playground/`,gitignore 不入库):gnumach `52f226e`
  (12-03)/ hurd `49de97f`(12-01)/ netbsd-rump `9bb4f1d9`(12-04,
  稀疏 sys/rump);勘证清单 = `.playground/README.md`(迁入件)。

## 卷位地图(入库面)

| 卷位 | 内容 | 入库 |
|---|---|---|
| contracts/ server-kit/ clusters/ tools/ | §10.5 三层(契约←基础库←簇)+工具;簇间只经 `/servers/*` 命名与 `.defs` 契约相认,禁 include 彼此内部头 | 候立(簇数 7/8 拍后) |
| .playground/vbench/ | virtio 运力实验区(六对象/guest 对代装配/seal 闸门/patches/templates) | ✓ 随仓 |
| .workspace/ | VM 运维(hurd_vm_up/serial_probe/qemon/guest_run/pcap_summary…)与盘引用;两岸同构,37 岸 md5 对拍 | ✗(收编候令 ⑫e) |
| .playground/{gnumach,hurd,netbsd-rump}/ | 上游参考树 | ✗ 不可信下载物 |
| .mingspace/ tmp/ | 茗篇卷/打捞证据 | ✗ 本地 |
| tools/ | 本地工具区(compliance_audit 合规门/push_ledger 推送账/docs_audit 文档门/salvage_tmp 打捞器);与三层骨架 tools/ 位**同名不同物**(骨架位候立,本行 = 现役本地工具区) | ✗ 本地(2026-12-10 用户令,git 忽略) |

## 门控纪律

- **VM 运维门**:`hurd_vm_up.sh` 判词 `HURDVM:PASS/FAIL`(串口轮
  `HURD_CONSOLE=serial` 判词 `HURDSERIAL`);生产 VM 只经脚本管,
  盘在用即拒护栏装在原语上。
- **vbench 闸门**(seal 体系,转抄卷 §四):编译门(0 undefined)+
  印三角+尺寸量级+部署读回门;判词行家族 `BG: PASS seal=…` /
  `DEPLOY-GATE: PASS seal=…` / `VBUILD:OK`。**同靴测试规程**:部署件
  在活 VM 永生,判据取自同靴;净关机(guest sync/poweroff)才落盘稳。
- **MoonBit 门**(候首件):`moon check --deny-warn && moon test`;
  gate.sh 与 CI 同形同判据(基建律 14)。真网/实机门(VM 起机/串口)
  归役自跑不入常门(验证律 11)。

## git 纪律(承 bitbang 家法,商量制)

- commit/push 候用户令;add 清单与 commit pathspec 同清单,**文件级
  精确**,禁目录级/`git add -A`。
- 每役入库;产物(.mbti/gen 件)与产生它们的改动同笔;文档笔 `docs:…`/
  役次笔 `fix:… 役N:…`。
- remote:origin = gitlink `thy7/mbt.hurd`(仓库名与模块名双名并存,
  用户勘正模块名 thy1016/moonbit-hurd 为准)。
- **史面手术史(2026-12-07/12-10 两刀 filter-repo)**:12-07 literal
  消毒换血 + 12-10 tmp/ 史域剥除——两刀之前与两刀之间的旧 commit 号
  = 死标签,考据以 git 实录为准;回滚底 = 仓外 bundle
  (`../moonbit-hurd-pre-filter-20261210.bundle`)。
- **史面/对象流扫描工具坑(2026-12-10 终验实证)**:本机 grep = ugrep
  皮,二进制对象流(tree/commit 混流)`-c` **静默空读**(空 ≠ 零)——
  扫对象流必 `-a` 文本化 + **正控先行**(必在词先扫,>0 证扫描器活,
  负读数方作数;实证:正控 NetBSD=181 立住,口令/LAN-IP/私钥三零才可信)。

## 现役装备面(2026-12-04)

| 件 | 位 |
|---|---|
| Hurd 圣盘 / 工作盘 | `~/kvm/hurd-i686-preview.qcow2`(圣盘,永不 boot)/ `hurd-work.qcow2`(一次一拷,40s) |
| QEMU 10.2.4 自编 | `~/kvm/qemu102`(wrapper 钉自家 LD_LIBRARY_PATH) |
| nightly 工具链 | `~/kvm/moon-nightly`(**必以 `MOON_HOME=/home/thy/kvm/moon-nightly MOON_TOOLCHAIN_ROOT=…` 前缀调用**;stable `~/.moon` 零扰动) |
| Hurd sysroot | `~/kvm/hurd-sysroot/root`(Debian ports 五件解包;组装器 = scripts/fetch_hurd_sysroot.sh) |
| 脚本十件 | `.workspace/scripts/`:交叉链四件(fetch_hurd_sysroot / moonc_link_i686 / build_runtime_i686 / moonbit_hurd_deploy 全链一键)+ **hurd_vm_up.sh**(圣盘拷贝 → 起 VM → 判活取证 → 探横幅,终判 `HURDVM:PASS/FAIL`;两条路——缺省 vga:console 一口气 burst(登录/修网/ping 填 ARP 表/sshd)+ inbound_probe.py 入向判决;`HURD_CONSOLE=serial`:GRUB 第 2 项 + 串口反应式探针登录取证,`HURD_NET=1` 才配网(现内核必红在 ping = 补丁回归门);FAIL 换新拷重掷 `HURD_RETRY` 缺省 2 次;双重护栏——只收自起 VM + 盘在用即拒(见环境面 10))+ 取证三件(pcap_summary.py 抓包读法 / ppm2png.py 截图转换 / guest_run.py ssh/scp 探针,`--get` 下载,`HURD_GUEST_PORT` 换口)+ 诊断二件(qemon.py 监控套接字查询 / serial_probe.py 串口反应式探针:等模式·发文本·判锚·认死纹)+ **hurd_doctor.mbtx**(环境七件活证+三软项,moonxr 三项态范式,两岸同跑同判)。两岸同跑:37 上 `bash ~/kvm/scripts/hurd_vm_up.sh`;**dev 上必带对照径旋钮**(见 10) |
| 参考源码树 | `.playground/{gnumach,hurd,netbsd-rump}`(只读参照,不入库——本仓 .gitignore `.playground/`;下载物不编不跑,量具走参数 + `python3 -I`):gnumach `52f226e` 50.3 万行 / hurd `49de97f` 35.0 万行 / NetBSD trunk `9bb4f1d9` 的 `sys/rump` 3.9 万行(**胶水层**——驱动本体在树外 `sys/dev/{pci,ic,usb,scsipi}`,未取);来源/复取/分层读数 = `.playground/README.md` |
| 探针场 | 易失现场 `/tmp/hurd_probe/`(dev)/ `/tmp/`(37);打捞器 = `tools/salvage_tmp.sh`(三档:全量/代码/散件,逐件 md5 对拍+还原说明,先归后清只拷不删;2026-12-10 两批全等:代码 279 件+散件 1260 件),打捞批住 `~/kvm/stage/salvage/<时戳>/`;旧批证据正本住 `tmp/`(本地,清单 `tmp/README.md`) |
| **第二岸 37(THY-ZEN,退役)** | ssh 别名 `37`(IP 已脱敏,LAN 面不入仓);`~/kvm/` 同构布局(圣盘/工作盘/scripts/nightly/sysroot/qemu-10.2.4 树+qemu102 wrapper);内存 3.8G(free -m 实读)→ VM **-m 1536M**;LAN scp ~13MB/s(圣盘 45s,sysroot 56M) |

## 坑账 · Hurd 环境面(判词;全展开 = .mingspace/ming_hurd.md §一)

1. **socket/2 架构律**(网络战真凶):Hurd socket API 全走
   `/servers/socket/*`;修网 = 满配 pfinet 挂 `/servers/socket/2`
   (带 `-i /dev/eth0` + 地址),**永不 settrans 设备节点**(那是
   另一只只通 ICMP 的孤立实例,还占位挡新挂)。boot 的
   `[!!!] /servers/socket/2: Numerical result out of range` 是裸
   pfinet 饿死的哀嚎,良性噪声。
2. **boot 抖动律**:Gentoo 预览件 boot 成功率 ~50%;硬杀积累毒化,
   同位置连冻 = 盘伤,换新拷(圣盘 40s)比修盘便宜。pc + rtl8139
   = 唯一活形(q35 拓扑 Mach 扫不透;e1000/virtio **内核态**无驱动
   ——virtio 块设备另论,经 rumpdisk 已通(社区报道,本家未测候勘),
   评审茗篇 §十二)。
   至少两种态。① **起机停摆**:串口日志停在 rumpdisk 探盘毕
   (`cd0…DMA`),`Hurd server bootstrap:` 不出(内核态在跑:CPL=0、
   HLT=0、EIP 在变、CR3 在换;**随内存档:1024M 档 2/2 停摆,
   1536M 档 10/10 到登录**——脚本缺省 `HURD_MEM=1536M`,重掷即过)。
   ② **登录后冻结 = Mach 内核 panic**(2026-12-05 串口抓到现场,
   取代先前「渐进挂死」的误诊):`ping` 时
   `Kernel page fault at 0xc1000000, eip 0xc10b0a4e` →
   `panic i386/i386/trap.c:354`。内核里是 2003 年 Becker 版
   rtl8139 驱动 + 自报 2.0.36 代 API 的胶水:
   `linux/dev/glue/net.c:300` 无条件 `memcpy(…, skb->len - 14)`,
   短于 14 字节的收包下溢成 4GB;收包环 `kmalloc` 不清零、
   `pkt_size` 无下界检查(`rtl8139.c:717/1209/1258`)。panic 后
   `halt_all_cpus(reboot)` → 复位重启 → 卡在固件/GRUB 早期(验尸
   指纹:`CR0=0x60000010`、`HLT=1`、`IF=0`)。**间歇,不是必现
   (当日三次改口)**:手工定时流程 2/2 崩(两次寄存器现场逐字
   相同 = 确定性路径);脚本反应式流程 1536M 无间隔 7/7 过、
   配网后隔 16s 3/3 过;间隔自变量已排除;「收包环陈年垃圾」来源
   推断已撤回(9 掷 pcap 同形——环读指针常态滞后一帧是常态),
   崩例尚无 pcap——全卷 = 评审茗篇 §十一.3。修法三行,需自编
   内核(候令 ⑧)。VGA 键盘路掷数(同日):dev 0/4、37 1 挂
   2 过;qemu 代无关。对策(补丁前)= 脚本流程 + 缺省重掷,要
   稳定取证走串口自动化并**不配网**。
3. **system_reset 无效律**:monitor 复位对 Mach 空响——复位 =
   kill 进程重开。
4. **键探门卫掷骰法**:boot 后 console 可能死(光标闪≠活);验活 =
   screendump 拍 a → sendkey x → 拍 b → 比对,变了才活。console
   口令**按盘代取钥,见本地卷**(开源脱敏 2026-12-07:明文口令出仓+
   全史换血+轮换;现役值住 .mingspace 本地卷,不进仓)。登录形 =
   提示符 `login>` 下打 `login root`(不是裸 `root`)。打字等
   `login>`/`Password:` 真现身,提前打字全进缓冲(37 岸复犯:打字
   竞窗提示出场=字落空,补打即过)。
5. **通道正形**:宿主 `ssh -p 2222 root@127.0.0.1`(slirp hostfwd;
   TCP accept ≠ guest 活,横幅读得出才算活);scp -P 2222 同理,
   5MB md5 对拍已验。
6. **修网运行态律**(37 岸 boot 战实证):socket/2 的 settrans 挂载
   是**运行态不持久**——每轮 boot 都要重走修网连招(MAKEDEV →
   settrans → **ping 网关填 ARP 表(见 9)** → sshd restart;一键形
   = hurd_vm_up.sh),盘上只持久 /dev/eth0 节点、host keys、root
   口令;"配置好的工作盘"≠"开机即 ssh",boot 后横幅不现属正常。
7. **QEMU 版本无关律(2026-12-05 复原,前日翻案撤回)**:6.2 与
   10.2.4 修前修后**同判**。前版「修后好只实证过 10.2.4 / 37 岸
   6.2 同配方修后黑洞」是**废轮误判**:所谓修后黑洞真因 = ARP 表
   未填(见 9)——dev 的 6.2 冷启同样黑,填表后同样通;且那两轮
   "10.2.4 终局 boot" 本身是废轮(qemu102 缺库未起/监控套接字
   缺位),从未真测过。教训:**修后横幅黑先抓包,不先换 qemu 代**;
   37 岸的 qemu-10.2.4 树无害可留,但不是必要件(apt 6.2 同样可用)。
   **二次翻案再撤回(同日)**:37 岸 10.2.4 首掷 0/6 时曾口头立
   「10.2.4 在 37 有害」,复验掷 6/6 即证伪——那记 0/6 归 boot 抖动
   律(见 2),不是代特有。两岸终形:同盘同配方下 6.2 / 10.2.4 各有
   PASS 实录,挂死在两代上都掷出过,**不立任何代特有律**。
8. **console 活窗律**(37 岸打字战实测):console 输入在接受一阵
   击键后 ~60-90s 内必再死——诊断/命令必须**成 burst 发**(boot 后
   150s 地板 + 屏哈希稳定 + 登录回显活性门 + 全部命令一口气);
   单发隔窗诊断必落空(两轮实证)。boot 期早期静屏会骗哈希稳定术
   (16s 假稳),地板时长必先于稳定计数。**打字速度律**(2026-12-05
   废轮审计):逐键重连监控套接字 ~1s/字,154 字连招打 150s+,
   其后命令必落活窗外——正形 = 持久套接字 + 读到 `(qemu) ` 即发
   下一键(~0.1s/字,整段 ~20s;inbound_probe.py 的 Monitor 类)。
   指纹:终屏提示符后空白 = 后半段命令从未进窗;`console-alive`
   只证屏幕变了,不证命令跑成。
9. **ARP 表填入律**(2026-12-05 pcap 定谳,37 岸横幅黑洞真凶):
   slirp 的 hostfwd 入向依赖其 ARP 表里有 guest 的 MAC(表项永不
   超时,一个 qemu 进程填一次即够);Hurd guest **不应答 slirp 的
   广播 ARP**(机理未勘,不阻塞修法)——冷启后宿主连入只见 slirp
   连发 `who-has 10.0.2.15` 无人应答,SYN 根本没到 guest。唯一
   填表径 = **guest 主动 ARP 网关**(修网后 `ping -c 2 -W 2
   10.0.2.2`)。对照铁证(dev 同盘同 qemu):不 ping → 70 次 ARP
   零应答、0/6 横幅;ping → slirp 不再 ARP 直投 SYN、6/6 横幅。
   dev 的「一次成」= 碰巧先 ping 过。取证刀 = `-object filter-dump`
   + `pcap_summary.py`(双向抓,net.c:752/906 源码验)。
10. **一键脚本护栏律**(2026-12-05 立):缺省 pidfile 上可能坐着在役
   VM(dev 的 `/tmp/hurd.pid` = 生产 VM 10.2.4,占 2222 口;2026-12-05 A 案后由脚本管理,标记在堂,pid 见 pidfile)——
   `hurd_vm_up.sh` **只收自己起的 VM**:起机成功即在
   `$PIDFILE.hurd_vm_up` 落 pid 标记;pidfile 指着无标记的活 VM 时
   `HURDVM:REFUSE`、exit 2、不重掷、不拷盘。dev 上必带对照径旋钮
   (`HURD_PIDFILE=/tmp/hurd_probe/devref.pid HURD_WORK=…devref.qcow2
   HURD_MON=…devref-mon.sock HURD_HOSTPORT=2223`);强收在役 VM 须显式
   `HURD_TAKEOVER=1`(护栏上线前起的旧 VM,首次收它也走这个)。
   标记在而进程换了人(cmdline 不含 qemu-system = 疑 pid 复用)不
   动它;按 pidfile 收,永不用 `pkill -f`(根 AGENTS 自咬家法)。
   **盘在用即拒(同日事故后扩)**:护栏只装在 pidfile 上不够——干跑
   时旋钮没吃上(zsh 不给未加引号的 packed 变量分词,整串进了
   `HURD_PIDFILE`,`HURD_WORK` 落回缺省 = 生产盘),pidfile 护栏因
   路径不存在整段跳过,`cp` 把圣盘盖到了在役 VM 的工作盘上。现在
   `cp` 之前查 `/proc`:任一活 qemu 的 fd 或命令行 `-drive file=…`
   攥着 `HURD_WORK` → `HURDVM:REFUSE`(`HURD_TAKEOVER` 也不放行)。
   **护栏装在会造成破坏的原语上,不装在它的代理上;dev 上连干跑都是
   真调用,干跑的靶子永不放真目标**(干跑形 = 假 qemu + 假攥盘进程 +
   空圣盘,全在 /tmp;旋钮走 bash 数组或文件)。全卷 = ming_hurd §四 21。
11. **串口控制台律**(2026-12-05 实测):镜像自带串口引导项——
   `/boot/grub/grub.cfg` 第二菜单项带 `console=com0`(内核开关
   `i386/i386at/com.c:180`;首项无)。选它起机后:**内核启动日志、
   引导链解析实录(`task loaded: … --host-priv-port=1 …`)、
   OpenRC 输出、登录横幅全部上串口**;`login root` + 口令 + 命令
   执行全通。起法:qemu 加 `-serial unix:<sock>,server,nowait`,
   起机后 3 秒经监控套接字 `sendkey down` → `sendkey ret`(GRUB
   timeout=9)。读端须**先接再选**——先接的连接占着串口,第二个
   客户端只是排进监听队列,字节进不了 guest。发文本只发 `\n`
   (`\r\n` 被当成两个换行 → 空密码 → Invalid password)、分片
   ~8 字节(整行一次灌会被刚起的 readline 清掉行首)。启动耗时
   实测:Mach 到拉起用户态 ≈16s,登录横幅 65-80s。工具 =
   `qemon.py`(监控套接字一发式查询)+ `serial_probe.py`
   (串口反应式探针:等输出模式再发、逐命令同步、活锚 + 死纹双盯;
   **按秒表发命令必废**——A 组定时 150s 发 `login root` 时引导未毕,
   九条命令全打进虚空)。一键形 = `HURD_CONSOLE=serial
   hurd_vm_up.sh`(选单键、先接再选、登录、`uname` 全自动;dev 首掷
   接上串口 66s 见 login、76s 出锚)。VGA 键盘路的坑自此可绕;串口
   路上配网后 `ping` **间歇**崩(见 2)——`HURD_NET=1` 撞上 panic 时
   判词带死纹,但绿不等于内核没病,不能当回归门单掷验收。

## 坑账 · MoonBit 交叉链面(2026-12-04 勘定,全部探针实证)

1. **发行版 LLVM 焊死律**:stable 与 `moon upgrade --dev` 的 moonc
   都不带 LLVM(零 libLLVM 链接),`-target llvm` 即 ICE "LLVM
   backend is disabled"——字面为真。真 nightly 通道 = 官方
   install 脚本 `MOONBIT_INSTALL_VERSION=nightly bash unix.sh`
   (认 MOON_HOME → 隔离前缀装);发行件带 `lib/libLLVM.so.18.1`,
   core 只在 nightly 打 llvm 靶 bundle。
2. **手工 moonc 必全径**:裸 `moonc` 被 PATH 吃给 stable,报错全是
   错二进制说的真话(本案假线索一轮的元凶)。夜链调用一律
   `/home/thy/kvm/moon-nightly/bin/moonc` 全径 + MOON_* 前缀。
3. **`-llvm-target` 任意 triple 律**:命名 target 名单 6 家全 64 位
   (x86_64/aarch64 × linux-gnu/darwin/msvc),但 llvm 后端
   `-llvm-target` 直吃任意串——`-llvm-target i686-pc-gnu` 实产
   **ELF 32-bit Intel 80386 relocatable**(i686.o 铁证在探针场)。
4. **moon build 不透传 -llvm-target 律**:接管点 = `moon build
   --target llvm --dry-run` 抓 link-core 命令形(成功构建不回显
   命令,dry-run 唯一窗口)→ 手工改尾(`-o` 换名 + 追旗)重放。
   成功后 `.core` 中间件被清;core 束常驻
   `$MOON_HOME/lib/core/_build/llvm/release/bundle/`。
5. **MOON_CC 覆写律**:runtime C 26 件(`$MOON_HOME/lib/runtime/`)
   由 moon 经 `/bin/sh` 用系统 cc 编(`-I$MOON_HOME/include …
   -DMOONBIT_ALLOCATOR=MOONBIT_ALLOCATOR_MIMALLOC`);**MOON_CC**
   环境变量换编译器、MOON_AR 同面——cross 化合法插刀位。
6. **符号面五钉律**:moonc 产物的对外依欠 = `moonbit_incref` /
   `moonbit_decref` / `moonbit_println` / `moonbit_runtime_init` /
   `moonbit_layout_table` + GOT,runtime C 全包;无隐藏 64 位符号。
7. **mimalloc 静态律**:分配器 mimalloc 静态编入(产物 ldd 零动态
   依赖);i686/Hurd 翻车逃生门 = `MOONBIT_ALLOCATOR_SYSTEM`
   (glibc malloc)。
8. **epoll 墙**:libruntime.a 选择性拉取(hello exe 零 epoll/
   inotify 引用)——同步形程序只吃 POSIX 通件(io_unix/fs/dir/
   env/process/signal/stdio…),Hurd 兼容面大概率成立;async 全家
   (event_loop = epoll,Hurd 无 epoll/inotify)= 墙,二期。
9. **目标侧 ABI 律**:`gcc-i686-linux-gnu` 是 Linux ABI(≠ Mach
   syscall)不可用于 Hurd;Ubuntu 无 hurd 包。正形 = clang
   `-target i686-pc-gnu` + Debian ports 的 libc0.3-dev/hurd-dev
   sysroot,或源码自编 cross gcc(triple `i686-pc-gnu`)。
10. **装法现径律**(U22SEV-PROD 复现首走,2026-12-10):装器旧径
   `/install/unix/install.sh` = **403**(UA/range/plain 全拒,全网
   性非 HEAD 病);现径 = **`/install/unix.sh`**——位置参直收
   `nightly`,**`MOON_HOME` 环境变量控安装径**(专径装法,不落
   ~/.moon);`.cn` 域同径 200 备用。核版正身 = `moon version` +
   `moonc -v`(**`--version` 不存在**),moonc 裸调必带
   `LD_LIBRARY_PATH=$MN/lib`。
11. **sysroot 滚动漂移律**(同役实测):unstable 索引只存现值——
   lock 钉 2.43-8 时索引已滚 **2.43-9**(libgcc-14-dev 14.4.0-4→
   -6);真用户拿不到钉值,拿到什么跑什么,验收判据(crt1.o+
   libgcc.a 在堂)兜底;**floatn 谎言旗 2.43-8→2.43-9 韧性实测
   过**(19/26 不掉)。改钉 = 役次 commit 注明为什么。
12. **夜版漂移韧性首证**(同役):0.1.20261204/rc1(钉)→
   0.1.20261209/**rc2**(网装现值)全链照走——dry-run 仍回显
   `$MOON_HOME` 占位形,link-core 重放绿,i686.o = Intel 80386;
   re-test 律的一次正例(漂移 ≠ 必炸,但每漂必重走)。
13. **runtime 缺口谱勘误**(同役):19/26 的缺口 = **7 件非 6 件**——
   dir/fs/tty/thread_pool/**socket**(socket.c 咬 `TCP_KEEPALIVE`
   未声明 = Linux 专宏,Hurd glibc 无之,`__GNU__` POSIX 臂族)
   + kqueue/watch_kqueue(BSD 专件);钉/新两树同挂 = 旧谱漏计,
   非漂移咬。
14. **WSL 代打场运维注**(同役):sshd 连接**不算 WSL 会话**——无
   wsl 会话挂靠时发行版按闲置掐机(实测掐死进行中的 apt);保活
   = `wsl.exe -d <名> -e sleep 3600` 后台挂一个。

## 坑账 · 目标侧工具链面(2026-12-04 下午勘定)

1. **sysroot 组装正形**(无 sudo 路):clang 14(本机自带)+ Debian
   ports 四 deb(`deb.debian.org/debian-ports`,TUNA/USTC 无
   binary-hurd-i386)解包至 `~/kvm/hurd-sysroot/root/`:libc0.3-dev
   + libc0.3 + hurd-dev + **libgcc-14-dev**(libgcc_eh/libcrt 的
   unwind 缺它不可)+ **gnumach-dev**(sigcontext 拉 mach/machine/
   fp_reg.h)。索引 Packages.gz 全量 21.5MB/81533 包——**并行 range
   分块混版陷阱**:CDN 边缘可能新旧修订混流,拼块 gzip 必坏;全量
   从零并行重拉才活。
2. **clang-14 Hurd 三针**:① `-isystem $SYS/usr/include/i386-gnu`
   必加(bits/ 走 multiarch 头目录);② glibc 2.43 floatn.h 把
   clang≥3.9 判"有 __float128"而 clang-14 i386 靶没有——
   `-D__clang_major__=3 -D__clang_minor__=8` 撒谎旗过门;③ clang
   链接驱动找不到 multiarch crt——绕开,手工 `ld -m elf_i386`
   全径:crt1.o crti.o crtbeginT.o obj.o --start-group libc.a
   libgcc.a **libgcc_eh.a** --end-group crtend.o crtn.o。
3. **MoonBit runtime i686 体检**:26 件直编 16 过;+gnumach-dev 后
   +3(event_bus/process/signal)=19;缺口五件全是 **`__MACH__`
   陷阱**(Hurd 定义 __MACH__,Darwin 臂 sys/attr.h/sysctl/
   TCP_KEEPALIVE 误接;socket 只需改 __APPLE__ 即过)——dir/fs/
   tty/thread_pool 需写 __GNU__ POSIX 臂(有界移植面),kqueue×2
   = BSD 专件 Hurd 永不适用。
4. **链接公式**(strace 实录):`cc -o src.exe -g -Og
   libmoonbitrun.o src.o libruntime.a -lm libbacktrace.a`——
   mimalloc 藏在预编 libmoonbitrun.o(x86_64 专);i686 无现货 →
   **MOONBIT_ALLOCATOR=MOONBIT_ALLOCATOR_SYSTEM** 重编 runtime.o
   (设计好的逃生门,实测干净);stacktrace 同理:无 i686
   libbacktrace.a → 去 -DMOONBIT_ALLOW_STACKTRACE 编 backtrace.o。
5. **MoonBit→Hurd 全链合成已通**:`mb686-static` = ELF 32-bit
   Intel 80386 GNU/Hurd 静态 exe(nightly moonc `-llvm-target
   i686-pc-gnu` 产 src686.o + sysroot libc/libgcc + 19 件 i686
   runtime + `ld -m elf_i386`)。

## 坑账 · guest 真机段(2026-12-04 晚;"静态件即死案"五钉定谳)

1. **exec 层健康钉**:裸 `_start{for(;;);}`(freestanding,无
   libc)在 guest 活满 5s 被 timeout 正常收走——加载/任务/入口/
   循环/信号杀全通,嫌疑排除 exec 与内核。
2. **Mach 无罪钉**:Debian 官发静态 busybox(hurd-i386,glibc
   2.42 代构建)在 guest 真跑——静态 ELF 通道本身可活。
3. **Debian libc 静态 csu 即死钉**:宿主链接的 glibc 静态件
   (2.43-8 **与** snapshot 回拉的 2.42-17 双验)在 guest **0 秒
   死**(rpctrace 零 IPC 行 = 死在第一发服务器调用之前)——
   **Debian libc0.3 的静态 csu × 本 guest(Gentoo 快照,Mach
   1.8+git20260224)不兼容**;非版本代问题(2.42 同死),病在
   构建器/配置差(Debian glibc hardening/static-PIE 形 vs
   Gentoo 对代形)。crashd(settrans /servers/crash /hurd/crash)
   接不到案;"Killed" = 无 crashd 报表的异常任务报表形。
4. **对代工具链钉**:guest 自带 **gcc 15.2.1**(Gentoo preview
   镜像),本机 `gcc -static` 丝滑——**正形 = 宿主产 i686 对象 +
   guest 本地 gcc 链接**(crt/libc 全对代,版本倾斜坑整段绕开)。
5. **收官铁证**:`/tmp/mb-hurd` = nightly moonc `-llvm-target
   i686-pc-gnu` 产 src686.o(宿主)+ 19 件 i686 runtime(宿主
   clang + Debian sysroot 头)→ scp 上 guest → **guest gcc
   -static 链接** → 真机打印 `hi`,MOONBIT-ON-HURD=0(2026-12-04)。
6. **操作坑四笔**:① 全对象直传链接会拉满依赖尾巴(event_bus→
   epoll 族),**必须走 ar archive 选择性拉取**;② pty 喂密码的
   python 包装必须 waitpid 前设硬杀顶(os.kill(pid,9)),远端挂起
   = 本地永等——且读 pty 必先 `select` 计时(远端静默挂住时裸
   os.read 永阻塞,deadline 形同虚设;2026-12-05 实证);③
   snapshot.debian.org 的版本级 MR API 已 404,版本定位走 HTML 页
   (`/package/<src>/<ver>/` grep libc0.3-dev);④ guest 内 `ps -ax`
   会挂死(疑卡在已死翻译器 socket/26 上),勘进程表勿用它。

## 坑账 · vbench/S1 役(2026-12-05;K2 锻形靴定谳,ld0 认领)

> **坑账归居律(2026-12-05 用户令):本仓坑账一律回灌本卷,不再进
> 主仓 AGENTS**。全实验实录 = `.workspace/s1_virtio_campaign_report.md`;
> 方法论 = `.mingspace/ming_hurd.md` §四;立项判词 =
> `.mingspace/hurd_os_cluster_review_ming.md` §13.8。

1. **同版次异布局律(本役最深一案)**——链接库的版次字符串相同
   ≠ 结构布局相同:guest librump 与源树同为 "NetBSD 10.99.12",
   但上游在 3 月→12 月窗口内给 `struct cfiattrdata` 加了 +8 字段
   (`{name@0,loclen@4,pad@8,locdesc@12}` vs 我树
   `{name@0,loclen@4,locdesc@8}`)——按新头文件锻的数据被旧布局
   读=越界野读=静默崩。**手写内核数据结构链接预编库前,必对库件
   反汇编对拍布局**(`objdump -d` 读函数内偏移 + `readelf -r` 读
   数据段重定位);五靴单变量二分(G 全接线/I 半接线/J 撤线/
   K1 空数组/K2 锻形)收敛唯一死因。
2. **手写 ioconf 数据结构三契约**(config(8) 生成形考古补遗):
   ① `cf_loc` 按**接口属性的 locator 数**压表——带 locator 属性
   (pci 有 dev/function 两个)的条目 cf_loc=NULL = 空解引用
   (`config_stdsubmatch` 循环必进),只有零 locator 属性才 NULL;
   ② `cfparent_match` 过门查**父驱动 cd_attrs** 含子件 pspec
   iattr 对应 cfiattrdata——持接口属性的驱动必须发
   `<drv>_attrs[]={&<attr>cf_iattrdata,NULL}` 进 CFDRIVER_DECL
   第三参,NULL = 子件全部静默跳过(no matching child);
   ③ cfattachinit 第三成员(cfattachiattrs)新库才有——旧库二
   成员形须恒 NULL(`nm` 查 cfattachiattr 符号有无定 ABI)。
3. **静默崩形态学与成对印钉崩点**——rump 组件硬崩 = 无 panic
   无打印、gnumach 空闲 HLT(CPL=0/IF=1,非死停非自旋);错误
   返路径必有 printf(frob 注册 vec 全有),**零输出=硬崩/abort
   非错误返**。崩点取证=组件函数入口/出口成对印,一靴读"最后
   遗言序列";伴生:控制台印可能缓冲丢失,判崩点须多靴交叉,
   单轮"最后印"不作数。
4. **库真身掏出术**——guest 盘内的预编库免串口取证三步:
   `qemu-nbd -c /dev/nbd0 -r <qcow2>`(只读)→ mount ro cp 出
   库件 → 宿主 `nm -A`/`objdump -d`/`readelf -r` 解剖。前置=盘
   在用即拒律(先收 qemu);37 免密 sudo 在册(`sudo -n true`
   静默过=可用)。
5. **IDE raw 盘投递通道**——串口 echo/heredoc 批量输运判死
   (回显洪泛噎死 console)后的正形:宿主 `dd bs=512 conv=sync`
   烧 tar 包 → 挂 `if=ide,index=1` → guest `dd if=/dev/wd1` +
   `head -c <原长>` → md5 逐轮全等。扇区数随包变,链脚本参数
   同步改(count/head -c 两处)。
6. **pkill/pgrep 的 bracket 在 ssh 双引号里逃逸**——
   `ssh host 'pkill -f "devref-m\[o\]n.sock"'` 传到远端成字面
   `\[o\]`(ERE 转义回字面 `[`)= 匹配落空,旧进程幸存占盘。
   **bracket 技只在单引号包裹或裸命令里活**。伴生:远端轮询环的
   pgrep 模式串自咬(远端 shell cmdline 含模式串)同用 bracket 解
   (`vb37_fin[a]l`)。
7. **pidfile 空文件永转案**——qemu 退出时清空 pidfile 不删除
   → `[ ! -e /proc/$(cat pidfile) ]` 退化为 `[ ! -e /proc/ ]`
   恒真 → until 环永转。进程判活勿依赖 pidfile,用 pgrep/副作用。
8. **GRUB `set default=N` 键选模型反转**——default 落盘后菜单
   起始高亮=第 N 项:选第 M 项(M<N)= **up×(N-M)+ret**,不是
   down×M;sendkey 时序依赖一并消除(default 自进 + 探针只发
   一轮键)。副作用:终局靴须记得改回或显式重设 default。

## 坑账 · vbench/S2 楔案(2026-12-05/06;PCI-INTx 建立路径 vintage 回归定谳)

> 全实验台账(C1-C6/K-A/K-F/K-G + 仪器链) =
> `todo.md` S2 节(即刀即账活卷);全实录 =
> `.workspace/s2_wedge_campaign_report.md`;方法论 =
> `.mingspace/ming_hurd.md` §四;候令批与判词原文随卷。
> **升级注记(2026-12-06 深段,用户四钉后)**:K 系「virtio0:
> interrupting at pausebreak 后 CPL=3 死寂」楔重注=疑自锻头
> ABI 型宽病下游(dmalloc 出生即断,历役全带;见下「三掷+楔
> 点 9」节 1/2 条)——候修形复靴判,楔随病解或另立新前沿。

1. **陈锚误触发与活体侦活律**——append 日志尾段匹配 boot 标记
   (`login>`)= 会命中旧靴陈尾(该日志此后无人写);且 qemu chardev
   断开后 backlog 老连接**不被 accept**(零字节空转全程)。正形 =
   **活体侦活**:连串口发 `\n` 看 echo/标记响应,禁 tail 陈日志判
   boot 态。
2. **串口会话标记同步制**——裸时序登录(`login root` 不等提示符)
   = 键击打进 boot 文本流,会话两截错乱(前半进 boot 噪声、后半
   落 login>,命令被当用户名)。正形 = 等 `login>` 标记再登录 +
   md5 在册闸(取件后先对印再续) + 落错项闸(槽位反噬印在场即
   abort)。
3. **GRUB 菜单键流门控**——菜单态每键**重置 autoboot 超时** =
   持续键流令靴永驻菜单(514 键轰而不进)。键流/事件流须门控
   内核横幅(`GNU Mach`)现形后才起。
4. **pgrep 匹 comm 十五字截断**——pgrep 默认匹进程名(comm 截
   15 字):`qemu-system-i386` → comm=`qemu-system-i38`,
   `i[3]86` 括号技在末段落空 = **假零读数**(活进程被判无)。
   判活/清场一律 `pgrep -f`(全命令行)。
5. **审计机器域律**——37 宿主 `/usr/lib` ≠ guest 挂载盘
   `/mnt/usr/lib`:库符号审计跑错机器 = 全零假读数。盘内审计
   必走挂载径,先自问"这份库在哪台机器的盘上"。
6. **nbd `-c`/`-d` 同令成对**——挂盘忘收 = 盘写锁三犯(qemu
   起动 "Failed to get write lock")。长会话验尸(挂盘取证)后
   **立即** `umount + qemu-nbd -d`,不跨实验窗。
7. **S1 判词口径勘误(对等检验法)**——S1 三读数 = console 行
   ≤7.7s(extraction settle 75s 收 console 即收工,**从未等
   login**);"vbench 上过全量用户态"的 clean-reboot 通知单证据
   = stock 模块块全容(pci-arbiter/acpi/rumpdisk stock 也有)
   → 对等检验破之。~~**vbench slot 从未上过用户态**~~(**已被
   K-M 楔点 8 里程碑推翻,见 K-M 坑账节:首个到登录的 vbench
   槽位靴,2026-12-06**);S1 判词口径 = 驱动级读数,boot 级
   验收归 K-M。此勘误改写 S1 报告判词域。
8. **PCI-INTx 建立路径 vintage 回归定谳**——rumpdisk 的 PCI
   INTx 中断建立(virtio/ahci 双杀,ahci=LNKA/irq10 同形)在
   2023 vintage 同路**靴活**(bug-hurd 帖 ahcisata pausebreak
   后 atabus2 跟上;Thibault:"disable the patch, it is making
   the boot hang"指 acpi 变体),2026 guest 库 vintage 同路
   **楔**(establish 完成后,config_interrupts/挂载相,store
   请求不到 block-rump 开径;IRQ0 计数=0 = 时钟冻在末印;
   614 键认线不认亲)。发行版围栏在册:Debian
   `no-virtio-rump.diff` + machirqdev.diff(irq 器件新形)。
   **S3 NIC(vioif=同 INTx 面)同受此楔辖**。立案 = S2.5
   (libirqhelp/gnumach 交界手术),拍1 直证候发。

## 坑账 · vbench/K-M 三楔役(2026-12-06;EPERM/ENOTTY 双案收敛,引导链贯通)

全案 = 手册 v0.4(楔点 6/7/8 已解 form+律 6 扩条三+律 9/10
新增)+茗篇 §四39/§四40+`.workspace/km_wedge6_campaign_report.md`
(续卷);commit 50227bb→14911d4 五笔。判词只录可复用刀:

1. **陈货双罪(律 8 扩条)**——装配脚本 ls 清单陪跑件无同脚本
   编译行 = 生成动作不存在(源改后永陈货,连打空靴);**闸红
   必须阻断**(strings 计数 0 放行 = 空靴第二罪)。
2. **注册面数据成员通形(律 9 第三例)**——`U 核心填充函数+
   link_set 4B+微回调`零强 API 符号成员,group 块按需拉取制
   原理性不拉(suser=授权面/rumpkern_syscalls=syscall 表面
   双例);**pull 前先 nm 终态验在场性**——whole-archive 已
   覆盖面再显式拉 = 自撞 multiple definition(12+ 实测)。
3. **缺省臂反向陷阱**——kauth `secmodel_nsecmodels()==0 放
   行/>0 拒`:注册面有模型沉默比无模型更严;缺席开口件翻转
   缺省语义非中性(EPERM 之源,与"权限没配好"直觉相反)。
4. **sysent 全表初始 enosys/nomodule 占位**(表字节 objdump
   实测,连 open 槽)——真身靠运行期 syscall_establish 填真;
   库存 rump 无 secmodel 照样建 devnode = 零模型放行语义。
5. **ABI 字宽编旗(律 6 扩条三)**——Hurd 宿主 off_t=4B vs
   NetBSD 8B:ioctl cmd len 位错位(0x40046484 vs 0x40086484)
   → ENOTTY;stat 布局/pwrite 偏移同旗错位。修 = `-D_FILE_
   OFFSET_BITS=64` 一旗三治;检形 = 失败 ioctl 印 cmd 十六
   进制按位解码(len/group/num)。
6. **诊断框架四步收敛(律 10)**——错误码→返回点→根因层→
   本层修法;同族不同层(锁原语面编旗修/授权面组成对照修/
   表面链接完整性修),跨层修法互串为禁;最小变量协议 = 每
   面独立探针+修形后旧面回读。EPERM(kauth 权限检查点)与
   ENOTTY(cmd 字解析点)双案同构收敛实录。
7. **串口/审计面**——过滤式读数连续截肢(head -N 管道丢段)
   → 全量落盘本地分析(nm -A 整归档拖回一文件);捕获戳逐
   字节一枚,grep 前必剥(patches/strip-stamps.sh);宿主 nm
   必空(归档住 guest FS,「无此文件」=场域错非证据);活壳
   易死(楔靴 reset 进槽位),审计脚本自带 boot→login 前奏。
8. **里程碑与验收链**——首个到登录的 vbench 槽位靴(推翻
   S2"slot 从未上过用户态"旧判词,见上节 7 条升级注记):
   验收链 = 链接 rc=0/undefined=0 → 靴到登录 → `df -h /`
   容量;**此链 = 流程 3(镜像制作)前置闸**。悬 = mtab 缺/
   root RO 重挂/fstat stat 布局独立面(NetBSD vs glibc,
   诊断探针非阻塞销案)。

## 坑账 · 三掷 dd 克隆线+楔点 9 甲路(2026-12-06 深段;自锻头 ABI 型宽病定谳,活仪器通道规范)

全案 = 手册楔点 9(定谳 form)+律 10 第四实证(ABI 声明型宽
面)+活仪器通道使用规范+茗篇 §四41;commit d6820d0→2660920
六笔。判词只录可复用刀:

1. **自锻头三源律(律 6 第四形)**——手写声明必须对拍 .defs
   真协议(**逐参型宽核**);nm W 符在册只证符号存在,不证
   ABI 一致——自锻 gnumach_U.h 三值参 32 位窄声明 ×
   libmachuser 真桩 64 位 ABI(vm_allocate_contiguous,
   gnumach.defs:183)= i386 cdecl 栈错位(pmin 读出非零→
   内核 vm_user.c 首检 KERN_INVALID_ARGUMENT=4);桩无辜
   调用方有罪,真身真头从无此病(本役 DMA 面出生即断)。
2. **判层铁证链三节齐**——kret 解码→真源校验行(vm_user.c
   `pmin != 0`/`palign != PAGE_SIZE` 两 FIXME 检)→我方声明
   vs 真协议对拍,三节齐才定层;缺第三节的层预测翻车实录
   (「授权/内存注册面第四例」预测证伪=ABI 声明型宽面,
   组件接入族维持三例);**kret=4(非 6=INVALID_HOST)先排除
   端口/授权面再谈根**——层判错则修法必错(授权面修法对本
   病无效)。
3. **活仪器通道使用规范(正面+反面成对)**——正面:stderr/
   console = 预编 glue 活仪器通道,免重编可探错误路径(楔点
   6/8/9 三案判词全经此);**反面:高 I/O 密集路径(fsck/dd
   全盘扫)上探针 IPC 开销可碾压被测路径本身**——READ 每读
   2 行×console IPC = fsck 全扫 15s→小时级(50× 自拖,自家
   印拖垮自家系统)。正形 = 探针限频或静默+**异常路径恒印**
   (fail/not-taken 不门控);限频 = 静态计数器+位掩码(无锁
   无原子=零新时序变量,每 1024 读一行摘要);逐读印 = 编译
   旗显式复活专用;**耗时/时序类判据洪水期一律作废重取**,
   枚举期一次性印(DMA/MSZ/CTL 组)天然免洪;限频前后同负载
   耗时对拍 = 反噬定量复验锚。
4. **串口判据累积匹配**——recv 块边界劈标记(logi|n> 跨块,
   逐块 in 检查必漏,判据假 PENDING 而活体在场)→**waitmark
   累积缓冲整段匹配**;闸双等病(cmd() 已消费标记又二次
   waitmark 同标记 = 空 buf 假红闸)→闸检 cmd() 自带回读。
5. **guest 登录/投递面**——vbench guest 无 sshd(/etc/init.d/
   ssh 缺装)→投递走 slirp http(10.0.2.2 = 宿主环回,
   wget+md5 三方闸);login> = 未认证 bash(id: Gratuitous
   error,写/挂拒)→`login root` 真登录+**相位检投喂**(等
   `Password:` 现身再投密码;sleep 赶过提示 = Invalid
   password 假象);console 输出命令直执(单词 `root` 被当
   命令 = command not found)。
6. **宿主侧盘操作刀**——nbd 循环 `-c/-d 同令成对`;e2fsck
   rc=1(已修错误)≠败,set -e 链必咬→显式落 rc 判读;fstab
   sed 假锚(类型列真形 = `ext2` 非 `ext2fs`);fstab pass
   0/1 = 宿主侧跳检/恢复刀(boot 免 fsck 换快靴);grub
   default 双形换乘(4=克隆形/2=virtio 形);**pkill 单笔成令
   再钉**——同行 nohup 段字面撞模式,括号技只护模式文本自身。
7. **三掷分层标注(用户令)**——三连靴=克隆盘(`fsysopts /` =
   part:1:device:wd1 活体定谳+MAKEDEV 节点戳跨两 reboot 存活
   =写穿透持久铁证);**IDE 面达成 ≠ 第三掷终态**,交付形态 =
   ld0(virtio),wd1 形=旁证;S2 楔案重注=疑自锻头病下游
   (dmalloc 出生即断历役全带),候修形复靴判;fstab 切=已完销
   (克隆 fstab=wd1s1 在册)。

## 坑账 · 复体轮换收官役(2026-12-07;devref 根树拆解翻案,盘面手术锁律)

全案 = 手册楔点 10 + 茗篇 §四43(a-g)+迁址/洗史笔;本节只录
可复用刀:

1. **盘面手术锁律**——qcow2 被活 qemu 持有时,宿主侧 nbd 写
   手术 = 双写分裂:盘面树拆(e2fsck 把整树拆进 lost+found)+
   活机页缓存与盘面错位(读啥都是废墟 =「exec 全灭」类表征,
   8h idle 退化旧案随此翻案 = 读拆解盘面非时长退化);锁报错
   = 硬卫,强越 = 事故源;手术前 pkill 验尸 + 手术后备份残躯。
2. **e2fsck「修净」≠内容保全**——五遍全过的 fs 可以是
   lost+found 767 兜 salvage 空壳;fs 结构洁检与内容完整性
   两个面,读数后必看顶层目录形再判。
3. **靴级间歇方差第三形:GRUB 前卡形**——串口零字节 +
   monitor `info registers` 双读判层:EIP 推进而域位 = GRUB
   stage2 低内存域(CS=0008 CPL=0,EIP<0x100000)= 内核未启;
   A/B 楔 = 内核段形(串口有流),三形分层判读;GRUB 无串口
   历史(VGA-only)= 常态基线勿当异常。
4. **dd 反向复体正形**——clone(拆解前 dd 件)→受伤盘:分区
   同宽逐字节双证 + conv=notrunc(目标非空禁 sparse)+ 复体后
   e2fsck -n 签名对拍(文件计数逐位合);残躯 cp 备份先行
   (lost+found 亦资产)。
5. **盘代考古**——shadow mtime = 官镜像代指纹;克隆件代 = 母盘
   dd 时点代(vb-s2 = 圣盘克隆件非工作盘克隆件,世界线勘正),
   口令按盘代取,登门一发定谳不做默认假设;双盘收敛 = guest
   内 hash 同步(MAKEDEV+mount+sed,禁触根盘防双写者)+
   md5 对拍同值。
6. **判据锚贴真源词形**——分支判据 grep 自家模型词形(wd0s1)
   而真源输出是 Hurd 分租形(device:wd0)→UNKNOWN 误杀一掷;
   判据串照真源输出原形抄,先取一发真输出再写锚。
7. **迁址与洗史**——项目正位 = bitbang6/moonbit-hurd(bitbang6
   = 大孵化仓容器,git 根 = 项目根,容器级搬迁零 git delta);
   升根笔作噪音除名 = filter-repo path-rename 全史洗形,双仓
   强推归一(github 恒 master:main),三代哈希映射表落卷接活
   旧引用。

## 坑账 · wedge11 夜役(2026-12-07 深夜;盘伤案+无骰构建路+七腿二分)

1. **fsck 修净≠内容保全**——同一批「inode 无效数据」修复吞掉
   ld.so.1/rumpdisk 主件/glue 头三件/librump_pic.a/librumpvfs_pic.a/
   libcrt 族/crt0,修后 21 万文件保全(lost+found 空非 salvage 壳)
   仍恒楔 13 掷;结构一致与内容保全是两个维度,伤域件只有 boot
   全链或金源对拍能验。
2. **伤前快照金源考古法**——debugfs dump 自伤前 raw(p1 区导出=
   qemu-img dd skip=分区起扇;**qemu-img dd 无 seek**);金源对拍=
   盘上抽件 md5 vs 伤前 dump,异者即伤。
3. **qemu-img dd 毁盘三连坑**——①`of=` 对已有镜像=新建覆盖语义
   (truncate(0)+重建头,虚拟尺寸按写入定=1MiB,原数据物理灭);
   ②漏 seek=数据写 0 扇区盖 MBR;③nbd 容量预检拒写(dd 静默
   0 字节,勘 blockdev --getsize 对拍 qcow2 info)。区段修补
   正形=nbd 连块设备+宿主 dd(seek 原生)。
4. **新装配线**——盘毁不可救=create 新 qcow2(分区表总扇×512)
   +dd 写 MBR 段(同源克隆头 1MiB)+dd 写 p1 金源(seek=2048),
   三步全用户态零手术;验盘三点(rumpdisk/ld.so.1/exec)md5 对拍。
5. **snapshot 洁盘形**——掷骰机加 `-snapshot`,写全进弃置
   overlay,盘本体零掷骰伤害;随修单盘形+setsid(挡 SIGTSTP)+
   od 魔数文本判定(修 mark echo 丢字节窗)。
6. **活机 gcc -v 真源勘定法**——跨链死案链形不猜,活机一发抄
   真源:Hurd 真形=`crt0.o crti.o crtbeginT.o --start-group
   -lgcc -lgcc_eh -lc --end-group crtend.o crtn.o`,**crt0.o=
   Hurd Mach 专属 start(1540B 自足),非 glibc Scrt1/gcrt1 族**
   ——想当然套 Linux 形三连错实录(Scrt1 咬 _DYNAMIC/gcrt1
   profile 钩/defsym 假符皆非正形)。
7. **混装二分法**——编译器×链器×crt 三变量矩阵逐腿隔离(七腿
   树);金源对象=伤前快照 guest 编 16 件(B raw /tmp/vbench,
   链成功时刻形态);符号差集 diff 须 LC_ALL=C 归一(编译器命名
   差 .isra/.cold 污染);Debian 包 binutils-i686-gnu=guest 同族
   交叉 ld 宿主直用。
8. **七腿矩阵读数**——腿 A/A2(28092bc5 guest 全链)=LOGIN-OK×2
   (伤域残留=13 掷恒楔唯一死因实锤+新装配盘可重复活证);腿
   B/B2/C/D/E/F/G 全楔=源(缓存盾前后)/编译器/链器/crt 逐变量
   排除。**楔点11 大翻案候选**:唯一活件 28092bc5=4896c6a 代源
   (层2 正体);全楔件=3703484 后源(V2M 逐调印+HANDLER 探针);
   8d40eff5 部署后 8/8 楔从未活过——「活率时变」翻案为换件差
   +盘伤叠加,「RPC map 锁窗竞态」机制假设动摇;死位矛盾
   (四印=运行时印 vs rumpdisk 起印前死)候腿 H(同源双链对拍)
   调和。役全录=.workspace/wedge11_night_report.md;判词茗篇
   =.mingspace/ming_hurd.md §四(h)-(m)+hurd_switch64_review_
   ming.md;代码件=tmp/scripts/night/。
9. **6000 精勘蓝图四钉(2026-12-08 用户拍)**——铁证:串口总账
   三行 `panic kern/bootstrap.c:811: Cannot load user executable
   module (error code 6000): rumpdisk`=host 链产物被 bootstrap
   ELF 载入判 6000(EX_NOT_EXECUTABLE)拒载;死点函数=machine_idle
   (model_dep.c)assert cpu==cpu_number 失败 hlt=**次生不追**
   (主死因=6000 拒载)。**修刀重定位**:印加 bootstrap.c
   user_bootstrap 的 exec_load 调用前(非 elf-load.c——判定链
   干净,查「喂进来的 52 字节到底是什么」);**bs6000 双印已落
   .playground/gnumach/kern/bootstrap.c(diagnostic only, not
   a fix——非修复,真修候定谳后单独 commit)**:三对照形=mod_start
   物理值+phystokv(mod_start) 虚拟值+虚拟地址直读首 4 字节——
   区分「物理值本身就错」vs「物理值对但转换错」;handle 指针
   与尺寸面同印。**首刀序**:LOG 配对勘先(纯分析零靴役,10 分钟
   级,可能直接定谳)——3 panic/六腿配对+6000 靴 vs 静默靴
   mod_start/mod_end 对比=「加载不稳定」指纹(GRUB 内存区被
   Mach 早期 init 覆盖或 phystokv 路径差);LOG 不够再编 bs6000
   印(周期省省法)。**gnumach 编译通道已勘定(2026-12-08)**:
   A 机(THY-ZEN,史称 173,静态定座 .33)=Ubuntu 面——mig/
   i686-gnu-mig//usr/src/gnumach* 三件**不在**(仅 linux-headers
   +产物件 gnumach.gz/elf),「Gentoo 通道」预期落空;**实通道=
   B 盘 guest 原生**(/usr/bin/i686-gnu-mig wrapper+
   /usr/libexec/i686-gnu-migcom+gcc/gmake/autoconf-2.73/
   automake-1.18 全套,guest 内 autoreconf+configure
   MIG=i686-gnu-mig+make,w14 链在跑)。**首刀已出**(LOG 配对
   勘毕,10.6MB/64 靴):6000=#8-#23 连续 16 靴一纪元(host 链件
   部署期确定性拒载,非 3 散点);死亡全形=模块表完好+pci-arbiter
   /acpi 双过判定+唯独 rumpdisk 内存首 4 字节非魔数——悬案收窄
   「mod_start 所指内存内容错=文件↔内存分叉」。

## 坑账 · 64 开卷役(2026-12-08/09;hurd64 组装活体+编译链收官
## +静态件即死双层根因定谳)

1. **源定谳+Guix 借鉴四点**:debian-ports sid hurd-amd64(port
   首类架构实勘;gnumach-image-1-amd64 1.8+git20261028/
   mig-x86-64-gnu/gcc-15 15.3.0/hurd 0.9.git20261028);Guix
   先行线真金=rumpkernel Salsa `debian/0_20250111-6` 配方
   (nbmake 宿主 CPU 名 **"amd64"** 非 x86_64+`MIG=mig` 替换)/
   hurd64 头接线 `x86→amd64`+`asm-x86→amd64/asm-x86_64` 符号
   链/`--enable-static-progs` 静态形/gnumach `make gnumach.gz`;
   本地地面两钉=kv 基址 64=0xffffffff80000000+
   rpc_phys_addr_t=uint64_t 原生宽(32 位头亦然,合并代已做)。
2. **①组装活体达成**:hurd64.raw(3G,B stage)=`GNU hurd64 0.9
   GNU-Mach 1.8+git20261028-up-amd64/Hurd-0.9 x86_64 GNU` root
   壳可写(debootstrap --foreign Linux 侧解包+手工收尾+
   grub-install 自建 i386-pc 串口终端线+sysvinit 正典链)。
   组装坑谱七条:556 MBR 复用带旧表(3G 盘驮 8G 表=sfdisk 重写,
   boot code eb 63 完好保留)/bootstrap 引擎严格顺序求值
   (exec-task 创建先于引用=**exec 模块行前置**)/Debian amd64
   无 /lib/ld.so.1(真径 /lib/x86_64-gnu/ld-x86-64.so.1)/
   /servers 七节点手建(exec/startup/crash 族/password/pflocal)/
   Linux loop 挂后脏旗=Hurd RO 挂(e2fsck 律镜像版)/
   runsystem.hurd 链=/usr/libexec→/etc/hurd 层(postinst 缺位
   手补)/ext2fs 模块 `-w` 可写旗。
3. **②a 编译链收官三修正**(buildd 对照路胜:postinst/setup-
   translators 对照立功):① **setup-translators 必须步**——
   --foreign 树 /dev 与 /servers 全空,guest 内
   `sh /usr/lib/hurd/setup-translators -K` 一次落地(-snapshot
   靴每次重跑;host 不可代=passive translator 记录 Linux 写不
   进);② **loader 符号链剥除**(/lib/ld-x86-64.so.1 双层链→
   cp 实文件,cc1 类大件偶发死面);③ **libgcc 组序律**(libgcc.a
   入 --start-group 内,组外前置=archive-order undefined)。
   手动三段编译全通(cc1→as→ld)+readelf 文件闸过(ELF64/
   X86-64/UNIX-GNU/EXEC)。
4. **②阻塞三实缺(非组装错)=64 位 port 真问题**:console-run
   `/dev/console` EACCES(**手修成**:setup-translators 后
   `settrans -c /dev/console /hurd/term /dev/console device
   console` 单发即通;**与 setup-translators 同行连发=Device
   busy,分令单发=成**;/dev/zero EACCES 同族第三成员=chrdev
   活挂即拒)/posix_spawn ENOENT(gcc spawn cc1 特异,dash
   fork+exec 全活=spawn 路径面,候刀)/cc1 偶发抖(boot 间)。
   降级壳子进程输出断=**文件中继术**正形(输出重定向文件+
   cat 回读);guest 内 heredoc 必引号防 `$()` 本地展开假绿。
5. **137 静态件即死=双层根因十四靴定谳**(分钟级假设证伪节奏):
   排除链=RWE 栈双向夹逼证伪(-z execstack/noexecstack 四件,
   GNU_STACK flags 随 -z 翻转而生死只随 -static)/exec 无 interp
   路径无罪(freestanding 三活)/高址无罪/TLS 终审无罪(phdr
   手术真 PT_NULL)/RW LOAD 无罪/GNU_PROPERTY 无罪(Debian
   ld.so 无此 phdr=paradox 破案)/镜像形状假设全灭(phdr 同形
   生死分)→**crt1.o 输入级定罪**(最小对偶:stub2+crt1=死,
   stub2+crti/crtn 无 crt1=活)→手写汇编指令级(**pop [rsp] 单
   离=死**/addr32 call 单离=活/hlt 首指令=死)。**L1 根因=
   gnumach x86_64 初始 rsp 指栈映射 exclusive 上边**(读
   [rsp-8] 活/[rsp]/[rsp+8] 死/`lea -16(%rsp),%rsp` 降址后
   pop 活=修补原语);**L2 层=真 libc x86_64-Hurd 静态 init 内
   再一处早期 fault**(crt1 pop 字节手术 push 置换重链全通后
   仍 137;落点 exception port 设立前,crash 横幅仪器不可见,
   stub-ladder 法候)。两层皆上游真问题(buildd 全动态永不踩)。
6. **死亡形态两族=崩溃取证仪器**:libc init 后 fault=
   `/hurd/crash` 横幅+EXIT 139(**横幅带 PC 链全打=新仪器**);
   init 前 fault=异常端口未设窗→内核默认 task terminate=静默
   "Killed"137(exec.c 1481-1496 task_terminate;旧址空间
   vm_deallocate 点-of-no-return 于 1246)。**操作面律:guest
   自建探针一律动态链接形,-static 治愈前禁用;②b 活体验收走
   bootstrap 直启路**(grub module 行=gnumach 内核侧装载,
   acpi/ext2fs/rumpdisk 三 static 件全 boot 活,免 exec 服务器
   双 bug 零干扰)。
7. **手术操作法四笔**:od 钉位双读(-N16+-j5)先行,crt1 pop 在
   .text[5](31 ed|49 89 d1|5e);**dash printf '\0ddd' 只吃 ≤2
   位八进制**('\0220'=0x12 0x30 两字节坑)→单字节生成用 dd 从
   同文件抽(byte[13]=50 push %rax 实战,写 [rsp-8] 已证可读,
   rsi 垃圾值 Hurd libc 忽略);无 crt1.o 链接=hidden `_DYNAMIC`
   undefined(crt1.o 背后供此定义,whole-archive 强拉 dl-support.o
   同病=whole-archive 路线退役);objcopy --update-section 原位
   手术保 relocs。
8. **misc**:console 手修正形=setup-translators 与 settrans
   分令单发;陈旧 watcher(硬重启遗物)清场纪律;B /tmp 政策
   2026-12-09 改 tmpfiles.d age 形(const §6 探针场行已录);
   串口证据 w20a~w20u 十四份入 `tmp/evidence/hurd64/`(add -f,
   571ec38 先例形)。
9. **②b 建制役(2026-12-09 w21a→w23f 三十余靴;用户拍 ②b 先
   行)**:salsa git 通道直通(hurd-team/rumpkernel tag
   `debian/0_20250111-6`;raw URL 被墙但 git smart-http 通);
   **host 交叉路否决**(sid main amd64 有 mig-x86-64-gnu/
   binutils-x86-64-gnu 但无 hurd-amd64 交叉 gcc;ports 档
   Architectures 无 amd64 峰)=guest 原生建制正路;guest 盘
   3G→7G(qemu-img resize+sfdisk 扩 p1+resize2fs;MBR eb 63/
   UUID 不动 grub 无恙)+树 704MB 去 .git 入 /root/rump-src+
   build64.sh(debian/rules 改编;正形档=`tmp/scripts/hurd64/
   build64.sh`:HOST_CC=TARGET_CC=全路径 gcc-15/NETBSDSRCDIR/
   -m amd64/-V 全套/MIG=mig)。
   **补件链四条(缺件→咬→补)**:① /usr/local/bin 目录缺→gcc
   裸名无处安链→mkdir+gcc/cc→gcc-15 链;② awk 缺→nbmake
   bootstrap 的 config.status("awk: not found")→ports
   pool-hurd-amd64 mawk deb `dpkg-deb -x` 入像+awk 链;③
   zlib1g-dev 缺→tools/compat configure("zlib must be
   installed in a compiler-visible path")→zlib1g+dev deb
   入像;④ tooldir 布局缺→collect2("cannot find 'ld'")→
   /usr/x86_64-gnu/bin/{ld,as,nm,ar,ranlib}→/usr/bin/* 链。
   **posix_spawn ENOENT 大翻案(错误码归因范式,最小复现证伪
   律)**:最小复现 `posix_spawn("/bin/ls")`=spawn=0 st=0
   **活**→spawn 机制无罪→真因=**gcc 驱动 exec-prefix 解析**
   (裸名调用 argv[0] 无路径→前缀解析败→回退裸 'cc1' 落
   spawnp→PATH/CWD 查无=ENOENT);**全路径 /usr/bin/gcc-15
   调用+tooldir 链=GC=0 R=42 全链治愈**——非 spawn bug,工具
   链布局缺件;操作律=驱动一律全路径调用。
   **tools/compat Hurd 宿主=上游空地判词(十六轮补件链定谳)**:
   librump 包 hurd-amd64 **零**(ports 索引无 librump0 系;
   hurd 包 Depends 写着 librump0=不可装依赖;buildd 从未走通
   此路)→debian/rules 的 hurd 支=仅 hurd-i386 曾活;tools/
   compat(nbtool 层)在 Hurd 宿主=未移植空地——补件迷宫:
   util.h(raise_default_signal.c **无守卫 include**,NetBSD
   专属头)/sys/featuretest.h/sys/endian.h(Hurd glibc 缺)/
   machine/ansi.h 链→垫片法死路(**NetBSD 头遮系统头=类型
   冲突层**:__mbstate_t/efopen conflicting types=真移植级
   缺口);源上单行补丁(去 util.h include)可过一个文件但
   rb.c/rbtree.h 链继续咬。**诊断操作法**:od 钉位双读/dash
   printf '\0ddd' 只吃 ≤2 位八进制(两字节坑)→单字节用 dd
   同文件抽;compat 陈旧 config.cache 拦 nbtool_config.h 再
   生→清+手动 configure;guest FS pkill-9 后 RO 挂→
   `fsysopts / --writable` 现场救转;mount 手术的 losetup
   返回**必须接变量禁字面设备名**(loop0 snap squashfs RO 拒
   写=虚报无伤实录);netbsd 树头寻位=src/include、src/sys/
   sys、src/sys/arch/amd64/include(machine/ 别名)、src/
   common/include 四位。**证据**:w21a~w23f 串口日志 57 份+
   build64.sh 正形档入 `tmp/`。**候拍**:②b 路线重决策——
   (a)Hurd 宿主 compat 移植续打(上游级移植工程)vs(b)交叉
   gcc 自建(B 上建 x86_64-gnu cross gcc 对 guest libc0.3-dev
   sysroot,tools 留 Linux 熟路=32 位 vbench 线架构映射)vs
   (c)Guix 配方借力(Guix 有 proven hurd-amd64 rumpdisk 建
   制)。

## 坑账 · 通用 ops 面(远程/构建环境操作面;2026-12-10 bootstrap 攻坚
+内核农场取证;2026-12-11 用户令自根仓 AGENTS 迁居归卷)

> 坑账归居律兑现:两波 ops 坑账原落根仓(bootstrap 15:58/农场 22:55
> 两 commit),本卷为正位,根仓不再留副本。全展开方法论 =
> `.mingspace/hurd_bootstrap_debug_ming.md`(17 节)+
> `.mingspace/live_window_breakpoint_ming.md`(6 节);12-10 役账
> 五笔见 todo 即时账。

- **pgrep 对 15 字截断进程名恒不中**——进程 comm 截 15 字符
  （qemu-system-x86_64 → comm 存 qemu-system-x86），`pgrep
  qemu-system-x86_64` 永空、`pgrep -c` 零输出被误读成进程死——
  误报「守护已死」实为活着持锁（下轮启动报 image lock 冲突才现形）。
  查活正形 = `ps aux | grep [首字]emu` 括号技（防 grep 自咬）或
  `pgrep -f` 全命令行匹配。
- **pkill -f 自咬再犯（家法多次复犯实证）**——ssh 远端复合命令行
  含模式串时，`pkill -f "模式"` 把宿主 bash 自身匹配进去 → 宿主
  137、ssh exit 255、后续命令全不跑零输出。**pkill 单笔成令**家法
  重申；批量清理正形 = `ps aux | grep [模]式 | awk '{print $2}' |
  while read p; do kill -9 $p; done`（括号技防自咬）。
- **远端长进程起法 = setsid nohup 全重定向 + 尾 sleep 1**——裸
  `nohup cmd &` 后立即断 ssh：① nohup 只压 SIGHUP，sshd 会话清场
  仍可连坐杀进程（后台跑一段后莫名死）；② 不重定向则子进程持
  ssh 的 fd，ssh 永不返回（客户端超时假象）。正形：
  `setsid nohup cmd </dev/null >log 2>&1 & echo UP; sleep 1`。
- **多段锚 patch 的转义泥潭**——插桩/改码脚本经 ssh 多层引号 +
  python heredoc 传递时转义逐层失真（python 源里的 `\n` 到远端
  文件成字面 `\n` 或反），锚按记忆写必 miss、assert 炸且已写段
  全飞。**正形 = 本地生成 patch 脚本文件 → scp 落地 → 远端
  python3 执行**；落 patch 前 `grep -n` 锚现文（cat -A 验不可见
  字符），锚按实文不按记忆。
- **/tmp 重启即清，跨重启资产一律住 stage**——镜像/档案/工具
  脚本/桩备份住 stage 专项目录；/tmp 只放单轮可丢件。开机后
  第一件事清点 stage 资产清单（上役位图）再开工。
- **系统区 444 权限预判**——sysroot/destdir 等构建系统目录默认
  只读，`cp` 落位 Permission denied 后再补 sudo 是双跑浪费——
  系统区落位直接 `sudo cp`（双机实证两轮）。
- **zsh 两咬**：① `=word` 开头参数（`echo ===`）触发 =command
  展开报 not found——`=` 开头参数一律引号包；② glob 无匹配直接
  报 no matches found 中断整条链——`rm -f *.deb` 类先 ls 验在场。
- **管道吞 exit**——`cmd | tail -1` 后 `$?` 是 tail 的，cmd 编译
  失败被吞、后续 && 链照跑换错档（假读数源头）。判 cmd exit 用
  `cmd > log 2>&1; echo EXIT=$?` 或 zsh `${pipestatus[1]}`；
  && 链中 cmd 不套管道。
- **档案落位双端验**——ar r 换成员后立即 `ar p 档 成员 | 提取 >
  临时件 && nm 临时件` 双端验（档案侧+成员侧各 grep 一次）；
  ar r 的成员文件用全径（cwd 错位时 ar 静默不吃、exit 0 假象，
  实证：刀后档内符号仍是旧形，下一轮启动才现形）。
- **gdb×qemu stub 协商毒源=宿主 ELF 的非主流 OS ABI**——载
  GNU/Hurd ABI 的 exe 连 qemu gdbstub 报三连假象（g-packet
  形长失配 "expected 308 got 608"+「No hardware breakpoint
  support」+`set architecture i386:x86-64` 拒认——架构明明在
  合法表里），真因=OS ABI 处理路径毒翻 XML 目标描述协商。
  正形 = `gdb -iex "set osabi none"` 启动（-iex 先于 exe 加载
  生效），连接落复位向量干净+hw 断点即刻可种（实证：修后
  四 hw 断点全武装零假象）。
- **hw 断点按线性地址咬所有任务**——qemu gdbstub 的 hw bp
  无地址空间隔离，同基座静态 exe（0x400000）的其他任务
  （arbiter/acpi）路过同址=假咬连发。正形 = 补丁字节做哨
  条件 `condition N *(unsigned char *)ADDR == PATCHED`
  （内存读走 m-packet 恒可信），一次解决任务判别+补丁活体
  自证；停点上下文再核一遍（rsp 段位/内存哨字节）防 1/256
  巧合。**寄存器读回双源律**：gdb info registers 偶发垃圾
  （形错位，读到全错值），qemu HMP monitor `info registers`
  布局自洽——断点流控用 gdb、寄存器快照用 monitor、内存读
  x-exam 双侧可靠。
- **二进制手术转义泥潭（dash printf 版）**——远端 /bin/sh=dash
  时 `printf '\xeb'` 输出字面 4 字节 "\xeb"、`printf '\0353'`
  八进制吞位只吃 2 位（写 0x1d 而非 0xEB）——多字节转义在
  dash 双咬。正形 = **python3 直写**：
  `python3 -c "f=open(p,'r+b'); f.seek(off); f.write(bytes([...]))"`
  + 全锚 assert（旧字节序列校验）+ `cmp -l | wc -l` 差异计数
  对账；手术完 objdump 反汇编双端验。
- **印通道先验编译产物再信**——源码里的印可能编译期蒸发
  （MACH_PRINT 宏展开为空：源码有印、反汇编零调用，全 log
  零印误诊「通道坏」）——判印通道可靠性 = 反汇编核「产物里
  有没有」；活通道也可能分块缓冲滞留（串口尾≠实际进度）。
- **串口滞后误标律**——serial 日志分块缓冲，「最后可见印」≠
  「实际卡点」（三标「X 处冻」实为 X 之后几个函数的死锁，
  哨阵/CPU 态实锤后翻案）。判卡点三源互证：CPU 态（monitor
  HLT/CPL）+ 哨阵咬合序（末咬址+未到哨）+ 串口（只作旁证）。
- **grep -c 零匹配 exit 1 连坐 set -e**——`grep -c` 零匹配时
  exit 1，脚本 set -e 即死（实证：统计零命中行杀掉手术脚本
  后半段）。统计用途加 `|| true` 或改 `grep -q` 显式分支；
  **姊妹条：`pkill -x` 零匹配同样 exit 1**（重启脚本首行
  pkill 空杀即整脚本夭折）——set -e 脚本头部清理命令一律
  `|| true` 垫底。
- **冻场取证 CR3 语境墙 → pmemsave 快照法**——挂死停点落内核
  idle 态时 gdb 用户态地址全不可译（Cannot access memory），
  且全车停摆的死锁=哨阵零哨点（借语境换挡的路也封死）。正形 =
  monitor `pmemsave 0 0x80000000 ram.bin` 全机物理内存落盘 +
  本地内容签名扫描（已知部分内容的结构按字节锚定位物理副本，
  32 字节上下文人筛）——翻译依赖清零，快照可携离线后补任意
  字段取证。**HMP 文件名 `/` 开头撞表达式解析**（invalid char
  in expression）——pmemsave/save 类命令一律相对路径（落
  qemu cwd）。方法论全量：bootstrap_debug_ming §十三。
- **大文件迁移术：单管塌速即分块并行**——双跳 ssh 管迁 7.5G
  塌到 1.2MB/s（三腿瓶颈+握手抖动），正形 = `split -b 940m`
  N 段 → N 路 `gzip -1 | ssh | gzip -d` 并行（聚合 3×+ 提速
  实测 20MB/s）→ `cat` 拼装 → **字节数+md5 双端对账**收官；
  部分 已传前缀不可续（gzip 流无偏移），弃传重走不心疼。
- **watcher 反模式三连（压病机实录）**——① 远端命令恒 `exit 1`
  → until 永循环；② watcher 内嵌 `pgrep -f "模式"` 自匹配自身
  命令行永真 → 永循环（pkill -f 自咬姊妹）；③ 基线计数法漏
  首咬（循环启动前已发生的命中作基线 → 首个停点没人喂
  continue）。正形：终止条件显式可满足（grep -q 找到即
  exit 0）+ 计数对账含启动前基线 + 有界窗（seq N 封顶）+
  监工环（supervisor 自动续轮）；病机观察期先把存量孤儿
  watcher 全清点再开新（二十余个无限 ssh 轮询曾轮番压脆弱
  机器）。
- **取证快照会被下轮跑制覆盖**——pmemsave 落盘文件（ramXX.bin）
  是固定名，下一轮跑制脚本 `rm -f` 同名即清（实证：ram55 系被
  rd57 覆盖，楔死态学证据只剩卷面文字）。判词落卷要快；关键态
  学快照落盘即 `mv` 改名归档（stage 目录），跑制脚本 rm 名单不
  触归档名。
- **自研内核装载器的 ELF 接受域**——phdr 表迁移（e_phoff 改指
  尾附段）被拒（头区表假设/AT_PHDR 公式出未映射址）；尾附新
  PT_LOAD 可过但头表手术有装载面风险；**正形=征用 PT_GNU_
  PROPERTY 条目原位改写**（CET 提示注记，内核类装载器不消费，
  p_type=0x6474e553）——头表零手术=装载面零风险。手写 cave 机
  器码后必 `objdump -b binary` 反汇编逐指令验码（REX.B/W 位错
  一枚=写飞内存：`mov %r8,%r9` 发成 `4c 89 c1` 实录，B 位缺=写
  rcx）；trampoline 每次 call 前 rsp%16 须归 0。
- **跨 boot 常量互证破循环 + 约束法先验映射粒度**——内存签名
  扫描定位结构时，"长得像"是循环论证；确定性分配下 mtx/cv 指针
  三 boot 逐位同值=身份铁证，物理落点跨 boot 逐位复现=地址册值
  终验。mod-2MB 约束仅对 2MB 页映射成立，4KB PTE 碎片映射下失效
  （页内不变量只有低 12 位）——上约束前先证映射粒度。**长窗判
  死稳：12min 零增长先行**——TCG 慢放下超时链=分钟级爬行，「冻
  结」未满 12min 不得写死（rd64：13min 零爬行否决超时链假说）。
- **探针印=双重污染，正形=零副作用计数器钩**——console 印每印
  =一次 RPC（印钩打在被钩函数覆盖的调用面=无限自套递归）+时序
  微移（竞态类冻结可被印「治好」=假阳性治愈）。正形=钩内仅
  `incl [cave 数据区 dword]`，冻结后 pmemsave+页签名（计数器旁
  埋 8B 唯一常量）定位读数。**jmp 钩位移必须整指令边界切**——
  objdump 先验边界，多字节 imm 尾字节最易漏（12B 截断 7B 指令+
  复刻缺尾字节=两次静默早崩实录；imm 尾 0x00 被后继 push 粘进
  立即数=解码全移），复刻全量 objdump 逐指令对拍。**boot=竞态级
  联**——自研内核 bootstrap 多任务链逐段竞态，「冻结位」=该轮竞
  态落点，跨 binary 比对须同轮同位；探针「治愈」=时序移非修复
  （rd65：三印=三次 RPC=老冻位自动化解，「ch1 回包之死」假闸现
  形）；补丁 inert 判定用计数器（钩子从未执行=计数 0=早滞与本
  补丁无关），环境漂移用基线 A/B 同窗对照。
- **计数器钩的旗标雷与派生脚本改名律**——`incl` 毁 EFLAGS：位
  移区尾接条件跳转（cmp→je 活链）时，inc 必须 pushfq/popfq 包
  裹（实测锚：mig_get_reply_port 前序 `cmpb→je`）；mov 类存取
  不涉旗标可在窗内顺手做（如末态捕获 kret/回包字段入 cave）。
  **sed 派生跑制脚本改名必须全量覆盖资源名**（SER/MON/LOG/fifo
  四件套）——只换主名漏 socket/fifo 名=与上轮残留相撞（rd68
  mon65/gdbin65 实录，双 qemu 僵局一轮）；**开新跑前清旧跑制脚
  本进程本身**（qemu 被杀后旧脚本循环空转，会再 spawn 新 qemu
  污染下一轮）。**资源名与役名不同字面时 sed 锚按资源名不按役
  名**（rd77 派生再犯：`s/rd75/rd77/` 只中注释行，SER= qemu-u75
  的 `u75` 字面漏网——派生后必 `grep -nE "新名|旧名"` 逐行核）。
- **等条件看门环的哨条件对准产物实态不对准包清单**——cross64
  auto-fire 哨守 `/usr/include/gmp.h` 而 libgmp-dev 装完头文件住
  multiarch 径（`/usr/include/x86_64-linux-gnu/gmp.h`），哨等到
  天荒地老；且链早已完工（build-status 三 DONE）——**哨条件先查
  产物在不在，再谈等什么**。
- **objdump 窄窗取头尾字节用 head 不用 tail**——`tail -5` 剪掉的
  恰是入口首指令（位移窗字节全谱靠头部），锚字节采集一律
  `--start-address=入口 --stop-address=入口+N | head`；或 python
  直读文件字节（vaddr−DELTA）免剪裁。
- **glibc 符号别名族是钩位雷区**——`write`/`__write`/`__libc_write`
  三别名同址但 **`__write_nocancel` 独立成桩**（stdio 内部写走它
  不走别名族，rd75 WRITE 孔全零破案）；钩 stdio 下游前先
  `objdump _IO_new_file_write` 核实调目标再选钩位。
- **快照按内核符号直读**——自编内核带全符号（nm 地址−高端映射基
  =物理址）+ DWARF 偏移（`gdb -batch -ex "ptype /o struct tty"`
  一发精确布 offsets），快照=符号直读零搜索；配内容锚验真
  （tty.t_start==comstart 才信读数）。**符号勘定值随内核重编
  漂移**——读谱器/账本里的符号硬地址是勘定产物，内核每轮重编
  .data 布局漂移（rd79 值在 rd83 内核错位 0x20：读数槽全错位
  但 magic 碰巧对齐=假绿温床；错位读数还能与旧役战报数值「巧
  合」吻合）——内核换版后符号必 nm 重勘随役入账本，读数怪异
  先核符号坐标再核行为。
- **活窗断点法（跨 CR3 语境墙的唯一刀）**（rd84/85 楔死取证
  两役实证；全量=moonbit-hurd 茗篇 live_window_breakpoint_
  ming.md）——楔死「谁卡在哪/谁没归/谁等谁」是过程性问题，
  快照验尸只能看终态，**断点咬合次序本身就是执行流实证**（一次
  咬合事件顶五轮推演）。正形：hbreak 一律（软断点 0xCC 在多副
  本 text 竞态下可永不咬，rd84「bp3 永不咬=未归」判词被 rd85
  hw 双咬翻案——**「不咬」缺席判存疑，「咬」才实证，证据地位
  不对等）+ 哨字节条件（`*(unsigned char*)ADDR==补丁首字节`
  防旧副本假咬）+ 咬停时 CR3=被咬任务 vaddr 直读可信 + HMP
  旁路读 vCPU 终态（RIP/HLT 一句顶三推演）。**计数器恒零先问
  测量点位置**——计数器排在卡点之后（如 inc 排在卡死的 call
  后）=恒零测量假象非行为真相；取证钩双层布防（入口+中段），
  单层链恒零无判读力。
- **中断面三线对账（rc=0≠线对）**（rd85 实证）——注册返回
  D_SUCCESS 只证内核按 id 忠实执行（ivect+unmask 全做了），不
  证「该线是真中断线」；三线对账：①注册线（install 实参断点
  直读）②真中断线（qemu 面读中断源：兼容模式 IDE=ISA 14/15
  直连、PCI 设备=INTx line）③unmask 线（info ioapic pin
  masked 位）——三线不一致=线错配，机制无罪、线号有缺，修复
  谱完全不同（机制未执行=修代码路径；执行了参数错=修数据/配
  置面）。姊妹条：PCI 兼容模式设备中断不走 INTx（line 寄存器
  空），cookie 链取线值先勘设备拓扑（info pci 的 IRQ 行在场
  否）。
- **判词自纠链=勘定法的常态**（rd85→rd89 五轮实录）——楔死归因
  每轮勘定砍半搜索空间，判词逐轮自纠（线错配→establish 未发生
  →unsched 内部→create 面→ack/post 段），**证伪价值 ≥ 证实**；
  每轮判词落卷带「候自纠」自觉（判词=当轮最优假设非终审），下
  一轮咬集反证即翻案不护短。
- **孔计数器=手术有效性自证**（rd88 实证）——手术类修复（二进
  制孔/源码 patch）的第一读数=孔计数器：恒零即「手术无效」直
  判（孔位在卡点下游/字节未生效/副本错），无需再猜行为面；rd88
  B1' 孔恒零一读定谳手术位置错并反推 rd87 判词自纠。家法：手术
  孔计数器双层布防（孔入口+卡点疑区），单层恒零无判读力。
- **断点法三则操作律**（rd86/87/89 实证）——①**单 gdb 双
  symbol 面**（file wrapper+add-symbol-file 内核，两域断点同轮
  咬序，两轮分立跨轮错比不再）；②**咬后必 continue 再读后续
  咬集**（咬停态计数冻结=观测假象，放行后才见真冻点）；③
  **continue 深处 stdin 不处理**——改断点须先停 target（HMP
  stop→gdb SIGINT 停→逐批塞 delete/hbreak→continue），run 态
  塞令全排队不处理（rd89 实录一轮）。
- **跨轮咬面竞态漂移**（rd85 判「v2/v4 面不咬」、rd88 轮
  dvb=225/dsw=83 活）——咬面本身跨轮漂移，**同轮内咬序才可信，
  跨轮咬面只作定性不定量**；观测面资源名走生成器派生（id 切役
  后 qemu/serial/mon 自动 <役名> 系，手打旧 sock 名连坐一轮实录）。
- **楔死死点=注册后 ack/post 段**（rd89 定谳）——两通道 establish
  注册全部完成（install 双咬）而 schedule 后端零咬（main 从未
  醒）=intrthread 用户态 register 后 device_intr_ack→sem_post
  链卡（ack 卡则令牌永不发）——**「注册全完成+等待者从未醒」
  组合判读直指令牌传递段**，候 ack 面双面夹（用户态发不出 vs
  内核 ds 层卡）。
- **副本驻留≠执行漂移**（rd95 翻案 rd94 实证）——物理内存多副本
  驻留是常态（文件缓存/执行映像按需分页/引导残页三源，rd95 期甲
  实测三组 text 页+两完整 cave+孤份 PR 页并存，全同代），但**执行
  流漂移是另一回事**：rd94 把「UNSCHED PR 零咬」判成双副本漂移，
  rd95 四站贯通（EST PR→体起→窗首→UNSCHED PR，同 CR3 同补丁面）
  一轮翻案——**零咬读数先怀疑观测面（断点残缺/时序/观察窗）再
  怀疑执行面**；「咬面竞态漂移」类家法的怀疑对象从执行面改判
  观测面。判据律：翻案只需同工法复测一轮贯通，无需新理论。
- **同址双断修正形**（rd95 定形；勘形指令=用户拍）——两副本是
  同一二进制的两份物理驻留，**VA 布局同构**：hbreak 按线性地址
  咬合，单断自动咬两面，无需双断点；判别在咬停瞬间两读数——
  ①字节面直读（窗首 E9=补丁面在跑）②**CR3 四层 PTE 手走 VA→PA
  对物理清单分组**（PML4→PDPT→PD→PT 逐级 xp，2M 大页判 PS 位）。
  断点站选位补一刀：窗首站（补丁 jmp 位本身）比 PR 站多一层
  「流到没到」判读力（rd95 新设窗首站即咬，rd94 漂移判的隐含
  前提「体起咬后必达窗」当场验真）。
- **离线物理清单刀**（rd95 期甲定形）——楔死快照 pmemsave 离线
  扫，零引导零打扰：多模式代际判别布防（三站补丁 jmp 前缀+站间
  相对距核对+代际判别孔+PR 段指纹），计数出副本组×代际×完整度
  三维清单。**PR 段结构禁手推**——生成器印记（pushfd+inc counter
  rip-rel+popfd+back-jmp，captures 孔再带 mov+call 动作）手推
  rel32 必错位（rd95 ELF 验证两误实录），指纹一律从 ELF 手术件
  自身 dump 真值再布防。
- **页匹配刀守卫两则**（rd95 期丙实录）——①**指纹禁落零域**：
  「几乎全零」的 padding/bss 页不跳过时，32B 零指纹在 GB 级 dump
  命中数百万候选逐个全页比对=海量慢循环（CPU 时间停涨假象）——
  守卫=低信息页（非零字节<64）跳过+四段取最高熵指纹+候选数上限；
  ②**文件尾页整页比对天然失配**——装载页尾清零 vs 文件无 padding，
  EOF 页（页内仅部分有文件字节）比对须截到文件实际尾再 diff。
- **free list 指纹与 DMAP 判别**（rd95 期丙定谳）——已回收页的
  指纹=**页首零域被内核地址重复对填满**（自由页链表 next 指针），
  页中后段残留原内容（PR 段逐位一致作证）——「整页≠文件」先 diff
  差异分布再判身份，别急着当篡改。**PTE 的 G 位+RW=内核 DMAP 全局
  映射项，不算活语境使用**——「有 PTE=活进程」误判源；判活语境
  须去 G 位或页表树上溯 CR3。gnumach DMAP 窗口有限（2G 顶域帧无
  DMAP 项实录），零 PTE 帧=纯孤儿页非异常。
- **「楔死」三面合判律**（rd98 实证，rd84 副作用判活家法扩面）——
  串口静默≠死（ACPI/探测类长静默段两轮假楔死实录）；
  machine_idle+HLT≠全机死（rd98:线程级卡死，main 线程活跑 init、
  bootstrap 起 acpi 到 PASS——「全机无人可跑」只证**当前 vCPU**
  无任务）；判死=**bp 咬面+串口+寄存器+副作用四面合判**，单面
  「死」读数一律挂疑。
- **回溯链定咬归属**（rd98 首咬实证）——断点站设在共享函数
  （mutex_lock 入口类）时**任何调用方都咬**，咬≠本流——bt 回溯
  链定归属先于判读（rd98 首咬以为是 establish 的 mutex，回溯
  链 `←__pthread_alloc←__pthread_create←main` 当场改判另一线程）。
- **手术孔位语义复核律**（rd96-98 判词自纠链第六环）——二进制
  手术「等价形」的判定须**流序对拍**：patch 源码形的语句顺序 vs
  二进制孔的执行序逐位对——孔位在**依赖环**里（回归依赖孔内产物：
  unsched call 不归→孔不可达→create 不执行→无人唤醒→永不回归）
  恒零咬恒零计数。孔计数=0 有第三种解释=**布局性死锁**（非漂移
  非孔位错），候刀=流序重排手术（前插至依赖上游）。
- **DR 满配假咬面**（rd99/99b 实证，rd55 配额 4 家法修正）——
  qemu stub hw 断点 4 枚满配时**咬集畸形+读数语境错乱**（实录：
  窗首站只咬 1 次而下游站咬 3 次[物理上必经]、孔计数器读 0[单步
  形重测 inc 完全正常 counter=1]）——满配读数一律存疑，**实战
  ≤2 枚**；畸形指纹=「下游站咬次>上游站」+「计数器/内存读数与
  指令轨迹矛盾」双征现形即弃读数换单枚重打。单步形（单枚布防+
  stepi batch+逐步读数）=咬面可疑时的终验刀。
- **stub 旁路律**（rd103/rd96 并档定谳）——qemu gdb stub 对
  **特殊内存域**（MMIO/设备模拟区）的读写皆**旁路 MemoryRegion
  模拟**（RAM 直写语义，不触发设备层）：四形写全死实录（set {}/
  set variable/字节/字，window 恒值 select 写不生效）；读半通但
  select 写失效则寄存器身份对不上格，读数全挂疑。**例外=断点
  咬停态的普通 RAM 域**（rd95 咬停走查全正常）。活窗改硬件状态
  的路=**内核 debug 印轮**（内核侧正形读法 printf 面一次全揭开），
  非 gdb 写。**monitor-stop 与断点咬停是两套停止机制**——外部
  stop 后 gdb 须 SIGINT 同步（rd89 家法缺步实录）且 stub 读仍
  失效（rd96 同现象），断点咬停态读才可信。
- **多路并存信号**（rd105/107 实证）——「端到端印」与「中途读数」
  矛盾（中途刀已验证生效，端到端读数不变）=**存在第二条路**的
  信号：同语义多路径并存时（tag 函数面 vs 符号函数面、machdep 钩
  vs 普通路径），修一路不动他路——**矛盾即路普查令**：grep 调用
  拓扑（call 清单）+tag override 表考古（.ov_* 表项），两路面全
  修才算修完。rd105 实录：pci_intr_map 刀 stepi 双证生效但
  install 印不变→IDE 走 tag rd_intr_map 直传 9（第二条路现形）。
- **锁内 printf 引导崩**（rd104 实证）——simple_lock_irq 持锁中
  printf（debug 印轮）=引导黑屏（二分定谳：含印崩/撤印通）——
  debug 印的落点禁入锁区间，印在锁外（unlock 后）或改用计数器面。
- **旧手术考古律**（rd108 实证）——现役二进制里的每一处 NOP/补丁
  必须**考古出身**（哪轮打的/当时动机/前提是否仍成立）：前提消失
  的旧手术=过时伤，继续背着=行为不可解的暗账。rd108 实录：intrthread
  四发 NOP 是 Gate2/3 时代打的（当年内核 device_intr_register 服务端
  缺失返 D_INVALID_OPERATION），rd104 内核服务端已活后旧 NOP 反成
  伤——撤之恢复 register 面。判据：diff 三份代际二进制同地址字节+
  手册勘该轮判词。
- **源码真值律**（rd108 实证）——二进制手术前**先读 stage 上对应
  C 源**（rumpkernel-src 树在盘）：struct 布偏/调用约定/语义裁决
  全部免费拿，反汇编只证「现状」不证「意图」；malloc 尺寸+movups
  打包序可交叉实证布偏（rd108 实录：struct irq malloc 0x50 定谳
  intrline@0x20/sema@0x28，todo 旧猜免考古）。**修语义照源码抄，
  修位置照反汇编勘**。
- **boot 期令牌律**（rd108 三形迭代定谳）——rump_init autoconf 期
  内组件侧只有**单执行上下文**：①`unschedule`=boot-interlock 循环
  等待（attach 未完 boot 不推进/unsched 等 boot 推进=互等，「不归」
  机制根）；②持上下文阻塞等待（sem_wait 等 intrthread）=协作者
  `kthread()→hyp_schedule` 取不到令牌饿死环。**boot 期跨上下文
  等待的唯一活形=fire-and-forget**（查/填/建线程后立即返回，
  attach 完成→上下文释放→协作线程异步续跑）——rd108 v3 实录：
  establish 贯通+双通道 attach 首次达成。判据：HMP stop 读
  RIP=machine_idle+HLT=全员阻塞死锁形；四站咬序+后站零咬=饿死
  链定位。
- **HMP xp 物理读不适用模块 VA**（rd108 实证）——qemu monitor
  `xp` 走**物理地址**不吃当前 CR3，模块（用户任务）VA 有独立映射
  时直读=错位读数（0x774004 物理≠ctrA）——读用户任务内存正形=
  gdb 断点咬停语境（stub 例外面）或 pmemsave+页表手走；HMP 寄存
  器/stop/系统态读不受此限。
- **移植味形禁吃旧律**（rd109 实证）——编旗律的「真身」判词带
  arch 语境（律 6 HYPERCALL=i386 特诊：彼处硬件形=近 NULL 陷），
  **跨 arch 移植禁平移**：amd64 实测调用面 x86_curlwp（gs per-cpu）
  392:1=移植真值机制，TLS 重定向刀反更早冻（boot 主路径 TLS 不被
  rump_lwproc_* 维护）——判别法=调用面计数+冻深 A/B，单变量一刀
  N 跑定稳，错即回退（irqfix107→106 已回灌）。
- **竞态系统观测扰动**（rd109 实证）——冻结深度随轮漂移的竞态
  boot 里，断点咬停的秒级停顿=**观测扰动源**（rd109b 早冻疑此）：
  判冻深分布用无 gdb 纯 boot 采样（N 跑），断点轮读数只作机制
  勘定不作深度判据。

## 链路图(三段全通,2026-12-04 终形)

```
[宿主] nightly moonc(MOON_HOME=~/kvm/moon-nightly)
→ moon build --target llvm             # 产 .core + runtime .o(宿主靶)
→ 手工 link-core … -target llvm -llvm-target i686-pc-gnu -o i686.o
                                        # ← i386 目标码 ✅
[宿主] clang -target i686-pc-gnu --sysroot=~/kvm/hurd-sysroot/root
→ runtime C 26→19 件 i686 .o(SYSTEM allocator;无 stacktrace)
                                        # ← ILP32 体检 19/26 ✅
[scp] i686.o + libmoonbitrun686.a → guest(ssh -p 2222 root@127.0.0.1)
[guest] gcc -static -o mb-hurd i686.o libmoonbitrun686.a -lm
→ 真机跑:hi ✅ MOONBIT-ON-HURD=0(2026-12-04)
```

宿主侧全径静链形(备用,当前被坑账·真机段 3 号判词卡住):
`ld -m elf_i386 -static crt1/crti/crtbeginT + obj + libc.a+libgcc.a+
libgcc_eh.a + crtend/crtn`(参 .mingspace/ming_hurd.md §三B)——待
Debian libc csu 与 guest 兼容问题解开后归位。

## 家规与候令

- **工作纪律**(主仓 AGENTS 全局律全部适用;**本仓细则 = `const.md`
  常卷**——仓形定谳/VM 实验纪律/投递取证/装配纪律/收尾链固定序/
  两岸规格,2026-12-05 立卷):一步一步来(工具调用频率忌高)/三震
  报停/在途件不代改/共享树 pathspec/pkill 单笔成令/**下载物不可信**
  (独立目录、python3 -I、不执行不编译)/大流量与用户实时链路共存。
- **mbtx 分工律**(2026-12-04 37 岸重建役定谳,moonxr 先例对齐):
  环境引导段(apt/用户组/拉盘/装工具链)= **bash/系统层**,mbtx
  不合适——引导悖论:跑 mbtx 要 moonx,moonx 要工具链,工具链
  恰是引导段要装的。装好后的**常驻运维层**(环境验收/起停编排/
  部署链触发)= **mbtx 合理且是家族正形**(release_publish.mbtx
  范式:frontmatter 围栏 + 数据驱动检查表 + 三项态 + 终判锚;
  现役件 = hurd_doctor.mbtx)。两岸跑法:dev 从 bitbang6 根
  `moon run moonbit-hurd/.workspace/scripts/hurd_doctor.mbtx`;
  37 上 `moon run ~/kvm/scripts/hurd_doctor.mbtx`(装完工具链即有)。
  mbtx 语言坑(本役实录):`String::trim()` 返 StringView——
  `!=`/`contains` 前必 `.to_owned()` 收口(== 可 view 化比较,
  `!=` 不协变);catch 臂必须与 try 体同型(Output 不能配 String
  哨兵——让 raise 冒泡给外层 catch);`+` 不接 if-else 块尾
  (拼接先落 let);`derive(Show)` 弃用([0027])。
- 本目录**未入根 moon.work members**(纯文档家;将来落 MoonBit 源
  时先立自持 `moon.mod` 再商量入列——嵌套 workspace 纪律,根
  AGENTS.md 步1 ⚠ 条)。
- git 商量制(本卷 git 纪律节):commit/push 候令。本目录现状 = 全部
  未入库(`.mingspace/` 按家族惯例本地不入库;`.workspace/` 与
  AGENTS.md 的入库范围候用户拍)。
- **分簇路线**(2026-12-05 评审定谳,全展开 = hurd_os_cluster_review
  §六/§八):Hurd = 天然的能力制 DI 系统(接口 = MIG `.defs`,引用 =
  Mach port,定位器 = 文件系统命名空间,声明 = 被动翻译器),切
  **1 容器 + 7 簇 + 3 缺簇**;清单驱动 DI 只在**软区**(runsystem
  之后)成立,硬引导区是有序链(entry_hurd.cfg 实录)。
- 候令(下一阶段):① runtime `__GNU__` 四臂移植(dir/fs/tty/
  thread_pool,19/26 → 23/26——组合根读清单起服务的钥匙);② hello
  翻译器(MoonBit 实现 io/fsys 服务端);③ `moon test` 上 Hurd;
  ④ 簇数终拍(7/8)与 `clusters/` 骨架/清单 schema;⑤ 37 清场
  ~~`/tmp/hurd-auto.raw` 12G~~(2026-12-05 晚核:文件已不在,盘面
  39G 空闲;/tmp 仅余 5.4M 小件 pcap/截图,未动);⑥ guest 不应答
  广播 ARP 的机理(存疑
  不阻塞);⑦ `.playground/netbsd-rump` 补驱动本体(`git -C
  .playground/netbsd-rump sparse-checkout add sys/dev sys/arch/x86
  sys/kern sys/net`);⑧ **内核三行补丁**(收包环清零 / `pkt_size`
  下界 / 胶水层丢短帧,见环境面 2)——第一个「自编 Mach」的理由,
  前置 = i686 交叉工具链 + 交叉 MIG(未勘实),验收 = 红绿两臂各
  ≥3 掷(§十一.5 M2);⑨ **崩例抓在 pcap 面前**——把手工崩流程
  参数化成可重掷复现器(候选自变量:内存档/登录时机/命令节律),
  崩一次带着 filter-dump,拿 `len=10` 帧的线上形(来源推断撤回后
  的证据缺口);⑩ **rump-net 扩面**(「2005-2007 硬件基线」的 NIC
  真着落):NetBSD 上游组件在堂(`libvirtio_if_vioif` /
  `libpci_if_wm`(e1000 族,QEMU 直配)/ `libpci_if_pcn`,本地实列),
  **Hurd 侧胶水已在树 = `rumpnet/net-rump.c`(2024,通用
  rumpnet↔Hurd 面,ifr_name/hwaddr;§十三.3 新勘)**——boot 链
  wiring 未做(社区 FAQ 2026-01:网络仍走 DDE,rump-net = FOSDEM
  2026 roadmap);**同日晚探针:在役 rumpdisk 对 virtio-blk 也是
  「亲见不认」**(PCI `1af4:1001 not configured` 原文 = 评审茗篇
  §12.6)——virtio 运力(盘+NIC)同缺,须重装配 rumpdisk 批量兑付
  (**已立项(2026-12-05):「virtio 运力」,章程 = 评审茗篇 §13.8;S0
  同日勘定毕——rumpdisk 源在 hurd 主仓、缺件根因 = Makefile 装配
  清单、补链库名全钉、guest 四件套靶点齐、Savannah 通/github 代理死**);配套 **M2b 裁刀**——linux-dev 森林
  345,587 行 = gnumach 的 68.8%(实裁清单与逐条对拍 = 评审茗篇
  §十二);⑪ **原生 64 路尖刀**(全卷 = 评审茗篇 §十三:方向合理
  但不整体切,i686 在役;x86_64 三问——hurd-amd64 deb 存在性/
  64 内核自编可行性/nightly moonc 出 x86_64-gnu 件——三绿 + NIC
  判词 + 串口路通才谈毕业;MoonBit 行最轻(LP64 = 缺省形 +
  mimalloc 现货;`__GNU__` 四臂照旧),代价大头在用户态世界换血,
  被 Q1 门住;外网代理卡,勘证须 37 或能出的网)。**已立项
  (2026-12-05):「x86_64 尖刀」,章程 = 评审茗篇 §十三.7**
  (双轨政策 / S1-S3 里程碑与验收 / 毕业门含 NIC 判词 /
  红线两条 / 风险表)。
  ⑫ **一烧一印×闸门体系接入**(全卷 = `.mingspace/hurd_seal_gate_ming.md`;
  底本 = BG-GATE seal 体系转抄;动机 = 本役三大影子现场——三盘乱局靠 qcow2
  grep 考古、fsck 清掉未稳部署件、四裁决件无印无法自证):a) 编译门加 seal 旗
  +尺寸/新鲜度闸 b) 部署读回三证门(guest md5/strings 对印 + fsck 事件后复读)
  c) 起机后部署印对账(可选)d) throw 系按 seal 归档。**先接部署门再跑下一轮
  裁决局**(不产无印证据)。e) 资产分级 = seal+PROD.manifest,**不物理拆 .workspace**(评审 =
  seal_gate_ming §九:三副本位影子戏/引用网断链/役中重排三不)。
  ⑬ **mig→MoonBit 直出生成器**(FFI 面盘点的落地刀;设计勘定毕 =
  `hurd_ffi_inventory_ming` §九:大gen宪法五条逐条映射——词表即
  数据(零词表 grep 门)/封闭指令集(调用形·方向·类型类·发射臂)/
  gen 与 stubs 分离 + REGEN≡DISK/IR 持久契约 + mig_surface 异构
  oracle/一方言一文件 + 词表桌住 TOML(含 ABI 桌、端口类分派桌——
  mount/pfinet 撞号 37000 天然无害);前端 = 自解析 .defs → IR
  (G0-G2 不依赖 mig 编译器,用户侧 C shim 由生成器直出;M2 后换
  真 mig 存根 = 换方言零改机器的实弹检验);里程碑 G0 解析器
  (79 卡全过 + 计数 == oracle)→ G1 mach_port 卡(**guest 实证:
  静链进已验证 i686 hello 形,mach_port_allocate 返端口名 ≠ 0**)→
  G2 fsys 三卡 demux → G3 全量再生 + 漂移红门 + 接 M3 `settrans`
  探针)。
  ~~一键脚本串口模式~~(已完成:`HURD_CONSOLE=serial`,
  两岸首掷 PASS)。
  **MVP 修正路径五步与验收判词 = 评审茗篇 §十一.5**(M0 装配量测
  → M1 串口自动化 → M2 内核补丁 → M3 叶翻译器(MoonBit)→ M4
  清单驱动软区装配;M1 已由串口路达成大半)。

## 坑账 · 冻场内核栈取证面(rd112 验证轮 2026-12-11;全展开=.workspace/fengling_domain_manual.md rd112 块)

- **幻锚律**:役间环境锚(summary/ctx 所记绝对径)接手必先勘真值
  再依赖——前役 /root/kvm/stage 全岸落空(本机/A/61/B 四岸 find
  一轮=分钟级),冻结箱真身靠全盘四类靶 find 现形;路径记忆≠
  地面事实。
- **源树船运正形**:浅克仓 `git bundle --all` 缺对象(clone 即
  拒);正形=本地 autoreconf 生成 configure+tar 树运(4.5MB),
  对岸免 git 免 autotools。
- **瞬断机实验形**:KVM+2G guest=瞬断复位触发面(在册「瞬断无
  痕」指纹=journalctl -b -1 sshd 断连戛然而止);幸存形=TCG 单
  核+900s 窗+nohup 脱壳跑;盘面 /tmp 文件断电未刷盘不可作幸存
  预期(serial log 蒸发实录取证=瞬断旁证)。
- **qemu 6.2 HMP pmemsave 文件名须引号**(裸名被当表达式啃,
  「invalid char 't'」);冻场 VM 活着=dump 可对活体重发,零重靴。
- **内核栈走链 VA 全值律**:内核栈上存 VA 全值(8 字节原样)非
  VA−KERNBASE 的 PA 形——用户态滑移搜索形(rd111)错套内核=全
  零假读;objdump call 目标无 0x 前缀(正则须容裸 hex);判据
  函数或被内联(t/static inline)——判据集先 nm 对表再扫。
- **深帧鲜陈辨**:栈 grows down,低 PA=深帧;深于现停点的帧=陈
  迹(epoch 层积);鲜链读法=从 syscall 外沿沿调用图下行至最深
  连贯点;epoch 层积本身=行为史证据(重复过路指纹印栈)。

## 坑账 · 冻场结构直读与线程态取证面(rd113 2026-12-11;全展开=.workspace/fengling_domain_manual.md rd113 块)

- **锁结构直读律**:判锁楔最硬一招=锁结构 raw 直读,先于「找持锁
  者」——静态结构 nm 址−KERNBASE 即 PA,`struct lock` flags=u32(+8):
  read_count:16|want_upgrade:1|want_write:1|waiting:1|can_sleep:1|
  recursion:12;全零+can_sleep=锁自由铁证(rd113 实证:「持写者」
  楔死判词被锁旗全零直推翻——找谁持之前先验是否真有人持)。
- **容器基差一改全字段语义**:队列元素=链字段地址(links@0/
  thread_list@0x20/pset_threads@0x38 各司其职),基取错链=全字段
  混读(字符串/邻结构字节当字段值);δ 扫描打印多候选对拍+gdb 符号
  面 raw 读交叉验证(两边吻合才信 offset 考古)。
- **自由栈幻影律**:内核栈走链命中≠活线——freed 栈缓存旧帧,
  「七个停车点」可以是自由栈陈迹(rd113 实证:等待桶普查全系统仅
  6 排队者无一在读者栈区=读者栈全幻影);活线判定以等待桶普查+
  runq 为准,不走链命中所惑。
- **等待桶普查法**:全 1031 桶(wait_queue[],hash=~event%1031)走
  队=全系统睡者画像一张;守护线程睡己队(intr/io_done/net/reaper/
  swapin)=常态,非守护事件+异常旗组合(WAIT|SUSP|UNINT+sc>0)=线索
  正身。
- **TH_SUSP 舞步律**:bootstrap 起服=task_suspend(current_task())
  (bootstrap.c:822)+boot script task-resume 的舞步;挂起中睡者被
  唤醒=thread_wakeup_prim 清 TH_WAIT 留 TH_SUSP(UNINT 臂 setrun
  例外)=醒而不跑;sc>0 睡者=双重搁浅(等分配×等 resume),resume
  依赖指挥线=指挥线自己卡分配=全剧本淤死。
- **gdbserver 攻城锤**:冻场 VM=monitor `gdbserver tcp::N`+gdb 带
  符号 python 走结构树=零偏移猜测(ptype /o 取偏移+parse_and_eval
  容器换算);raw 偏移考古连撞四墙(wait_event 扫/栈基精确/栈基
  范围/pset 指针误读)后的正路——活冻场 VM 永远先开桩再考古。

- **重探针单飞律**:大文件读内存的探针(2GB dump 全读形)在低配机
  必须**单飞+限时+自灭**——双发驻留=2×2GB 挤兑小内存宿主 thrash
  楔死(init D 态/sshd 数据停/pong 分钟级,远程 pkill 也排 D 队够
  不着,只能硬重启);跨 ssh 长任务一律 nohup 落盘+产物轮询,禁长
  连挂等;重分析优先**拉料回岸本地跑**(rsync --inplace --append
  续传环),不在弱机上跑重型读。
- **pkill -f 自咬·ssh 远端变体**(2026-12-12 rd118 实录):远端复合命令
  行含模式串照样自咬——ssh exit 255=远端 bash 被自家 pkill 杀,链中副
  作用已发生部分不受控(VM 死了补丁没跑);括号技 `rd117-mo[n]` 正形=
  括号必须落在**模式字面自身**,护不住同命令行他处字面(t5 役28 条的
  远端扩面);标准动作=杀后台件 `pkill -f "keywor[d]"` 单笔成令,杀后
  先 `pgrep -c` 核副作用再走下一步。

## 坑账 · 图账判读面(graphled 2026-12-12;全展开=.workspace/fengling_domain_manual.md 图账役块)

- **指针图零拷贝律**:图账(tools/graphled/,判读面与 farm 跑制面平级)
  节点只带 home 指针+边+判读签名 tags,**定谳本体永远住手册/commit**——
  图是 ctx 索引行的结构化升级;抄内容进图=第二本手册=分叉腐化之源
  (四层写时定位律的图面引申)。
- **判读双面律**:judge(签名 tag 子集匹配)恒返双面——适用律+
  **死路勿重走**(证伪假设带 falsifier 役号);防复发只存适用面不存
  证伪面=半张图(六次 K 滑教训的图面解)。
- **状态律 check 把守**:open 假设须有 opens 边零 falsifies 边;
  falsified/superseded 须有 falsifies;verdict 须有 establishes;refined
  须有入向 refines;悬空边/重复 id=FAIL——账本与状态分叉在落图当拍
  暴露,不过夜。
- **词表=数据律**:vocab.toml 是唯一词汇源,加节点/边类型=加数据
  graph_gen.mbtx 零改;发射器唯一硬编码面=边发射指令键集
  (establishes/falsifies/opens/uses_tools/refines/applies_to/
  concerns/blocked_by)——键集之外一切名字全是数据。
- **REGEN≡账本 SKIP 语义**:热图 golden(bench/heatmap.txt)对拍;
  账本演进≠红=SKIP(数据面正常生长),役毕 update-bench 重冻结;
  渲染零时间戳=确定性前提。**字符数≠字节数**:中文 UTF-8 文件长度
  印=字符数,按字节 truncate=腰斩行(2026-12-12 自伤实录)。
- **役毕落图流程**:新役 `gen --campaign=rdNNN` 出骨架→役毕随 ctx
  落卷**同笔**补边;新定谳先入 nodes/verdicts.toml 注册
  (id+home+match_tags)再 establishes——图账不落=下轮判读盲区。

## 坑账 · rd120-121 锤场段(2026-12-12/13;全展开=.workspace/fengling_domain_manual.md §rd120/§rd121+纪律表 15-18)

- **IRQ 递达双层根因**:rd39 疤痕(注册被剔)之上第二层=device_intr_ack
  传 COPY_SEND 而 delivery_port right=RECEIVE→MACH_SEND_INVALID_RIGHT
  静默丢→遮蔽永锁;修=desctype 改 MAKE_SEND(register 同形已验)——
  ack 任一环断=线永久遮蔽=每命令 3s 超时(intr.c queue_intr 状态机)。
- **bufq MODULE 单刀**:bufq_alloc no strategy=bufq_disksort.o 未链接
  (MODULE 走 link_set_modules 零强符号);整库化会全扰动组件序——单刀
  解包显式进链接行=组件序零扰动。
- **ENXIO 双层**:外层=fsys_getpriv 口源(trivfs_S_fsys_getpriv 强返
  control);内层=/dev/rwd0d open errno78=RUMP_COMPONENT(SYSCALL) 缺席
  (link_set 9→11 条补 rumpvfs/rumpkern_syscalls.o)——**修后引导链
  贯通到 shell**(amd64 线 rd110 冻结以来首次)。
- **哑锚 RC=0 假成功/编译失败删产物/sysroot root 属主 ar 败**——
  三犯谱全文=手册纪律 15;**组成差家族第七例**(零强符号永不拉)=
  纪律 16;**两线混记**(i386 验收≠amd64 线)=纪律 17;**负结论过判**
  (零读数≠真阴性)=纪律 18。

## 坑账 · rd122 根治线段(2026-12-13;全展开=.workspace/fengling_domain_manual.md §rd122+纪律 19)

- **s_state 判读相反**:Hurd 缺 EXT2_VALID 位即强制 RO(hyper.c:154-163)
  vs e2fsprogs 对 0 判 clean 零写位——**e2fsck -fy 全绿不置位**;
  debugfs set_super_value 静默不落(哑锚 bin 工具变体);正刀=python
  直写 superblock+0x438 u16+读回验。dirty boot 一次=挂载快照归 0,
  之后干净关机也不写回(死循环,host 置位破一次)。
- **干净关机自持环**:reboot-hurd→startup 四通知→libdiskfs dosync
  写回 VALID 位→qemu -no-reboot 退;**自持环 CONFIRMED**(第二走位=1
  保住)——杀前 sync 律=纪律 19;kill -9 破环需 e2fsck 重置。
- **runsystem dangling symlink**=`#` shell 直出真因(launch_something
  三连试 startup.c:1372;alternatives 未配)——ln -s runsystem.hurd
  修复,login 横幅候 boot 验证;**console-run EACCES=boot 时序良性印**
  (活面 echo >/dev/console RC=0 实证,term active 接管);
  **proc priority no access=上游良性**(task.c:1168 max_priority 墙,
  记录不修)。

## 坑账 · rd123-124 多用户交付段(2026-12-13;全展开=手册 §rd123/§rd124)

- **serial log 法器**:qemu `-chardev socket,...,logfile=<log> -serial
  chardev:ser0`=交互+全印落盘双全——判据印 grep 直取(裸 telnet 形
  印序不可回看的根治)。
- **`#` 分支判据**:L359 `Starting runsystem` 印=try0 命中(runsystem.
  hurd 在跑);`runsystem: N: /usr/libexec/rc: not found`=multi-user
  分支缺件回落 singleuser——两种 `#` 语义差=离多用户差两件 vs 差整链。
- **debugfs 命令级差异**:write 正常落盘,`set_super_value` 静默 no-op
  (1.46.5)——同一工具命令级验,不能以一命令验全工具。
- **交叉编 _GNU_SOURCE 一雷双咬**:program_invocation_name+strerror_r
  GNU 签名——hurd 源单件手编旗谱=`-D_GNU_SOURCE -I<sysroot 头径组>
  -I<源子包> -static`。
- **多用户交付链终形**:runsystem.hurd→rc(→/etc/hurd/rc symlink)→
  runttys(交叉编,依赖=libshouldbeinlibc+libutil 最轻 daemon)→
  /etc/ttys→getty→`login>`——**横幅交付态达成**(rd124);认证链
  活体验收=Invalid password 拒绝路径真走;inittab getty 行=死配置
  (runsystem.hurd 替代 sysvinit,runttys 按 ttys 拉起)。

## 坑账 · rd125 fsck 补件+认证登录段(2026-12-13;全展开=手册 §rd125)

- **debian-ports 架构件径**:hurd-amd64 deb 住 pool-hurd-amd64/ 特有
  布局,权威径=Packages.gz(binary-hurd-amd64) 的 Filename 字段;
  root 属主缓存目录下载走 /tmp 转径不代改权限。
- **补件反紧链效应**:fsck.ext2 缺=警告继续;在+设备链断=fatal 回落
  ——**补件前勘失败语义谱**;容错正道=fstab fs_passno 0。
- **fsck 设备链断点(挂账 rd126)**:storeio→@/dev/disk→/dev/rumpdisk
  翻译器 died;直 typed store 被 settrans busy+RO 双拦;根疑=device
  master 口传链。
- **置位后盘写=位面嫌疑人**:debugfs 抹位论立破实录(rd125 首挂归罪
  16 会话,rd125c 无 debugfs 仍 dirty 破论)——位面谜真身=读者侧
  偏移/语义差(rd126 候);无实证不立论。
- **认证正向活体终验(rd125d)**:login root→Password→bash root shell
  →df 7.0G/21%→id uid=0——多用户认证登录全链闭环;root 密码重置
  +tester 建=debugfs 三件套 dump→edit→rm→write 全 readback 验。

## 坑账 · rd126 双深水面段(2026-12-13;全展开=手册 §rd126+纪律 20)

- **位面标准刀判词**:clean 态只认**停机 e2fsck -fy 全量会话**(双例
  复现);python 2 字节 s_state 置位=不可靠刀弃用(位字节=1 坐实仍判
  dirty——e2fsck 重写整个 sb vs 补丁只动 2 字节的差,读者侧精确字段
  深挖面)。
- **fsck 设备链定性**:死点=@/dev/disk 文件节点链(rumpdisk passive
  翻译器第二实例撞全局态=died);**绕开形=storeio 直 typed store
  临时节点(open 成功实证)**;挂载中盘并发读挂死(rumpdisk 第二实例
  面)——fstab pass0=运维正道,链修候拍。
- **grep -c 零计数=exit 1**:后台探针判读正形(失败态≠探针病)。

## 坑账 · rd127 fsck 链根治段(2026-12-13;全展开=手册 §rd127)

- **settrans 替换写 ERANGE**:-g/-p 对既有 passive 记录替换都 ERANGE,
  新建节点 passive-only 写活(touch+settrans -p 两步)——绕行正道=
  新节点(/dev/wd0s1r);替换路径=ext2fs set_trans 深挖挂账。
- **「挂死」判词审计**:fsck 五 Pass 全程跑通勘误 rd126 静默挂死判
  ——静默 150s=Pass 1 扫 7G 慢+管道 head 不回串口;**判挂死前先勘
  扫描时长与回显路径**(纪律 18 家族);源码面佐证=bd 复用+rdlock
  无锁死候选。
- **fsck 根治终态**:挂载态五 Pass 实证(root 盘恒挂=挂载态即唯一
  态);运维链=e2fsck 刀+reboot-hurd 环+pass0+wd0s1r 节点四件套。

## 坑账 · rd130 ERANGE 根因定谳段(2026-12-13;全展开=手册 §rd130)

- **ERANGE 根因行级钉死**:ext2fs/xattr.c:383 xattr_entry_replace 的
  `new_size - old_size > rest - 4`——size_t 无符号下溢(新记录比旧
  短时负差变巨值恒真)→**缩短 translator 记录替换必 ERANGE**(Hurd
  ext2 passive 记录=gnu.translator xattr,settrans 替换路径过此函数)。
- **受控三连实证**(/tmp/xt1):新建 RC=0→加长替换 RC=0→缩短替换
  ERANGE 必现——与 /dev/wd0s1 案(44B→34B)完全吻合。
- **定性**:上游条件触发型真 bug;日常面无碍(新建/加长/新节点全通);
  修形候选一行(new_size>old_size 前置)**挂账不部署**——勘定≠修形,
  根因方向定谳即收。

## 坑账 · rd128 日常面段(2026-12-13;全展开=手册 §rd128)

- **procfs「已在」勘定法**:settrans busy+ls 出 PID 目录=active 已挂
  正形——补缺前先勘「是否已在」;pass0 拆致命会连带放行下游挂载步
  (纪律 20 涟漪面)。
- **mtab=procfs 下游**:symlink /etc/mtab→/proc/mounts,procfs 活则
  自动复通——非独立补件面。
- **deb alternatives 形先勘**:ps.procps 本名+ps symlink;镜像原有
  ps-hurd 并存不冲突。
- **ps ax=架构判词活体复证器**:进程谱直读 bootstrap 链全参
  (pci-arbiter 端口参/ext2fs -w/term active/pflocal)——判词勘证
  优先 ps 而非考古(勘证工具升级)。

## 坑账 · rd129 rd117-②③ 收口段(2026-12-13;全展开=手册 §rd129)

- **死亡条件消解=取证任务消解**:连坐死条件(#GP)不在现役链,ps 活体
  即收口——不追已消失条件的取证。
- **修形最小影响面选型**:pset-empty 挂只免 kernel_task 直生
  (parent_task != kernel_task 条件化),他 task 语义原样——真 bug
  修形的兜底原则。
- **mach_print 局部 extern 形**:include syscall_subr.h 拖
  mach_msg_timeout_t 依赖链——印面用局部 extern 声明绕 include
  图谱。
- **debugfs 无 cp 命令**:备份先勘命令存在性;回滚源定谳前 gzip -t
  验形。

## 坑账 · rd131 三跑定稳段(2026-12-13;全展开=手册 §rd131)

- **fsck 链语义升级谱**:pass0 容错刀(纪律 20)→设备链根治(rd127)
  →**pass1+活链节点**(fstab 设备字段指 wd0s1r)——容错与根治是
  两个阶段面,根治后容错应升级为真跑。
- **N 跑定稳的 boot 链应用**:单 boot 不作数,三跑逐字节同谱
  (dirty 0/修形印/fsck 活链/login>)才判稳。
- **固化评审边界条款**:QEMU piixide/IDE 面读数固化=限此面;换面
  (virtio/SCSI/真机)需重新勘定——固化判词必须带面别限定。

- **rd133 四条坑谱**(2026-12-13;全展开=手册 §rd133 回灌段):①源缺
  vs build 配置缺区分律(符号缺→先 find 源树(head 截断会漏)→再 nm
  扫库——补链量级「船源」vs「改配置」定谳前置)②软链写穿雷(ln -sf
  后 printf > 写目标本体——先 rm 软链再写真文件)③同名符号重复预扫
  (补链前 nm 扫 multiple definition——链接时才发现=晚)④安全部署
  双在律(备份群+回滚源验形双在才动 rm)。

- **印面漏点审计律(纪律 24,插桩纪律)**(2026-12-13 rd136 实证)——
  插桩后先枚举函数全部返点并验证每点有印再跑实验下判词;静默返点
  藏真断点把勘向引假方向一轮(pci_mapreg_map 5 返点双印只盖 2,
  EA 面静默 return 1 带偏一轮)——与软断点不作数/正形读法并列
  插桩纪律三件。

- **rd134-137 AHCI 深水段**(2026-12-13;全展开=手册 §rd134-§rd137):
  BAR5 深水定性→配置读机制勘正(非 gnumach mechanism——hurd_pci.c.o
  后端→arbiter RPC)→EA 面静默败定谳(pci_ea_find 败静默 return 1,
  印面漏点带偏一轮→纪律 24 落册)→修形 c(match 级 mini-map 绕
  pci_mapreg_map)落地,EA 断点解除。

- **rd138-141 AHCI 链收官段**(2026-12-13;全展开=手册 §rd138-§rd141):
  rd138 region 搜索面定谳(pciaccess regions[] 全空=pci_device_probe
  从未被调——枚举面活 probe 面死);rd139 六刀六跑(probe 刀→修形 e
  return ret(map_range 不回填 regions[].memory)→rump bus_space_unmap
  panic 三处去除→g5 静态交接(match handle 存文件级静态 attach 复用,
  **单控制器面别边界**)→h1 pmax 刀(vm_allocate_contiguous pmax=0=
  上限 0 非「无上限」,DMA32 上限 0xffffffff)→控制器认领+attach 首达
  +AHCI CAP 真值 0xc0141f05+**irq handler [11] PCI INTx 走
  device_intr_register 通用路径**(与 legacy IRQ14/15 同构));
  rd140 亲缘刀(ATA.ioconf `atabus* at ahcisata_pci?`——ioconf 亲缘名
  错配=盘认领卡点=**T60 社区案「认领了控制器但不探盘」根因候选**;
  cfdata 按父 cfdriver 名匹配,驱动改名不查亲缘表即同坑)→atabus2-7
  全认领→wd0 <QEMU HARDDISK> 认领→Ultra-DMA+NCQ→ext2fs 挂载→
  fsck clean→login> 多用户;rd141 交付态收官(写→sync→干净关机→
  重启→**跨重启逐字读回**+df 块对账;**中断投递直接实证**=印落
  device_intr_register handler 被调点,fired 印×28506/boot2 4735
  次含电平重断言——计数=handler 调用次数非用户态 I/O 次数;
  login> 面正形=`login USER` 两段式)。

- **rd138-141 工具链坑账**(2026-12-13):①gcc15 对 sysroot 内 -I
  路径静默丢弃(-v 搜索列表实证)——glibc 树用 -isystem,rump 头做
  sysroot 外符号链接森林;②gcc15 C23 默认下隐式声明升错误——补
  -std=gnu11 -Wno-implicit-function-declaration;③debugfs 落盘须
  -w 旗(裸 -R 只读开,write 静默拒);④Mach 0x40000016=
  KERN_INVALID_VALUE=同物理区间二次 map 拒(「无效值」非「权限拒」,
  见码直指 double map);⑤destdir 影子库(-l:libX.a 按 -L 序解析,
  destdir 旧件排前=修形件从未进二进制——cp 覆盖 destdir 副本+
  chmod u+w,验印=二进制串数差);⑥nbmake 产物 obj/ 分居(组件库有
  obj/ 子目录则产物落 obj/;「is up to date」而源目录无件=分居
  指纹);⑦; 链未刹的陈货假绿(编译红后链续走,旧 .o 全流程假绿
  ——&& 全链刹车+strings 验新印后才部署);⑧串印查 strings 非 nm
  (串常量非符号);⑨boot 判词读毕立即收 qemu(4321 占口复现雷)。

- **rd149-152 USB booter 制盘坑账**(2026-12-13;全展开=手册 §rd149-§rd151+ctx rd152):
  ①**wipefs 前置律**(旧 iso9660 hybrid 残签坏 grub-install 嵌入——"多个分区标签"
  警告+"无法嵌入/块列表不可靠"红;制可引导 USB 先 wipefs -a 清签再分区);
  ②**partprobe 补刀前置**(parted 后内核分区重扫不保证,设备节点缺席即 mkfs 红
  ——wipefs/partprobe/身份三验=制盘三件套);③**守门串对齐律**(归一化形与比较
  串必须同形:tr -d 空格归一 CruzerFit vs 比较串写 Cruzer_Fit 下划线=守门误伤);
  ④**prefix 错位律**(grub-install 嵌入前缀按装机时盘序,真机 BIOS 盘序不同即落
  rescue 提示符——根治=grub-mkimage -p 硬编码 (hd0,msdos1)/boot/grub+dd 回
  gap,USB 引导永远 hd0);⑤**GRUB console 输入损伤形**(全角字符/键映射=nsdosl
  形咬字,rescue 手救四行链不可靠——免打字绕形=硬编码 core+脚本化,一切依赖
  终端打字的路都当不可靠设计);⑥**/tmp 不持久**(暂存件重启即失——先救后格
  要落持久位或从 stick 自取);⑦**笔记本 BIOS USB boot 兼容性挂账**(两机两版
  grub 同症状=共因在 stick/BIOS USB 读形;menu 未现形真因未定谳——syslinux
  路/异盘重测为重启条件)。

- **rd153 系网络面交付段**(2026-12-13;全展开=手册 §rd153+纪律 25+ctx
  rd153 系+茗篇 hurd_net_delivery_ming.md):①**缺件正主律**——官方
  正形五件套(rumpnet 挂 /dev/rumpnet→devnode 桥 `-M /dev/rumpnet
  wm0`→pfinet 挂 /servers/socket/2 `-i /dev/wm0`→配置面→真包验证),
  devnode 桥=官方三连的中间一刀(漏桥=pfinet/lwip 都没有接口访问路径);
  自造链两代判死(boot 链 ${} 插形 4G 验尸:rumpdisk/rumpnet 双分
  device-master-port=1+next-task=2,task loaded 行可直读出;lwip
  EHOSTUNREACH 改判「lwip 特有」非 post-boot 无解)。②**passive
  两面律**——settrans -fg 只记被动记录,fsysopts 首触才起转;全链
  passive 化=boot 自举(rc2 dropbear 一触级联拉响整栈:socket→pfinet
  →devnode→rumpnet→wm0 认领+IRQ11,零手工排程;二度冷 boot 复现)。
  ③**判词改形律**(纪律 25)——判词随证据修正,改判三件齐落(旧判词
  承接注/新判词正卷/受影响挂账换 owner)。④**网络安装 ssh 交付**:
  apt 全绿(InRelease 验签+Packages 14.8MB@1179kB/s;keyring 档案池
  正源=池中 keyring 包解 .asc,串口 echo 直推 trusted.gpg.d;trusted
  窄窗关窗走整行重写)/dpkg 簿手术(14 重复实例 awk -v RS= 段式去重
  +login/passwd 幻影 pam 依赖段落域删,bak 托底)/openssh-server sid
  装不了(硬 Depend libpam0g 不在 port+systemd 簇)→**dropbear 等值
  替换**(libc6+zlib1g 即活)/拒因谱三连(authorized_keys 严 perms
  700/600+/etc/shells 缺档=invalid shell rejected+login> 预认证
  执行面吃命令=读通写拒「命令面能执行≠已认证」)/qemu hostfwd 重启
  →**ssh 终验 GNU 0.9 x86_64/SSH-DELIVERY-OK**(rd150 三问全落地)。
  ⑤**工具化**:.workspace/hurd_ssh_setup(hurd_ssh_setup.mbtx,六
  stage,HURD-PROVISION 判词,异机双隧道礼服跑 PASS;幂等复跑零返工)
  +茗篇七律三读法。
- **rd153 系工具链坑账**:①python str+encode 双反斜杠把 \n 变字面=
  命令无终结符挂续行(shell 静默等待——补发换行引爆;**bytes 字面量
  直发为正形**);②sed 含 `[` 的正则经多层转易变字面字符类首符静默
  失配(trusted=yes 关窗失手——含括号改写走整行重写);③dropbear
  2026.95 废 -v 旗(-E stderr 仍活,invalid shell 一行直指 /etc/shells
  缺档);④**发行版内嵌 async 面 ≠ registry @0.22.4 面**(peek 门/
  read_until 收 String marker/write 收 io.Data/split 返 Iter/
  trim→to_owned;勘 API 必对 registry 版 mbti,别读 ~/.moon/lib 内
  嵌件);⑤MoonBit mbtx 编译坑:sync fn 调 async 色 [4149] 全链染
  async/self 缺注 [4074]/Bool 无 .not() 方法(!(…)) /main 返注
  E3003(async fn main{})/String 无 to_int(手写折叠)/「发行版内嵌
  async 面≠registry@0.22.4 面」勘 API 必对 registry 版 mbti(勿读
  ~/.moon/lib 内嵌件)。

## 坑账 · moon.work workspace 形首役(2026-12-15;mbt-poweroff 孵化毕业;
## 全实录 = ctx rd163 尾+茗篇 mbt_hurd_governance_ming §五)

1. **moon.work 挤根模块**——workspace 立起后,同目录根 moon.mod
   **不列 members = 静默出列**(check "ran 1 task" 空转假绿,根仓
   包全部脱离构建计划,无报错);修 = members 必含 `"."`(根自指)
   :`members = [".", "./mbt-poweroff"]` 形。判据:workspace 后
   首轮 check 的任务数与根仓包面核数(任务数骤减 = 根被挤出)。
2. **workspace 池化 `_build` 在仓根**——成员目录里跑 workspace
   build,产物/artifact 路径全落 `<仓根>/_build/llvm/…/build/
   <module>/<pkg>/`,成员相对 `./_build` 全落空(moonc_link_i686.sh
   以成员目录为 PROJ 时,dry-run link-core 行的相对 src.core 路径
   解析失败,假象=moonc 只吐 version 行);修 = **重放形
   PROJ=workspace 根**(cd 仓根跑 clean/build/dry-run/重放)。
3. **llvm 是 moon.pkg targets 门合法键**——`targets: {"main.mbt":
   ["native","llvm"]}` 实测收(nightly llvm 靶出 Hurd 件的门位);
   FFI 包全后端 check 保活的正形 = 真身件门 [native,llvm] + wasm
   族诚实桩件门 [wasm,wasm-gc](不钉 supported_targets,既有条
   moonrdb/vector 先例的 llvm 扩面)。
4. **marker 毕业族宽容形**(仪器面)——工具孵化改输出 marker 时,
   判读驱动 marker 匹配改**家族任中形**(`MOONBIT-MVP*`∪
   `MBT-POWEROFF` ∋ "-START"),否则改 marker=假 TIMEOUT(判据
   对产物版本耦合,ctx rd163 两笔同根条的正形落地)。

## 坑账 · miggen 役(server 侧四切+布局引擎相1/相2;2026-12-15;
## 全实录=ctx rd164-166+茗篇 ming_hurd §四(n)(o))

1. **server 侧空行簿记三律**——出参 desc 组后随空行(末组此行兼 #if
   前)/装填 desc 赋值间空行(末组无)/无出参段整体缺席(单空行形);
   重写发射器丢失组间空行=旧罐回归(first_diff 1673/2034 实录),
   **组自携空行正形**四罐同绿。
2. **过滤后 sep 律**——过滤参后逗号位必错(尾逗号/断 sep),正形=
   **先滤后算**:可见参清单先行(滤完再迭代),sep 对滤后长度算;
   过滤循环四处统一此形实录。
3. **限定符语义两脸**——waittime(user 签名+mach_msg 选项
   `|MACH_RCV_TIMEOUT`+等待参替换 MACH_MSG_TIMEOUT_NONE;server 全弃)/
   msgseqno(server call `Head.msgh_seqno`;user 全弃)——user/server
   两侧镜像不对称常态,判序零两张新 kind 数据化。
4. **POLYMORPHIC 脸**——send 族限定出参=desc 名 POLYMORPHIC+服务器
   签名尾追加 `mach_msg_type_name_t *{name}Poly`(_S.h/前向/weak/call
   四面同追)+PORT_ANY 运行时回填条件置 Complex;裸型/copy_send 出参
   =COPY_SEND 简装填。desc 名=**限定符敏感**非全族一律。
5. **解析器 ident 链捕获**——双 ident 限定符形(`waittime timeout:
   natural_t`)白名单(in/out/inout)不收=幻影参(裸名空型三连实录);
   正形=ident 链收集到冒号,链首=qualifier,链末=名;裸宏占位(无
   冒号)原形保留。
6. **数据行化等价证明法**——硬表直译为家族数据行+全罐回归绿=
   「数据驱动≡硬表」byte-level 证明;新类型家族=加数据行,发射器
   零代码改(Generator evolvability 合规形)。
7. **CORPUS-RUN=解析器改动回归门**——禁倒序律的执行形:解析器 edit
   后 119 件语料重跑 PASS 才收(ident 链扩后 119/119 复跑在案);
   只跑罐不跑语料=半门。

## 坑账 · 接管役(miggen 自家桩接 mbt-reboot;出向出口+归档手术;
2026-12-15;判据=QEMU REBOOT: PASS 78e0db31+f197b47)

1. **真库桩反勘法(MIG_BAD_ID -304 教形)**——wire 对真基的基=
   **真库编译面**非源树 .defs(版次差一位 skip:2636 发即拒;真
   libmachuser 桩 `movabs $0xa4b`=2635 铁证)——消息号勘定以真库
   桩反汇编常量为真源,白盒数 defs skip 仅作候选;proc 面 24004
   运行时证同律。
2. **归档手术在部署面**——gen 桩(每 RPC 一 .o,精颗粒)与
   libhurduser/libmachuser 同名强符号必撞(weak alias 桩形:
   `__name` 真体+`name` weak);手术=ar d 摘消费面 RPC 成员
   (proc 两件+mach 一件);**getproc=libhurd helper 非 RPC**
   (不在任何 .defs,`_hurd_ports` 初始端口面)零冲突;手术前
   备份(`.pre-miggen`)+nm 摘净验两钉。
3. **map 铁证律**——「桩被解析采用」判据=`-Wl,-M` 重链看 map:
   符号地址段=链序对象名(procwireUser.o@0x403a20 直证);nm final
   只见符号值不见归属,强引用被 weak 定义满足时(整 .o 拉取)更易
   误判——归属勘定必走 map。
4. **moon run 进程 cwd=包目录**——相对径参数从**包目录**起算非
   shell cwd(`../tools/...` 即咬 READ-FAIL);出向工具收绝对径
   正形(或 usage 印 cwd 教形)。
5. **pkill 断 ssh && 链**——ssh 远端 `pkill && ...` 链:pkill
   无匹配非零退=链断(exit 255)+后续全空;判读分两笔(pkill 单笔
   +主令单笔),家法「单笔成令」的 ssh 面扩条。
6. **ar d 需属主**——sysroot 库件 root 属:ar d 直跑 Permission
   denied;sudo -n 形+备份先拷后 chown(免密 sudo 在册机器)。
7. **jars 重指语义**——defs 改后 CORPUS 样本段撤重加(sample_fn
   直转),**罐块不重加**(罐重指 sample fn 自动跟)——双份罐=
   同窗二次 append 坑的家法防:改件面只动 CORPUS 不动 WBTEST。
8. **出向链自证**——emit_run 产物 md5 对拍 b 机参照片(分件
   for 循环,禁 `cat 四件|md5sum` 拼接对拍)——出向出口与入向罐
   对偶:入向罐=golden 对拍发射器,出向链=发射产物对拍参照片,
   两向同源即三方闭环成立。

## 坑账 · 臂C 车验段(miggen machprobe 桩真机 PASS+勘定;
2026-12-15;判据=PROBER: PASS 双轮 f1ff8065;全实录=
.workspace/prober/README)

1. **盘面勘验件 sudo 形+fallback 词两义分账**(NO-PROBER 假读数
   案)——qemu-nbd 挂盘后 /dev/nbd0p1=root 属主,thy 的 debugfs
   直跑 Permission denied **空输出**;`debugfs|grep X || echo
   NO-X` 把「工具没跑成」与「证据不在」合并同词=假读数(注盘
   丢失疑云一轮实案,真况=文件在盘、md5 三闸闭环)。正形=盘面
   勘验件(debugfs/盘面 md5sum)一律 sudo 形;fallback 判据词
   必须两义分账(工具没跑成≠不在)。
2. **盘锁 && 链断连坐形**——挂盘链 `mount && cp && md5 && umount
   && nbd -d`:中段权限咬(盘面 root home 0700,thy 读不了)断链
   → umount/-d 不跑 → 下轮 qemu-nbd 写锁拒。判形=盘锁报错先勘
   上轮残留挂载(`mount|grep nbd`+补 umount/-d);清场步骤独立
   成笔,或验闸步骤全 sudo 形免断。
3. **gnumach flavor 谱≠Darwin 谱**——mach flavor 常量跨内核
   谱分叉:THREAD_BASIC_INFO gnumach=1(sysroot mach/thread_info.h
   实证;Darwin=3),凭记忆写 flavor 即错——写前 grep sysroot
   头家法再证;COUNT=sizeof 宏算形(thread_basic_info_data_t/
   sizeof(natural_t))直用无虞。
4. **get_state err=4 双探勘定形**——get_state 拒(KERN_INVALID_
   ARGUMENT)时补发 thread_info(THREAD_BASIC_INFO):收+run_state
   印 = 线程活,拒在内核状态导出面(gnumach x86_64 语义;车验
   实录 THREAD 0 run=1 活线程同 flavor 被拒);也拒 = 线程/port
   面真拒。附活证:主线程勘自己时 run=3(TH_UNINT)= 普查仪
   自观测「等待者」实态——仪器自洽的活标本(run_state 值表
   1=running 2=waiting 3=uninterruptible 4=halted 5=stopped)。

## 坑账 · 真机四轮+rd170 链考古段(2026-12-15;判据=61 真机三轮死点定谳
+A 机两轮+rd170 链零 undefined;全实录=茗篇 §四 48 条七钉)

1. **真机死点账(61=A 两谱)**:61 AMD FCH(AHCI)三轮=IDENTIFY
   failed→几何零→root 挂不上;61 IDE 轮=盘不可见(piixide 对 FCH
   IDE class 未认领,非驱动缺席——翻案:librumpdev_piixide.a 在
   构形);A Intel 6 系 IDE 轮=piixide 认领+wd 活+**读 I/O lost
   interrupt 死循环**;A AHCI 轮=IDENTIFY 半败(half valid BIOS
   geometry+几何零)+第二口全败——三谱同咬 ATA 完成中断/IDENTIFY
   数据面,硬件绕行死,内核面修=唯一主案。
2. **DIOCG fail 行二义判**(真机 boot 判读):`DIOCGSECTORSIZE ioctl
   fails`+`ext2fs part:N:device:wd0: No such device` 两行连出——
   **基线活体不打这两行**(基线:wd0 认领→ext2fs 挂成→login,无
   此二行);真机/rd170 件打=**真死点行**(非过路行)——单行判
   前先跑基线对照定二义。
3. **硬件老毛病机=车验噪声源**——b 机硬件随机重启(19:05 实录,
   uptime 直证):重启后车验窗死形漂(基线四连死,死位 rd138 init
   后静默)——**死窗死位漂移=非确定实锤,单发死形不作判读料**;
   N 跑定稳先判「场噪声 vs 件面」(同 md5 产物死形恒=产物面),
   异场对照刀(车场迁移健康机)=死因归属终判。
4. **rd170 重链十一发收敛账**(全录茗篇 48 条七钉):undefined
   832→475→40→31→4→0;交集法改名管道(U∩库集 3782 集)/纯
   destdir 头树单编正形/ar 三雷(basename/索引过期/同名撞)/
   MIG -x c+objcopy 用户侧改名/multi_stream stub 四件/libmachuser
   回植(接管役摘净守卫幂等自洽);链红先看 multiple definition
   再看 undefined(直对象与装配库同名件双定义=直引+手术摘净二选)。
5. **报停存档**:rd170 件 boot 死(五刀二分+符号 diff 全排件面,
   死形三变)——死因层=二分覆盖外;候选假说 H1(直写印=风暴节流
   器)已破(刀 J 直写恢复仍死);段手术形=接刀候选(基线活体恢复
   后);rd170 件面(b33e0189/455c224b/30288f45 三世代 .static)存
   b 机 stage 备勘。

## 坑账 · rd171 段手术役(2026-12-16;判据=P 刀序列活/死翻转五刀闭环
+P3c 系死恒 N=5;链行考古=基线行在册(rd139_link.sh)与 rd170 自建行两谱系)

1. **链行存档漏件雷**:rd139_link.sh 是精简存档版——重放咬
   `__proc_getprivports` 一发(刀 M 注释自证当年真行带 procUser.o);
   手工步骤(摘 scspi cd.o/atapi_base.o)不入脚本=存档即失真——
   **链接行档案必须含全部手工前后件清单**,重放≠存档文本直跑。
2. **destdir(D 面)库污染**:rd170 手术版 ata 库(nm rd170 计 2)
   铺到了 destdir,-L$D 在前必被静默拉入(rumpns_rd170_dump×2 咬)——
   **手术库写多面时先勘全 -L 序面**,F 面清了 D 面没清=假复原。
3. **P 刀序列判据树**(基线行骨架单变量增量,serial 落世代档纪律):
   P1(基线行+procUser)=活(procUser 无罪,刀 M 欠账补);P2(+RDI
   pci_user,ahci=装配库)=活(put+ring 全量入产物无害);P3(+RDI
   版 core 直对象化)=死(vm_object_pages 后静默);P3b(直对象化+
   装配库版 core)=活;P3c(core_ref+put 体首 RET patch,rd118 家法)
   =死恒 N=3;P3e1(core_ref 批A call NOP)=死恒——**五刀闭环唯一
   自洽解:咬面=core_ref.o 编译重排静态面**(call 执行/实现体/符号
   入产物三面全排除);死位=mach_vm_object_pages 后静默(N=5 同形),
   与 rd170 死件死位(DIOCG)跨构成漂=48f 全景补全。
4. **rd170「全排件面」判词翻案**:二分粒度停在「装配库 vs 直对象
   谱系」没进「同函数重排版」粒度——插桩扰动(48a)的第三层=
   **编译重排**(桩调用点→代码生成整体重排:寄存器分配/指令调度/
   布局漂 56B),桩代码零执行(NOP 化)仍死。
5. **硬地址刀 patch 对象文件正形**:符号 .text 内偏移+section 文件
   偏移(0x40)定位,锚 assert 后 1 字节 patch(rd170_put@0x2A0 写
   C3;call NOP=E8 位 5×90,NOP 尺寸同布局不变=「执行效应」隔离刀)。
6. **单编环境混杂雷**:48c 参数集重建≠当年 buildrump 构建环境
   (bus_dmamap_* 宏面走岔,370→157 undefined 显形)——单编重编版
   与装配库成员差=RDI 桩+**编译环境差**双混杂,判读不可归因——
   重编对照刀先验宏面齐再判桩。
7. **车验取证纪律升级**(rd171 起):serial 落世代档(rd171_serial_
   TAG.log,防单档覆盖毁旧判);拍屏判死形(monitor unix sock+
   screendump;console=com0 下 VGA 非判读面,块图盲区实锤);
   pkill 发车分笔(pkill 命令行含 drive 路径字样=自咬 255 家法再证)。
8. **修形方向**(候拍):rd170_put 挂点移出 ahcisata_core(RDI 印
   层移:is/ack/完成三点改挂 pci_user 层钩)=基线活体+RDI 数据面
   两全形;gdb 活体勘死点(vm_object_pages 后 PC 打转位)候二刀。
9. **修形刀 R2 两全定谳**(活 N=2:login+wd0=9+ext2fs=3+DIOCG=0
   同形):R2 件(df2d3951)=P2 构成+wd/wdc dump 挂点(ata 手术)
   +stub——**wd/wdc 面重排不咬**(取证面比预期宽);RDI3-7(core
   内部)退役重排死牢,取证面收敛=RDI1(fire)/RDI2a(ack)/wd
   dump(完成/超时)三点(对照表 §三判读矩阵覆盖);双定义新雷
   (stub 的 __proc_getprivports 钩子×procUser 正主=改名死名拆,
   P4 备而未跑故首踩);-l: 不吃绝对径雷(R2 再踩,位置文件形修)。
10. **注盘前自动门三件**(用户拍纪律 2026-12-16;rd171_gate.sh v2
   +rd139_link.sh 清单块+boot 前置集成,三面自验过):**判据分层**
   ——拒收面=ahci 符号【名+size】对(编译重排指纹:P3c 死件 43
   内部符号新现);**地址漂=链接位差(R2 活件实证无害)降报告面**
   (v1 教训:地址判据误拒活件);ata/wdc 漂=报告面(R2 活证手术
   面安全);基线快照一次冻结(f51732b5 的 7 ahci 符号;基线符号
   rumpns_ahci_ 化,grep 无前导空格)。执行环境=b 机 bash(nm/
   readelf/diff 原生;mbtx 不行——b 机无 moon 工具链,装链不值,
   ssh 编排层零增益)。
11. **R4 补刀+A 谱死因定谳**(2026-12-16;印刀四连收官):IDENTIFY
   =CMD_ERR(ret=1)+错误寄存器 0x01 锁存(P4 TFD=0150)+COMRESET
   不愈+params 全零——设备侧数据相错误(非 DMA 假完成非超时);
   HBA 全绿(CI=0/SERR=0/IS=22 PIO Setup FIS 已收)。**stash+尾印
   形**:早期探测印必滚出 VGA 终屏——值 stash 静态槽(wd 层
   rd171_idq[4][9],槽=调用次重试覆写=终拍),由最后落印调用者
   (abarsnap 尾)回印 IDQ0/IDQ1(终屏第 5-6 行,一次引导收双拍)。
   **观测窗先行律**:爆发窗 3 秒 vs 抽帧 1.4s/帧——窗先行(180 帧
   4 分钟)再发重启令,窗 4 次序颠倒=零捕获实录。**debugfs 注盘
   五步**:dump 旧件 md5→scar 存档→rm→write→sif 0755,md5 回读
   对拍放行 SYNCED(GRUB 模块径=/hurd/rumpdisk.static 非 /home
   面,sda2 inode 131121);跨机旗重建以符号面对拍旧对象验收
   (茗篇 §51)。
12. **R5 GP 刀+QEMU 车验攒轮**(2026-12-16;用户拍 QEMU 先行):ata.c
   三分支 GP 旗印(err-timeout/nodata/nodisk)+rd171_gf[4][2]
   stash+abarsnap GF 尾印;QEMU 两轮全绿定稳(ret=0/零 GP/rd141
   火)后上 A——**五试同指纹 fl=0169=TIMEOU+XFDONE 并置**:PRDBC
   512 计数在、缓冲全零、完成中断 3s 恒不来(3.00 整双证)。
   **真机双缺陷**:①中断面死(pci_intr_alloc=MSIX→MSI→INTx 序,
   MSI/IOAPIC 交付链候选;QEMU id=11=INTx 径活对照)②DMA 错址
   (dmamem_alloc 面对——命令 FIS 连贯;dmamap_load 面嫌——
   mach_vm_object_pages 一族)。R4「设备侧数据相错误」翻案
   (ret=1=超时分支;TFD 残渣=attach 探针所留误归因)。新雷:
   rumpuser_* 不可 rumpns 化(U 管加 rump 排除);ata.c 编需
   dev/ata+rump/include+opt 三径;串口车验发车与捕获必须
   原子背靠背(server 无缓存字节全丢实录)。茗篇 §52。
13. **R6-R8 仪器化三轮+V2MD 刀**(2026-12-16;QEMU 攒轮+login 达标口径):
   IR 面=真机 intrline=10 注册成(reg-rc=0)交付死;V2M 面=A 上
   found=1 而 pa=0x112411200(4.28G)>装机内存 4GB=构造性垃圾
   (dmidecode 前提勘定);6G QEMU 轮高 pa(6.6GB)传输全通=通用
   代码三面穷尽清白,病收窄至 gnumach-64 真机内核输入面。R7
   DMA32 knob 刀(ata_get_params tb 换 vm_allocate_contiguous)
   =理论检验刀;**CMD_ERR 门吃 memcpy**(TIMEOU 在 params 面恒
   零,真值观测位不可选 params 面)。R8 V2MD 输入线(ri_s/ri_o/
   vo/vpo/vpa 五输入原样亮出)=错项自指刀。链式 patch 纪律
   (r5→r6→r8→r7,净版出发=前轮仪器静默丢失实录;函数内 extern
   与文件域同步扩宽);串口 login 达标口径(印量翻倍拖 boot,
   150s→300s)。修复刀设计:②DMA 面按 V2MD 错项分岔(算术修
   vs bounce),①中断面=gnumach 侧交付印刀定位(注册成/交付
   死分岔)。茗篇 §53。
14. **R9 gnumach 印刀+芯片组面定谳**(2026-12-16):intr.c 四锚
   (asserted/sent/FAIL null/FAIL nokm)重编(cross PATH,127 家法
   再踩)→QEMU 300s login 达标(asserted 29898)→gz 注 A sda2
   /boot(scar aa003ed6)→A 轮 rd171g 全静=**芯片组/路由面定谳**
   (HBA 断言→PIRQ→gnumach 分发链断;注册 rc=0 已证;通知/
   接收面排除)。同轮 R7 tb 面修复实证:dmalloc pap=V2M pa 逐位
   合+V2MD 全零偏移(双源对拍形);tb pa 落 pmap 启发式洞区
   (is_physmem=1=BIOS 表内,噪声概率大,e820 候勘)。boot 态
   wd0 仍卡(TIMEOU 门,预期)。茗篇 §54。
15. **R10 散弹形退役+R10c 设计**(2026-12-17):GSI shotgun 三轮
   自伤(port 按 id 查重拒注/非阻塞轮询单 vCPU 饿场/越界
   IOAPIC 写腐配置/裸 pthread 印丢失疑/搬移落点 ret 未初始化
   即判)=形退役,换战场 **R10c=gnumach 内核态印**(ioapic.c
   ioapic_irq_eoi 加 pin 印+ioapic init 路由表印;内核 printf
   恒可见零语境坑;pic_mode=ACPI_PICMODE_APIC 默认实锤=
   legacy line 语义错靶嫌疑坐实)。A 判读:eoi 印火=分发面,
   全静=断言没到 CPU(芯片组面深)。R11=bounce(DMA32 池
   load/sync 面)。茗篇 §55。
16. **R10c 二分大翻案:r10b 尸体二连毒杀**(2026-12-17;茗篇 §56):
   B1/B2/B5 三轮 680 行同型死疑 R10c 锚→镜像 symbol diff(真差
   仅 3 处:ioapic_configure+84/intr_thread+64/rd171k_cnt)+B3/B4
   干净基座逐位复现(122B 差全落 .debug_*=DWARF 元数据,节表
   定位法判良性)+B5 对照轮(纯 R9 核也死)=翻案:overlay rumpdisk
   残件 efb7d294(作废 r10b 轮注盘残留,intrthread 提前退出=中断
   注册成而永不被消费=伪装 fl=0169)毒杀四轮;复位 v5 复跑绿。
   **换件双 md5 对拍律**(构建侧+注盘侧);**tmp 产物时代律**(R11d
   对照链复现 efb7d294 本尊=/tmp/rd171_pci_user-gnu.o 系 07:59
   r10b 时代编译,重链前必核 .o 世代 mtime+md5 对链谱);
   **对照轮纪律**(env 显式随令:R11c 丢 R11_NOSWAP=对照轮变实弹轮)。
17. **R11 bounce 定谳+load 快照 bug**(2026-12-17;茗篇 §57):
   DMA32 池 32×64K(bus_dmamem_alloc 本已走 dmalloc=高区面唯
   dmamap_load 独占);force 全弹 fl=0129(传输零完成,异于 fl=0169)
   =**load 快照 bug**(驱动 load 后改写命令表/FIS,池快照陈旧→设备
   执行陈旧命令→零传输)→拷贝点迁 bus_dmamap_sync(PREWRITE 拷入/
   POSTREAD 拷出,标准 bounce 形)即愈。三格二分:原版绿/auto 直通
   绿/force 死→g 形绿×2+6G×2(force/auto)。池=dmalloc 32×64K
   (槽表{orig,len}+slotof 范围判定+unload 兜底拷回)。bus_dma 单
   文件重编法:内核旗+rump/include 先序(_ds_vacookie 私字段在
   rump/include/sys/bus.h)+vtophys 原型自带(头遮蔽)+改名管道
   (^_ 排除护 _bus_dmamap_load_buffer 原形)+p2.a 同名成员手术
   (.pico)+NOSWAP 对照闸+编译 RC 硬闸(陈 gz 空跑轮防)。
18. **A 轮首实读+①翻案定谳+诊卡系落地**(2026-12-17;茗篇 §58):
   b 侧恒录观测位(cam 独立流→b 库,与 A 死活解耦;A 侧录制随
   Ubuntu 死=1240-43 零帧取证)——帧判读=①死亡上镜再现(fl=0169
   @22.34s/IR line=10 reg 成/零交付印)+**翻案定谳**:SG DELIVER
   id=19+cnt p19=1(EOI 面!)+sd0 at atabus1 attach=交付机制全活;
   真盘=sd0(ahci/scsipi);死因=**设备路径/注册线错配**(wd 注册
   line=10=BIOS legacy 值,真线 19 无人收口=R9「全静」真相;
   「芯片组/路由面死」证伪)。P1(root=sd0)死=sd0 无 Hurd 设备
   节点(machdev 只收 wd 类;两机真设备互镜:QEMU=wd0/A=sd0);
   P2-lite=SG 学习直调(R16:establishment 存 ata handler 上下文,
   SG 探针收非本线通知→直调+ack;QEMU 惰性绿)。**仪器锚点律**:
   挂 device_open 的钩在病机上必死(open 必败),register RPC=
   必火点(R15 迁址验绿)。**指纹三分谱**:fl=0169(XFDONE 置+
   中断丢)/fl=0129(传输零完成)/假 0169(消费面死伪装)。WB-ANOMALY
   墙=A 分配窗落洞区启发式(噪声确认:tb DMA 完成=真 RAM);
   墙限流形(首 8+每 32)。诊卡系(CR-MED→HM-MED 三单,med-cases/
   .workspace)+const §10 工作流纪律(§4/§5/§7 抽离归题)。茗篇 §58。
19. **R29-R37 A 决胜轮链五律一法**(2026-12-17/18;remap 时机→
   mask/ack 槽位→洞窗页带毒;判据=A 机帧验尸逐轮定谳,诊卡 HM-MED-001
   全程):①**指针绑定时机律**(R33):`prev = &handlers[id]` 在声明
   处绑定即冻结槽位——remap 若在其后,遍历指针仍走旧槽;刀=remap
   前置于 prev 绑定。②**mask/ack 槽位律**(R34,核心律):queue_intr
   排队即 `__disable_irq(dev->irq[id])`(防风暴设计:未 ack 前屏蔽),
   remap 形 id=10 时屏蔽键落**垃圾槽**→真线裸奔→EOI 后电平仍有效→
   IOAPIC 瞬时重发→CPU 100% 中断语境活锁→泵线程永不调度→sent 零印
   指纹;ack 侧 `enable(irqtab.irq[e->id])` 同病。**律:凡按 id 键槽
   的查找(dev->irq[] 键制的 mask/ack 管道全族),重映射必须双侧真线
   覆盖**——R31b 槽位律的泛化完成形;刀=id==10 守卫字面真线。#4 实弹
   =中断交付链首次真硬件全链活(irq fired id=10 连发数千=盘驱动逐条
   真消费)。③**QEMU 盲分支律**(R35):QEMU 不可达分支=未验证分支
   ——2G QEMU 无 [3G,4G) 段,段刀恒 no-op,GREEN 只证 no-op 不证分支;
   盲分支直上真机=console 前秒死重启环首例(段/heap 结构砍伤早引导)。
   ④**e820 段合并桥接陷阱**:biosmem 合并 e820 RAM 条目时经小 RAM 岛
   桥接保留带→分配器自顶向下行军一过线即发 ACPI/保留页(冻结 pa 全落
   保留带实证);真值=直读真机 /sys/firmware/memmap(QEMU 无此地图,
   绿不可追)。⑤**洞窗带 DMA 毒律**(R36/R37):CPU 用 [3G,4G) 高页
   无害(两轮 20K 页实证)而 legacy 盘 DMA 打 3G+ 页即丢传输→无完成
   IRQ→pager 永块;**死亡耦合高页交付数(~n=20K)非时钟**(同死区异
   时钟 70s vs 3m10s 双证);刀=双安全层:释放循环拒发扩全带(>4G
   bounce 页保留,found=1 实证活)+heap 搜索段末压 3G(topdown 偷页
   避带),段结构零动(③教训规避)。⑥**A-形仿真补盲法**(方法论):
   `-m 4G -M pc,max-ram-below-4g=3.5G` 使真机异构内存形([3G,4G)
   有 RAM 页)在 QEMU 可达→盲分支缺口补上→刀先在 QEMU 形上验证
   (GREEN+KBANOM=0+bounce 活)再上真机;QEMU 攒役三轮=A 形 GREEN/
   4G 默认 GREEN/2G 回归。**判读律**:watcher 轮询环退出码非判词源
   (判据读 log 本体);pgrep 15 字符 comm 截断(qemu-system-x86_64=
   18 字符,pgrep -f 或 ps 直核)。茗篇 §59。
20. **脏盘渐近减速律+心跳刀**(2026-12-18;#7 实弹+A/B/C/D/E/F/G 七轮银行):
   ①**脏盘律**:ext2(无日志) rw 挂载后硬切电源=盘必脏→ext2fs 下轮 boot
   强制脏恢复扫描(「FILESYSTEM NOT UNMOUNTED CLEANLY」印)——QEMU 差分
   实证:同核同拓扑单变量=盘脏,行量 4.7×/中断量 4.9×(19K→91K 行);
   真机慢盘+console 双印路径上此扫描=小时级「渐近减速」假死(爆发-停顿
   递增形=扫描逐页爬)。**流程律:A 轮硬切收场后,下一轮前必宿主侧
   e2fsck**;「黑屏≠没启动」(sda2 last-mount 时间戳实证 22:55 轮真引导)。
   ②**心跳刀**(hardclock 10s 一印 hb/pend/unack 三计数):停顿窗死型
   四分岔器(hb 乱停=CPU 面/pend 增=泵饿/unack 增=ack 泄漏/三常=闲等
   待);pend=Σinterrupts(泵积压) unack=Σn_unacked(ack 泄漏)双面计数
   在 queue_intr++/泵送--/ack-- 三触点;**声明必须前置到首次使用前**
   (intr.c ack@122 早于 rd171_qready@220=编红课);hardclock 用 printf
   须补 <kern/printf.h>;hb 与邻印串行拼接=前印无换行化妆面无害。
   ③**单帧 OCR 判滚不可靠**——相邻风暴行常只差一个 hex 位,滚一行在
   帧间看似「就地改字」(薄带闪变异 mixes aliasing);判滚/判停须像素
   差分时间线(历史帧两两差分,爆发-停顿形只有时间线能显形);b 侧
   python 无 PIL=探针假活实录(nohup>/dev/null 崩溃静默,证据系统
   自身先验证律再证)。

## 坑账 · 21(C2/R40→#10 段;2026-12-18 夜–12-19 晨;判据=r16 逐字节复现
## 57e8d23f/rd172 刀 QEMU 七役全绿/#10 落分岔②;全实录=诊单 HM-MED-001
## C2/R40 节+#10 节+ctx 同日条)

①**编译名嵌入律**(md5 谱系复原):静态件 md5 含编入的源文件名
(STT_FILE/DWARF)——复原某代 md5 须**占规范文件名+规范路径形**重编;
尸检序 = 符号表按名 join 比**尺寸**(不比地址,整体平移是噪声)→`strings`
差分——本例全件唯一差就是源文件名。②**/tmp 共名覆写**:后役(r18)
覆写前役(r16)同名 .c/.o;复原以「现源减已知补丁」的逆向法为准,旧备份
(7b.c)未必是真基座。③**sed 改构建脚本自咬两发**:sed 误替换令两轮链的
是同一对象(「同 md5 之谜」=自己的脚本在骗自己)——构建/链接脚本一律
显名重写,禁 sed 就地改。④**机器属性旗位**:`-max-ram-below-4g` 属
`-M pc,max-ram-below-4g=3.5G`,顶层形报 invalid option=发车哑弹;
**QEMU 发车无输出先读 qemu log 本体**。⑤**b 盘 100% 满**:heredoc 写到
一半 No space=半截脚本(下次执行才炸);长役前 `df -h`;根因是时代
镜像(5×7.5G)——判词已落卷的件属可再生工件,清场前逐件点名。⑥**无括号
if 插印**:在 `if (c) printf(..);` 后插第二条语句落在 if **外**=100Hz
滚屏(29816 行)——插印必带自身守卫或并进花括号体;QEMU 门 LINES 基线
(≈19K)即回归探测器。⑦**OCR 数字位互混**:4–6px 字宽下 8/0/2/6/9 互认,
**单帧数字一律不作数**;校验器=计数单调+跨窗字形互证;静段多帧叠加
(取最长静段均值)只提可读性不解歧义;1fps 帧库 10s 桶动帧直方图=节律
量具(风暴 9–10/10,纯心跳 2/10)。帧库律:<1000 字节=无数据≠静屏。
⑧**拒发刀公共汇点律**:「拒发/不入池」刀必须放在**所有入池路径的公共
汇点**(本例 `vm_page_manage`),逐路径堵(vm_page_setup 释放循环)必漏——
现形指纹=被映射的 PA 落在保留带内。⑨**异构形仿真致盲再证**:QEMU A 形
无桥接 e820 段⇒旁路不触发⇒KBANOM=0;拓扑相关代码的「仿真绿」≠
「真机绿」。⑩**A 机输入通路缺失是独立变量**:无 i8042(PS/2)+gnumach
无 USB 栈=没有键盘;「敲回车无反应」不能证死,用户态证据必须自主产生
(启动脚本自印标记),不依赖交互。

## 坑账 · 22(#11 段:R41 首弹+标记三役;2026-12-19 晨;判据=R41 三拓扑
## GREEN+#11 A 轮静止读数 15min 零漂移+标记 v3 QEMU GREEN;全实录=诊单
## HM-MED-001 #11 节+ctx 同日条)

①**1x 原帧不读数**:相机流半帧率/隔行 merge 会把两条心跳行拼成一行,
原尺寸帧上「字段结构对不上已知格式」即成像假象——**先裁放 ≥2x 再读**,
字段谱(如 `hb=.. arr=..`)对不上已知格式一律判伪。②**同字节重复帧=
中继吐缓存帧 ≠ 静屏**:HTTP 相机断流时中继回吐缓存帧,逐帧 md5 相同;
互证=帧库同窗缺秒(1fps 库静屏期逐秒有帧)——poll 律:同帧强制判 quiet
并标 SAME-FRAME,桶直方图加 same/miss 两列。③**证据印要在屏可读时刻
重播**:一次性标记印在风暴窗=双重曝光不可读;**延时重播形**(rc2 毕
sleep 45 后每 60s cat 证据文件×3)让 hello 横幅+退出码落在静屏窗口。
④**rc 脚本后台作业随脚本退出被杀**(Hurd 实证,两轮复现;同环境前台
sleep 3/30 却准时返)——存活类证据走前台延时重播,不走后台循环。
⑤**Hurd 下 sync 不刷数据块**:断电后落盘文件内容乱块(仅部分元数据
落盘;早期单次写如 dropbear.pid 反而存活)——**跨断电文件证据不可靠,
控制台重播为主、文件为辅**。⑥**用户态证据通道=rc2.d**:inittab once 行
(console-run/裸 sh -c)在 Hurd 全无产出,getty(respawn)却活;另
`/var/log` 在本盘镜像不存在,标记文件落**根目录**。

## 坑账 · 23(#12→#13 段:hello 上真机+显微镜首战;2026-12-19 午;判据=
## /cam-step0.out 真机 94B+rc=0/R42 三 GREEN/#13 五钉 43min 全谱;全实录=
## 诊单 HM-MED-001 #12/#13 节+ctx 同日条)

①**证据印要在屏可读时刻重播,文件是断电幸存的第二账本**:一次性印落风暴
窗=相机不可读;**延时重播形**(rc2 毕 sleep 45 后每 60s×3)+**根目录落盘**
(=/cam-*.log;Hurd 下 /var/log 不存在且 sync 不刷数据块)双轨——#12 的
hello 证据全靠文件账翻案。②**「冻结」判读必须过显微镜再定词**:t±/w 冻结
曾被两轮判「死等面」,rd174 显微镜照出 runq=5~6 常驻成员轮转——真身=「CPU
在换人但零可观察进度」;单帧读数(含聚合行)一律先问「换不换人/有没有增量」。
③**单核判读律**:gnumach NCPUS=1(config.h 实证)——run>1 本身=排队信号;
「runq 常驻 6 人 31min 零换人」=排头占 CPU 不还;「换人但零进度」=时间被
烧在无进展处(轮询同状态/quantum 坏)。④**爬行 vs 死锁的分岔=多轮对拍**:
#12 dropbear 254s 未返 vs #13 同核 125s 返回——波动性慢≠恒定死锁,倾向
时序面病(真机定时器相位),#14 的点火印+折中 mblk 计数去钉。⑤**图账连线
判读**(用户拍「水火象形」定形):水=Mach 资源账本(hb/census/micro/rump
四探针),火=驱动面(时钟→调度点火/盘中断→分派/RPC 投递);病=「边断」
——探针对(两侧读数)而非单点读数才能定「断在哪」;scripts/rd175_ledger.py
=自动判读器(六边判据+四分岔,通/断双夹罐自检)。⑥**热路径插印折中律**:
观测对象本身是时延面(RPC)时禁热路径印(量具改变被测面+锁域内慢 I/O=
插桩自伤)——改「热路径原子自增+冷路径慢印出账」(rd175m 形)。

## 坑账 · 23 续(R44→R46 锻刀段:补丁脚本三坑;2026-12-19 晚;判据=R46 三
## GREEN+REBOOT-PASS+装机 KERNEL-MD5-OK;全实录=ctx 12-19 13:0x~16:0x 条)

①**补丁脚本锚必 cat -A 逐字节**:gnumach 源缩进 tab/space 混排是常态
(hardclock 印锚实测 `\t\t`+4 空格,非 `\t\t\t`)——肉眼猜 indent 的锚
静默失配,fix 以为改了而没改(rd176/rd178 两案);锚字符串一律先
`cat -A | grep` 取逐字节形再写脚本。②**extern 声明后必 grep 验「定义在
堂」**:跨文件计数器只在打印点写 extern 声明、不在定义文件写真定义=
编译过而**链接期 undefined 六符号**(rd178 案);extern 落笔后当场
`grep -n "unsigned long rdXXX_" 定义文件` 验定义存在且初值=0。③**patch
脚本「勘定结构」与「落盘」必须同脚本同一 write**:勘结构(打印候选/
assert 探路)与写补丁分两脚本=勘完 abort 后以为已写(「勘而不落」半截
态,rd178 案:勘出 choose_thread 不存在、印了候选,补丁零落盘);
assert 中途炸=前几段已写盘的半截态同族——**改后必 grep -c 复核计数**,
勘与写不分离。

## 坑账 · D 线网络登录路役(D0-D1;2026-12-20;判据=rtl8139×re(4) 同驱银行
## ssh root shell PASS;全实录=ctx 12-20 晚三档+.workspace/
## d1_rtl8111_netdev_campaign_report.md)

①**死组件病(静态库按需取件的结构性盲区)**:RUMP_COMPONENT 注册件=零全局
定义(纯 link_set 段+U 引用)——`-l` 档案按需取件永远拽不动「无人引用符号
的件」:net/netinet/local_component.o 缺席=ifinit 无人调(if_indexlim=0
panic if.c:723)、rump_dev.o(weak-only)缺席=FACTION_DEV 缺=pci 整树不
枚举(无 mainbus/pci0 印)。判据=bin 的 link_set_rump_components 段字节数
÷8=组件计数+boot 期 compinit type=N 扫描印(缺 type=11/0/1=DEV 族缺席)。
修=零全局件显式入链(上游正形=whole-archive 全量 -l%_pic;窄域显式
member=等价形);凡新链 rump 组件面,先扫「member 零 T/D/R/W」清单。

②**intr 面 RPC 无回复楔死(rd87 假象翻案)**:re0 attach 走到
irq_establish 恒卡(sem_wait 永不返)——病不在 create 窗(patch 0001
schedule-wrap 单独不愈,round 6 实证),真身=device_intr_register 打到
父方 control port,而 libmachdev ds_device_intr_register 恒
D_INVALID_OPERATION 且该 port 的 demuxer 不匹配 device 子系统=**无回复**
(连失败回执都无,rd156 FAILED 印也不落)。修=rd120c 语义:main.c 在
fsys_getpriv 覆写前存 raw -d 入 rumpdisk_dev_master_arg,注册/ack 直走
kernel master(patches/rumpnet/0001)。判据链=kernel `irq handler [N]: …
for rumpnet` 交付印+RD87x dprintf 显微(A/B/T/K/M/P/R/ACK 八节点)。

③**MACH_PRINT 副线程不可达**:intrthread 首行 MACH_PRINT 在**健康运行**的
rumpdisk intrthread 上同样零现形——mach_print 从副线程不可达串口;
楔死判据禁用 MACH_PRINT,一律 rumpuser_dprintf(可靠直达)。

④**静态库仪器替换自咬链**:DESTDIR 库被 nbmake install 刷新=从**当前源树**
重编(rd170 时代独立手术件被冲,考古先 cmp 旧库再动手);`-l:libx.a` 精确
名解析按 -L 序取第一个**同名**件——仪器件换入必须同名(libpci-instr.a≠
libpci.a 静默落空,md5 不变即仪器未上链);ar 换 member=ar d 旧+ar r 新。

⑤**socket/2 symlink inode 旧被动记录**:settrans 对 symlink inode 写
翻译器记录=EIO(rc5),但 showtrans 读得到旧记录(Dec 9 wm0 形)——旧记录
每次 INET socket 查找激活 wm0-pfinet→暴毙(死循环假象=pfinet「起不来」)。
修=宿侧 nbd:rm 链接+touch 真节点+rc 脚本 active-start(settrans 无旗直起,
免被动记录写)+dropbear 网后重启(S01 期无网必败)。

⑥**slirp hostfwd accept≠guest 在听**:hostfwd 的 accept 是 slirp 侧假门
(PORT-OPEN 假读数),guest 连不上照样挂着;真判据=SSH 横幅读
(`head -c 40 </dev/tcp/host/port`)。

⑦**console tty 交互病**:挂死脚本占 tty 时后续键入全进其 stdin(批令静默
丢失,echo 只见不见行);仪器洪水淹没 prompt 哨兵读——guest 侧操作优先
**宿侧装刀**(nbd+rc 脚本,开机自起),console 只旁观;必须交互时单批
一次+长候+Ctrl+C 解挂后批令已损需重发。

⑧**grub 链插 machdev 翻译器语义**:libmachdev fsys_getpriv 把服务器自身
port 当 dev_master 发孩子(rd121x 刀注)→未知设备 open **沿链上溯两跳回落**
(ext2fs→rumpnet 认领 re0→rumpdisk 认领 wd0);-h/-d 传参会被 fsys_getpriv
覆写——凡需「kernel master 直达」的 RPC 面,必须在 argp 解析点存 raw 值。
