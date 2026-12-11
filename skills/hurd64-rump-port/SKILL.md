---
name: hurd64-rump-port
description: 64 位 Hurd/rump 移植工程技能(rd1→rd105 蒸馏正典)——诊断方法论/活窗取证/编旗链接/运行时诊断/构建部署/交叉链建制。Use when 64 位 Hurd 战役排障(楔死/中断/IOAPIC/rumpdisk)、交叉链建制、活窗断点取证,或需要判词级打法与判据时。
---

# 64 位 Hurd/rump 移植工程技能

缘起:rd1→rd105 实战判词蒸馏。含 rd95 翻案后正典(副本驻留≠执行
漂移)与 rd104/105/107 线错配双层伤定谳。每条 = 适用 → 操作 →
判据;括注 = 判据实例(卷内可溯,非叙事)。

## 〇 · 契约链总纲(脾气论)

**总判**:64 位移植 = 对齐软件栈的**契约链**;硬件/固件脾气是排查
链的**末端一环,不是主线**。铁证:多数楔点修完不碰任何硬件寄存器
系统就能往前跑(curlwp=编旗、rumpns=改名、令牌=舞步)——问题在
软件契约,不在硬件。

| 层 | 契约 | 典型楔点 | 修法面 |
|---|---|---|---|
| ① 编旗/ABI | 编译器↔库↔内核的承诺 | curlwp HYPERCALL、_FILE_OFFSET_BITS、rpc_phys_addr_t 型宽、MULTIPROCESSOR | 编旗(零硬件) |
| ② 符号/链接 | 静态链接器按需拉取机制 | rumpns 改名、whole-archive 归档、零强符号不入舱 | 链接面 |
| ③ 调度/握手 | rump 组件调度器↔pthread | 令牌楔死、establish 握手竞态、unschedule 舞步 | 运行时逻辑 |
| ④ 硬件/固件 | IOAPIC/PIC/ACPI 真脾气 | pin mask、vector 路由、MADT 缺 override | 末端对齐 |

**排障序律**:从①向④排——前三层全对齐,④才暴露真面目
(rd1→rd105 的「静默挂→install id=9 vs pin14」轨迹即此序);比例
约 7:3 软件对硬件。**④层的病常是软件丢了上下文**:rd105/107 定谳
id=9 双层软件源——(a) PCI conf 0x3C 直读 qemu 填 9,且 compat 宏
`__HAVE_PCIIDE_MACHDEP_COMPAT_INTR_ESTABLISH` 只在非 x86 arch 定义,
x86 双钩整块不编 = PCIIDE 永走普通路径;(b) create(arg) 移位吃未
初始化残值 → intrthread 垃圾域读出 9 → unmask 打错 pin。IOAPIC
忠实执行了软件的错指令——错在 install 面,非硬件脾气(上游 NetBSD
正典 = compat 路径只用 legacy IRQ;Kelly/Zammit 线程同向,见
`hurd-upstream-watch` 种子册)。

**演化预判**:软件契约坑渐尽后硬件面比例上升——那是「最后一公里」
的精细化,不是移植主体。

## 一 · 诊断方法论

**1.1 分层归因**——任何卡住/崩溃/静默,先定层再定因:加载期
(GRUB/ELF)、运行期死城(EIP/HLT)、错误码(EPERM/ENOTTY)、静默楔
(无印无崩)。层未定不猜根因;**层序按 §〇 契约链从①向④排**
(软件契约便宜,硬件末端贵)。判据:能说出「死点在 X 层」且该层
判据(印/寄存器/错误码)已取得。

**1.2 最小复现证伪**——错误码多源时,构造最小案例看活死。最小复现
活 = 排除被怀疑机制本身(posix_spawn ENOENT → spawn=0 st=0 活 →
真因 gcc exec-prefix 解析,全路径治愈)。判据:最小与完整案例活死
不一致处 = 根因方向。

**1.3 三对照设计**——多分叉问题一靴三量同印(mod 指针 +
mod_start/end + 首 4 字节物理直读),区分「载错/转换错/指针错」
(bs6000 四读合一,一靴定谳垃圾头)。判据:至少一量偏离且偏离模式
唯一映射一条分叉。

**1.4 排除链全景**——列全候选逐条证伪(RWE 栈→interp→高址→TLS→
RW LOAD→GNU_PROPERTY→镜像形状→crt1 输入级→pop 单离),最后收窄。
判据:每条有「验证了且不成立」,不是「没验证」。

**1.5 错误码归因**——grep 该码全部返回点,逐点加印定实际走点,
不假设单一返回点(EPERM:nullop 返 0 反证 → 收窄 do_sys_mknod)。
判据:能说出码从哪个函数哪行返回。

**1.6 矛盾即多路**——「端到端印」与「中途读数」矛盾 = **多路并存
信号**(rd105:rcx=14 进 irq_map 而 install 印仍 irq=9 = IDE 走
tag 表另一路)。判据:单路修完必查他路,矛盾不消 = 还有路没找到。

## 二 · 活窗取证纪律

**2.1 归属勘定先于咬面判读(门律)**——共享服务面(install/ds 层)
的咬数是多任务的,不问「谁发的」就归自家 = **归属劫持**(rd85-89
五轮 id=9 咬误归 rumpdisk,实为引导链先行组件)。判据:咬集先读
实参值/端口归属/任务身份,再数咬次。

**2.2 hw 断点一律 + 零咬先疑观测面**——多副本 text 域软断点(0xCC)
读数不作数,一律 hw 断点;但**副本驻留 ≠ 执行漂移**(rd95 翻案:
三副本页级驻留、执行面就是补丁副本、四站贯通实证)——零咬时**先疑
观测面**(stub 读失效/坐标漂/读法错位),勿直判执行流漂移。判据:
零咬结论须过同址双断或离线物理清单(2.10)复核。

**2.3 咬后必 continue**——咬停态计数冻结是观测假象,非卡住
(rd86 首读教训)。判据:continue 后后续断点按预期咬到才算执行流判。

**2.4 测量点选位**——计数恒零先问测量点在卡点前还是后(inc 排
call 后,call 卡死则永零 = 假象)。判据:入口+中段双层布防,单层
恒零无判读力。

**2.5 stub 旁路律**——qemu gdb stub 对 MMIO 读写皆不可信(旁路
MemoryRegion 模拟,RAM 直写语义不触发设备层;rd103 四形写全死、
window 恒 0x8039);断点咬停态普通 RAM 域例外。判据:stub 读数与
内核印冲突,以内核印为准。

**2.6 内核 printf 正形读法**——硬件状态(IOAPIC/PCI 配置)勘定走
内核 debug 印轮(ioapic_configure 后印全 24 pin entry),不走 stub
(rd104 一次全揭开;rd84 物理直读 0xFEC00000 读到 index 杂区 =
读法错位)。判据:印轮读数可被 select 写后回读确认。

**2.7 锁内 printf 引导崩**——simple_lock/spinlock 区内印可重入
死锁致引导崩,二分定谳(含印黑、撤后通 = 印是崩因;rd104
ioapic_toggle_entry)。判据:撤印崩消、他印正常。

**2.8 monitor-stop ≠ 断点咬停**——外部 stop 后 gdb 须 SIGINT 同步,
stub 读仍可能失效。判据:同步后 stub 读与内核印对拍,分歧即 stub 面。

**2.9 符号勘定值随内核重编漂移**——TOML/账本里的符号地址是旧内核
勘定值,重编后漂(TOML 符号 vs 新内核漂 0x20,错位读数巧合吻合 =
假绿温床)。判据:每轮重编后符号重勘,勿吃旧账。

**2.10 物理面三刀(rd95)**——①**离线物理清单刀**:零引导 pmemsave
+ 双签名扫(补丁 jmp vs 原 call 域)→ 副本物理位与代际;PR 段指纹
禁手推,从 ELF 取真。②**页匹配刀守卫**:防零指纹候选海、防 EOF 页
比对截尾。③**free-list 与 DMAP 判别**:页首内核地址重复对 = 回收
链表指针;G 位+RW = DMAP 项非活语境。判据:清单代际一致(如
P5=3=P1)才可下「无旧代幽灵」判。

## 三 · 编旗与链接完整性

**3.1 编旗一致性律**——编旗必须与 guest 真身一致
(MULTIPROCESSOR/RUMP_CURLWP=HYPERCALL/_FILE_OFFSET_BITS=64);错
模式 = 静默错乱非编译错(curlwp 错形 → 锁判断错乱死锁环;OFF_BITS
缺 → DIOCGMEDIASIZE ENOTTY)。判据:preprocessed 输出与真身展开
形态一致。

**3.2 rumpns 双镜像律**——kernel 符号全改名制(rumpns_*),overlay
须同时供定义面+引用面;裸名 = shadow 永不生效 = 印死代码
(rump_dev-inst.o 未改名 → panic/yield 无处解)。判据:nm -A 对比
镜像与消费方,无裸名残留。

**3.3 whole-archive 手术律**——归档块内 overlay 链序无效,唯一形
= 替换归档成员重新 ar。判据:ar t 看成员、nm 看定义面。

**3.4 数据成员入舱律**——纯数据成员零强符号时,静态按需拉取永不
入舱(rumpkern_syscalls.pico 缺席 → 槽指 rumpns_enosys)。判据:nm
确认数据成员强符号在最终产物。

**3.5 destdir 分域律**——destdir 头径只进 BUILDRUMP_CPPFLAGS +
TARGET 编译 CFLAGS/AFLAGS;全局塞 CPPFLAGS 毒 HOST 构建(宿主编
工具看到目标头:__THROW 断/featuretest 关死/enum 双声明)。判据:
HOST 与 TARGET 头搜索路径分开。

## 四 · 运行时诊断

**4.1 两族死亡形态**——libc init 后 fault = crash 横幅 + 139(PC
链全打);init 前 fault = 异常端口未设窗 → 内核 task terminate =
静默 137。判据:SIGKILL(137) 先查早期 fault 静默杀,勿先疑 OOM。

**4.2 中断线错配(先查)**——中断注册成功但不来(user_irq_handler=0):
先对 install 的 id 与硬件实际 pin(install unmask irq=9 ×2 而 IDE
compat 中断走 pin14 = 错配,rd104 机制级铁证;rumpdisk install 的
irq=9 是 native PCI 线,compat 实际走 ISA 14→IOAPIC pin14 永
masked)。判据:install 的 id ≡ 中断实际到达的 pin 号。

**4.3 调度令牌楔死(后查,带门)**——静默挂 + vCPU HLT idle:
pmemsave + 内容签名扫 rcpu_storage(prevlwp/wanted/ci_curlwp/
mtx)。prevlwp=WANTED + mtx 空闲 = 令牌授予舞步没走完。**判前必过
4.2 线配门**——中断不到货的 sem_wait 永等长得就像调度楔(rd84-89
五轮误归教训)。判据:线配排除后,mtx 空闲而 prevlwp=WANTED 才立
楔死判。

**4.4 IOAPIC 读法**——直读 0xFEC00000 读到 IOREDTSEL(index),
非 redtbl。正形 = 先写 IOREGSEL 选 index,再读 IOWIN(+0x10);
IOREDTBL(n) = 0x10+2n(low),mask=bit16,vector=IOAPIC_INT_BASE+gsi。
判据:select 写后回读确认 index 生效,读数解码自洽。

**4.5 组件调度器 kthread 接力竞态**——establish 内 pthread_create
后 sem_wait 卡:单核 vCPU「unschedule 放权 ↔ 新线程起跑」握手竞态;
-smp 2 可化解则 = 竞态,根因在接力环不认 pthread 新线程。判据:
-smp 2 卡点消失 = 握手竞态;不消失 = 接力环本体。

## 五 · 构建与部署

**5.1 换装刀脚本化**——替换 guest 静态件必脚本化(swap_wrapper +
.orig 归档);手敲跑旧件无感(第一轮实跑 78 旧件,GET=857≠884 才
现形)。判据:GET 值 = 预期文件大小。

**5.2 双级验证**——readelf -h 验文件头(ELF64/X86-64/GNU)+ 加载印
验加载链,两级都过才算「本体对 + 链对」(b12.static 垃圾头:readelf
拒认,bs6000 印 hdr=008d8700)。判据:readelf 无 wrong magic,加载
印 hdr=7f454c46。

**5.3 探针限频**——I/O 密集路径(fsck/dd)探针的 console IPC 可碾
压被测路径(自建印拖垮系统 50×,15s 变小时级);限频每 N 次一行或
静默,异常路径保留。判据:限频后耗时回基准量级。

**5.4 pkill -TERM 不用 -9**——-9 跳过缓存刷盘,qcow2 可不一致;
用 -TERM 或 monitor quit 让 QEMU 刷盘;强杀后 qemu-img check。
判据:check 无损坏或引导链正常到 GRUB。

**5.5 验证对象同一**——md5 对拍前核路径与代际(验 5a6317f7 代非
b12 代 = 产物面对不拢假象)。判据:验证路径 ≡ 实际加载路径,代际
一致。

**5.6 mtime 跨盘必错位**——guest 时钟各异,mtime 跨盘比对必错,
用内容签名(md5/sha256)。判据:签名一致则 mtime 差异可忽略。

## 六 · 交叉链建制

**6.1 自建交叉 gcc + mig 交叉**——目标平台无原生链时:交叉
binutils/gcc/mig 三件套(buildrump.sh 消费 TARGET_CC/TARGET_MIG
环境变量)。判据:270 件 librump 产物,ELF 64-bit LSB shared object
金印。

**6.2 MKBINUTILS=no**——用自建交叉 binutils,勿让 buildrump 重编
一套。判据:建制日志无 binutils 重编段。

**6.3 先验 librumpuser**——完整建制前先编 librumpuser dependall,
验 sysroot/头文件/型宽旗(_FILE_OFFSET_BITS=64、RUMP_REGISTER_T)。
判据:交叉 gcc 编过无头文件/型宽错,再推 build.sh tools rump。

## 七 · 速查表

| 律 | 一句话 |
|---|---|
| **契约链序(§〇)** | 软件①编旗→②链接→③握手全对齐,才轮到④硬件;7:3 |
| 分层归因 | 先定层(加载/死城/错误码/静默),再定因;序按契约链 |
| 最小复现 | 最小案例活 = 排除被怀疑机制 |
| 矛盾即多路 | 端到端印×中途读数矛盾 = 还有路没找到 |
| 三对照 | 一靴三量,分叉唯一映射 |
| 排除链 | 逐条证伪,验证了且不成立 |
| 错误码归因 | 码→返回点→修法,不假设单点 |
| **归属门(2.1)** | 咬面先问谁发的,再数咬次 |
| hw 断点 + 零咬疑观测 | 软断点不作数;零咬先疑 stub/坐标/读法 |
| 咬后 continue | 咬停冻结是观测假象 |
| 测量点选位 | 计数恒零先问点位前后 |
| stub 旁路 | MMIO 读写不可信,内核印为准 |
| 锁内 printf | 引导崩,二分定谳 |
| 符号漂移 | 重编后符号重勘,勿吃旧账 |
| 物理三刀 | 清单代际/页匹配守卫/free-list↔DMAP |
| 编旗一致 | 与 guest 真身一致,错 = 静默错乱 |
| rumpns 双镜像 | 定义+引用双面,裸名永不生效 |
| 归档手术 | 链序无效,替换成员重新 ar |
| 数据入舱 | 零强符号永不拉取,显式入舱 |
| destdir 分域 | 全局 -I 毒 HOST 构建 |
| 两族死亡 | init 后=139,init 前=静默 137 |
| **线配门(4.2)** | install id ≡ 实际 pin;先于此判楔死 |
| 令牌楔死 | 线配排除后:prevlwp=WANTED+mtx 空闲 |
| IOAPIC 读法 | 先 IOREGSEL 后 IOWIN,回读确认 |
| kthread 接力 | -smp 2 化解 = 握手竞态 |
| 换装脚本化 | swap_wrapper+.orig,GET 对大小 |
| 双级验证 | readelf -h + 加载印 |
| 探针限频 | I/O 密集路径印静默/限频 |
| pkill -TERM | -9 破 qcow2 一致性 |
| 对象同一 | md5 前核路径+代际 |
| mtime 跨盘 | 必错位,用内容签名 |
| 交叉链 | 自建 gcc+mig;MKBINUTILS=no;先验 librumpuser |
