# Fengling Domain(thy1016/moonbit-hurd)

> **A Unix-like Microkernel OS with Strong Protection Domains and
> Declarative Service Binding**

**Mach 内核 + Hurd 协议 + MoonBit 服务器**:以 GNU Mach 为微内核、用
MoonBit 重写用户态服务器、实现 Hurd RPC 协议的现代类 Unix 操作
系统——黄河至此东折,渡口即端口。**强保护域**守进程隔离:每个
翻译器自成一体,进程即域,端口权利即边界;**声明式服务绑定**
(依赖注入)让服务按声明接线、松耦合通信——落点在组合根
(按 cluster.toml 起服务,三线之三,在途)。

项目代号 **FlyDomain**:Fly 既取轻盈,又谐「风陵」之风——寓系统如风般
自由,如黄河大拐弯般灵动。

名字取**风陵渡**:黄河在此急折向东,人称命运转折之渡。三重意象各有
对位——**大拐弯**是语言栈的转向,服务器从 C 改用 MoonBit,内核不动;
**渡口**是 Mach 端口,翻译器守在节点上摆渡 RPC;**指南车**是契约
恒定,无论上游怎么变,接口定义不变。

致敬金庸笔下的**风陵渡**与**郭襄**:「风陵夜话」一回,郭襄在渡口初闻
神雕侠之名;后世读者题句「风陵渡口初相遇,一见杨过误终身」。本仓取
其「初见」——hello 已在 Hurd 上跑通,第一个 MoonBit 翻译器尚未造出;
名字指方向,不是已达之地。

## 血统明示

**内核沿用,协议遵循,服务器重写**:

- **内核**:GNU Mach(GPLv2+),不改写,修补只走最小补丁。
- **协议**:GNU Hurd 的 RPC 接口,定义在 MIG `.defs` 文件,是唯一真源。
  全量谱勘定:两树 79 张接口卡 / raw 例程 679(2026-12 量具勘定)。
- **服务器**:用 MoonBit 逐簇重写;源自 Linux 的代码(GPLv2-only)不编入
  MoonBit 程序。
- **驱动**:NetBSD rump 层(BSD),经 rumpdisk / rumpnet 装配。
- **语言**:MoonBit(Apache-2.0)。

上游钉面(三树 commit + 工具链 + sysroot)唯一真源见仓根
`upstream.lock`。工程沿用 bitbang2 架构契约与 moonmat 家族的单仓形:
**分生态包,不分生态仓**。

## 缘起

缘起二字,佛家谓诸法依缘而生——此有故彼有。本项目也起于一问:
**MoonBit 能在 GNU/Hurd 上跑吗?**

- **能跑**:hello 已在 Hurd 实机跑通(宿主交叉编译,guest 内静态链接)。
- **跑不稳**:一次 `ping` 即令 Mach panic——2003 年的网卡驱动把短包
  下溢成 4GB 拷贝。现代运力由此立项。
- **可以依赖注入吗**:可以——依缘而起,Hurd 天生如此:服务器持有
  端口权利(能力),不链接实现;.defs 是缘之**形**,端口是缘之**实**。
  所缺者,唯声明式装配——组合根(cluster.toml)由此立项。
- **替它写服务器,先过协议层**:MoonBit 调 Hurd RPC 的入口是 MIG
  `.defs`,不是 C 头文件。协议层由此立项。

2026-12-04 立项,12-05 迁入 bitbang6,12-06 定名 FenglingOS,同日演进
定名 **Fengling Domain**。

## 架构

三层布局:`contracts/`(接口契约)← `server-kit/`(基础库)←
`clusters/`(服务器簇)+ `tools/`。**依赖规则一条**:簇与簇只经
`/servers/*` 命名和 `.defs` 契约相认,不走 import。

三条主线:

1. **现代运力**——virtio 存储与网络,经 rumpdisk / rumpnet 接入;
2. **64 位路由**——跟进 x86_64,MoonBit runtime 按 x86_64 重新适配;
3. **MoonBit 簇试点**——组合根(接替 runsystem,按 cluster.toml 起服务)
   与 hello 翻译器(io/fsys 服务端)起步。

落地顺序:工具链(i686 已通)→ 协议层(`.defs` → 中间表示 → extern 声明
与封装 → 服务端分派;runtime 补齐 GNU/Hurd 平台支持)→ 叶翻译器
(hello 起步)→ 组合根与镜像。暂不做:整体重写上游、替换 pfinet、
桌面环境。

## 官方用语

- **四层名**:产品名 **Fengling Domain**(2026-12-06 演进定名,
  FenglingOS 为曾用名);项目代号 **FlyDomain**(仅是代号,内核是
  GNU Mach);项目名 `thy1016/moonbit-hurd`;远程仓默认
  `72-j/mbt.hurd`(GitHub),镜像 `thy7/mbt.hurd`(gitlink),
  双仓同步发布。并存不互替。
- **定义句**:以 GNU Mach 为微内核、用 MoonBit 重写用户态服务器、实现
  Hurd RPC 协议的现代类 Unix 操作系统。简写:**Mach 内核 + Hurd 协议 +
  MoonBit 服务器**。定位句(英):A Unix-like Microkernel OS with
  Strong Protection Domains and Declarative Service Binding——强保护域
  为现状之形(端口权利隔离),声明式服务绑定指向组合根。
- **术语**:微内核是 **GNU Mach**,不是 Hurd;GNU Hurd 是跑在其上的
  用户态服务器集合及 RPC 协议。**翻译器**(translator)是守在文件系统
  节点上应答 RPC 的用户态服务器;**端口**(port)是 Mach IPC 的端点;
  接口真源是 **MIG `.defs`**。
- **渡口**只作「端口」的品牌雅称,不进代码标识符。

英文一句:Fengling Domain is named after Fenglingdu, where the Yellow
River turns east; *dukou*(渡口), the ferry crossing, is literally
a *port*, and every translator lives in its own protection *domain*.

## 结构表

| 目录 | 定位 | 状态 |
|---|---|---|
| contracts/ server-kit/ clusters/ tools/ | 契约 ← 基础库 ← 簇,三层(簇间只经命名空间与 .defs 契约相认) | 待建 |
| .playground/vbench/ | virtio 运力实验 | 现役,随仓 |
| .workspace/ | VM 运维工具 | 现役,不入仓 |
| patches/ | 内核/服务器补丁队列(quilt 形制,红绿臂双证入库门,首件在册) | 现役 |
| tmp/ | 实验证据留存 | 本地,不入仓 |

**治理件地图**:纪律宪法 = `const.md`;工程契约与坑账 = `AGENTS.md`;
接口契约 = `spec.md`;上游钉面 = `upstream.lock`;构建指南 =
`BUILDING.md`;许可 = `LICENSE`/
`COPYING.GPL-2.0`/README 许可节;补丁队列形制 = `patches/README`;
变更纪事 = `CHANGELOG.md`。
各安其位,不设治理总卷;贡献指引候复现文档落仓随行(CONTRIBUTING)。

## 许可

- **仓面(自研)**:MoonBit 簇、文档 = **Apache-2.0**(LICENSE 全文,
  `moon.mod` 同声明);`scripts/` 交叉构建五件(`fetch_hurd_sysroot.sh`/
  `moonc_link_i686.sh`/`build_runtime_i686.sh`/`moonbit_hurd_deploy.sh`/
  `guest_run.py`,2026-12-11 自 `.workspace` 运维位公开誊真收编——
  `guest_run.py` 脱钥形:口令必经 `HURD_GUEST_PW` 环境变量注入,
  仓内零凭据)= **Apache-2.0**。
- **recon 派生件**(`.playground/vbench/stage/` 的 `main.c`/
  `block-rump.c`/`block-rump.h`/`libmachdev/machdev.h`/
  `libshouldbeinlibc/wire.h` 五件)= **GPL-2.0+**:上游 Hurd/rumpdisk
  版权头原样保留,归属不删(block-rump.c 的 VBD 仪器化改动按 §2a 带
  改件通报);**GPL-2.0 全文见仓根 `COPYING.GPL-2.0`**
  (GPLv2 §1 随附副本)。BSD 族八件——`patches/ld_at_virtio.c`/
  `vb-pciuser-gnu.c`/`subr_autoconf_pin_vbs.c`/`pci_user-64.h`、
  `stage/ioccom-rump.h`、`templates/mkioconf.c`/`mkheaders.c`、
  `build/comp-rumpdev/rump_dev.c`——头注(或补注)自带条件全文。
- **`patches/` 队列随目标树许可**:`gnumach/*` = GPL-2.0+(全文同
  仓根 `COPYING.GPL-2.0`),逐件判词头自含许可行;队列工文
  (README/series)= Apache-2.0。

## 二进制分发

- **现状**:本仓仅分发源码,不随仓分发任何预编译二进制(可执行件、
  静态库、磁盘镜像);构建产物由使用者从源码自行构建生成
  (构建步骤 = `BUILDING.md`)。
- **构建形态**:以 hello 示例为例,支持静态链接(于目标环境内完成
  链接,开箱即运行)与动态链接(依赖目标系统运行库)两种形态。
- **再分发义务**:静态链接产物视目标不同,包含第三方组件——glibc
  (LGPL-2.1+)、GNU Mach / Hurd 用户态接口存根、NetBSD rump 组件
  (BSD 许可)等。依相应许可条款,再分发此类二进制须随附版权声明、
  许可全文及对应源码获取途径。本项目采取源码分发路线,**当前不
  产生上述二进制再分发义务**。
- **预编译工件计划**:将来如经 GitHub Releases 等渠道提供预编译
  工件,将随附成分与许可清单(NOTICE)及对应源码指针。

## 商标声明

Linux® 是 Linus Torvalds 的注册商标。GNU、Mach、Hurd 及所涉上游
项目各归其权利人。本项目内核为 GNU Mach,**非 Linux 发行版**,与
上述各方无隶属或背书关系。
