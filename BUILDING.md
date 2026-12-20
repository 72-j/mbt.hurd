# 构建指南——从源码到 GNU/Hurd 产物

> 适用面:在任意 Linux x86_64 宿主上,把一个 MoonBit 项目交叉编译为
> GNU/Hurd(i686)产物并在目标侧静态链接运行。本链已实机验证
> (hello 于 Hurd 实机跑通:宿主交叉编译,guest 内静态链接)。
> **版本钉面唯一真源 = 仓根 `upstream.lock`**——本指南不复述具体
> 版本号,一切以 lock 为准。

## 0. 前置

宿主需要:bash、curl、dpkg-deb(dpkg 工具面)、clang 14(Ubuntu
22.04 缺省 `apt install clang` 即 14,与 `upstream.lock`
host_clang 同源)。

**MoonBit 工具链(夜版,专径安装)**——交叉链只认夜版:stable/dev
版 LLVM 靶焊死,不收 `-llvm-target`。装器两件套(现径
`/install/unix.sh`;旧径 `/install/unix/install.sh` 已 403 失效;
`.cn` 域同径可作备用通道):

```sh
curl -fsS -o install-unix.sh https://cli.moonbitlang.com/install/unix.sh
MOON_HOME=~/kvm/moon-nightly bash install-unix.sh nightly
```

`MOON_HOME` 控安装径(专径装法,不落 `~/.moon`)。装毕对
`upstream.lock` [toolchain] 节核版:

```sh
~/kvm/moon-nightly/bin/moon version
LD_LIBRARY_PATH=~/kvm/moon-nightly/lib ~/kvm/moon-nightly/bin/moonc -v
```

(`moonc -v` 是版本旗正身,`--version` 不存在。)夜版是滚动通道:
取到非钉版 = 按 re-test 律处理(全链重验;升钉 = 役次 commit 注明
为什么),不静默续用——rc1→rc2 漂移下全链实测照走,属正例非豁免。

## 1. sysroot 组装(Debian ports 五件 deb)

源 = `https://deb.debian.org/debian-ports` unstable main
binary-hurd-i386。五件清单(缺一不可)以 `upstream.lock`
[sysroot].debs 为准:libc0.3-dev / libc0.3 / hurd-dev /
libgcc-14-dev / gnumach-dev。

一键形:`scripts/fetch_hurd_sysroot.sh`(本节步骤的脚本化——索引
探测/五件定位/解包/验收一条龙;判词同本节实测注)。

**滚动漂移注**:unstable 索引只存现值——文件名戳可能新于 lock
钉值(实测钉 2.43-8 时索引已滚 2.43-9)。拿到什么跑什么,以本节
验收判据兜底;floatn 过门旗(第 3 节)挂在该版 glibc 上,版本跨
大动即重勘。

```sh
mkdir -p ~/kvm/hurd-sysroot/_debs ~/kvm/hurd-sysroot/root
cd ~/kvm/hurd-sysroot/_debs
# 用 Packages 索引逐件定位(单件整取,勿分块拼)
curl -fsSLO https://deb.debian.org/debian-ports/dists/unstable/main/binary-hurd-i386/Packages.gz
zcat Packages.gz > Packages
# 逐件:grep -A40 "^Package: <包名>" Packages 取 Filename: 行
#       curl -fsSLO https://deb.debian.org/debian-ports/<该路径>
#       dpkg-deb -x <deb 文件> ~/kvm/hurd-sysroot/root
```

实测判词:①binary-hurd-i386 索引只在 deb.debian.org,常见镜像
404;②Packages.gz 分块拉取若混 CDN 版本 = gzip 坏,单件整取最稳;
③验收 = sysroot 内 `usr/lib/i386-gnu/crt1.o` 与
`usr/lib/gcc/i686-gnu/*/libgcc.a` 在堂。

## 2. MoonBit 项目 → i686 对象(靶 i686-pc-gnu)

判词先立:`moon build` 不透传 `-llvm-target`,夜版也须手工重放
(dry-run 是唯一窗口)。三步:

```sh
export MOON_HOME=~/kvm/moon-nightly MOON_TOOLCHAIN_ROOT=~/kvm/moon-nightly
cd <你的 moon 项目根>          # 任一 MoonBit 项目
$MOON_HOME/bin/moon clean
$MOON_HOME/bin/moon build --target llvm
$MOON_HOME/bin/moon build --target llvm --dry-run > /tmp/moon_dry.txt
grep -n 'link-core' /tmp/moon_dry.txt | head -1
```

取 dry-run 里的 link-core 行,做三换一追加:`$MOON_HOME` 占位展开
为专径;行首 `moonc` 换 `$MOON_HOME/bin/moonc` 全径;`-o` 参数换
你的输出位;行尾追加 `-llvm-target i686-pc-gnu`。单行执行:

```sh
LD_LIBRARY_PATH=$MOON_HOME/lib <重放后的整行> -llvm-target i686-pc-gnu
file i686.o    # 应报:ELF 32-bit LSB relocatable, Intel 80386
```

## 3. runtime C 件 → libmoonbitrun686.a

MoonBit runtime = 夜版 `<专径>/lib/runtime/*.c`(26 件)。逐件:

```sh
clang -target i686-pc-gnu --sysroot=~/kvm/hurd-sysroot/root \
  -isystem ~/kvm/hurd-sysroot/root/usr/include/i386-gnu \
  -D__clang_major__=3 -D__clang_minor__=8 \
  -fwrapv -fno-strict-aliasing -ffp-contract=off -O2 \
  -I~/kvm/moon-nightly/include \
  -DMOONBIT_ALLOW_STACKTRACE -DMOONBIT_ALLOCATOR=MOONBIT_ALLOCATOR_SYSTEM \
  -c <件>.c -o <件>.o
# 特例:backtrace.c 去 -DMOONBIT_ALLOW_STACKTRACE(i686 无
#       libbacktrace.a 现货),仅保留分配器旗
ar rcs libmoonbitrun686.a *.o
```

实测判词:①`-D__clang_major__=3 -D__clang_minor__=8` = floatn
过门旗——挂在该版 glibc 上,glibc 动即重勘(upstream.lock 关联
注记);②期望 **PASS = 19/26**:缺口 = **7 件**——dir/fs/tty/
thread_pool/socket(需 `__GNU__` POSIX 臂,runtime 补齐 = 架构线
在途项;socket 咬 Linux 专宏 `TCP_KEEPALIVE`,Hurd glibc 无之)
+ kqueue/watch_kqueue(BSD 专件,永不适用);③archive 成员按需
拉取——未被引用的缺位件不挡链接,故 19 件成军即可用。

## 4. 目标侧(GNU/Hurd 系统内)静态链接 + 运行

两件产物(`i686.o` + `libmoonbitrun686.a`)送入 Hurd 系统(任意
途径:scp/共享盘等),在 Hurd 内:

```sh
gcc -static -o mb-hurd i686.o libmoonbitrun686.a -lm
./mb-hurd; echo exit=$?
```

预期 = 项目自身输出(如 hello)且 `exit=0`。

### guest 系统取得(最小三步;完整启动文档 = M1 候立件,另卷)

1. **取镜像**——官方预装 QEMU 像:
   `https://cdimage.debian.org/cdimage/ports/stable/hurd-i386/`
   下 `debian-hurd.img.tar.xz`,`tar xJf` 解包(勘定 2026-12-11:
   README 示 13.0 版径;本地控制台以 demo/root 免密登录);
2. **起机**(README 官方形,hostfwd 对 2222):

   ```sh
   qemu-system-i386 -enable-kvm -m 2G \
     -drive file=debian-hurd-i386-20250807.img,format=raw,cache=writeback \
     -net user,hostfwd=tcp:127.0.0.1:2222-:22 -net nic,model=e1000
   ```

   (文件名用 tar 解包出的**实名**,勿写 `*` 通配——qemu `-drive
   file=` 不做 glob,字面 `*` 直接 Could not open;上游滚动时以
   解包实名为准,勘定 2026-12-11 = `20250807`。)

   console 在弹出的 QEMU 图形窗(WSL 下 = WSLg 窗;该镜像 grub 为
   `gfxterm` 且内核无 `console=com0`,`-nographic` 下终端静默——
   是输出在 VGA 上,不是死)。GRUB 默认项自动走,~1-2 分钟到
   login。

3. **配 ssh + 工具核验**——官方镜像**开机自动配网**(勘定
   2026-12-11 离线解剖镜像本体):`/etc/network/interfaces` 声明
   `auto /dev/eth0 inet dhcp`,rcS.d `S10networking` 开机跑
   `ifup` → `/sbin/dhclient` 向 slirp 要址(DHCP 链焊死;镜像内
   留证 = 构建期 dhclient 租约库与 syslog 全录,`10.0.2.15` 到手,
   `resolv.conf` 焙烤 `10.0.2.3`);`/servers/socket/2` 节点烙有
   被动翻译器 `/hurd/pfinet -6 /servers/socket/26`。sshd 开机自启
   (rc2.d `S02ssh`);**root/demo 缺省空密码**(shadow 双空)——
   guest console 免密登录后四行(实跑勘定 2026-12-11 U22SEV
   官方像;口令自设,不进任何仓件):

   ```sh
   passwd                                                    # 设口令
   echo 'PermitRootLogin yes' > /etc/ssh/sshd_config.d/root-pw.conf
   /etc/init.d/ssh restart
   reboot                                                    # 稳妥刀(见下)
   ```

   **实跑缺口**:官方像 sshd 全缺省 → `PermitRootLogin
   prohibit-password`——**root 密码登录被拒**,须显式放开;且
   restart 在 Hurd 可能不真生效(改了配置、运行中 sshd 仍旧配置
   = 密码怎么输都 Permission denied),**整机 reboot = 最便宜的
   干净定谳刀**(重跑同命令即可,磁盘写入已持久)。

   gcc 在堂(实跑读数 14.2.0),核一眼即可,缺再
   `apt-get install gcc`——§5 对代链接需 guest gcc;宿主侧
   `export HURD_GUEST_PW=<口令> HURD_GUEST_PORT=2222`
   (`guest_run.py` 环境变量契约,口令不进任何仓件)。

   **备刀**(非官方镜像或 ssh 不通时,console 手敲配网连招;
   `10.0.2.x` = qemu user-net 缺省址,ping 回包同时填 slirp ARP
   表让 hostfwd 的 ssh 可达):

   ```sh
   cd /dev && ./MAKEDEV eth0
   settrans -fgap /servers/socket/2 /hurd/pfinet \
     -i /dev/eth0 -a 10.0.2.15 -g 10.0.2.2 -m 255.255.255.0
   ping -c 1 10.0.2.2 && /etc/init.d/sshd restart
   ```

   > **注意(零仓外依赖)**:本链不依赖任何仓外件——`hurd_vm_up` /
   > `serial_probe` / `inbound_probe` 等为本地 VM 运维位,不在
   > `scripts/`、亦不在本链任何一步的依赖面。凡起机后 ssh 不通,
   > 处置全部在上:主径四行(passwd/PermitRootLogin/reboot)+
   > 本备刀配网连招,**勿寻仓外件**。

### 官方镜像从零到 hi:走通实录(2026-12-11,U22SEV 全程照抄)

以下即本仓第三方复现的完整走通序列(上文的勘定注记在此收敛为
可照敲的顺序;每步预期见注释):

```sh
# ── 1. 宿主:仓 + 夜版工具链 + sysroot(§0/§1)────────────────
git clone https://github.com/72-j/mbt.hurd && cd mbt.hurd
curl -fsS -o install-unix.sh https://cli.moonbitlang.com/install/unix.sh
MOON_HOME=~/kvm/moon-nightly bash install-unix.sh nightly
scripts/fetch_hurd_sysroot.sh                # 预期尾行:验证 crt1.o + libgcc.a 在堂

# ── 2. 官方镜像取得 + 起机(§4 步骤1-2)──────────────────────
mkdir -p ~/kvm/official && cd ~/kvm/official
wget https://cdimage.debian.org/cdimage/ports/stable/hurd-i386/debian-hurd.img.tar.xz
tar xJf debian-hurd.img.tar.xz               # → debian-hurd-i386-20250807.img(~3.9G)
qemu-system-i386 -enable-kvm -m 2G \
  -drive file=debian-hurd-i386-20250807.img,format=raw,cache=writeback \
  -net user,hostfwd=tcp:127.0.0.1:2222-:22 -net nic,model=e1000
# console = 弹出的 QEMU 图形窗;GRUB 默认项自动走,~1-2 分钟到 login

# ── 3. guest(在 QEMU 窗口里敲)────────────────────────────
#    login: root   password: <直接回车,免密>
passwd                                                    # 设口令(记住)
echo 'PermitRootLogin yes' > /etc/ssh/sshd_config.d/root-pw.conf
/etc/init.d/ssh restart
reboot                                                    # 稳妥刀,必做
#    重启后 login: root + 刚设的口令;选核:
fsysopts /servers/socket/2                   # 预期:eth0 10.0.2.15(开机 DHCP 已配)
gcc --version                                # 预期:14.2.0(在堂)

# ── 4. 宿主:一键复现(§5)─────────────────────────────────
cd ~/mbt.hurd
HURD_GUEST_PW=<口令> HURD_GUEST_PORT=2222 \
  scripts/moonbit_hurd_deploy.sh "$PWD/examples/hello"
```

预期尾四行:`i686.o: ELF 32-bit LSB relocatable, Intel 80386` /
`PASS=19 FAIL=7`(+`FAILED: dir fs kqueue socket thread_pool tty
watch_kqueue` 同谱)/ `hi` / `MOONBIT-ON-HURD=0`。实跑判词 =
**`DEPLOY-GATE: 2026-12-11 official-image guest PASS (exit=0)`**
(U22SEV 官方 debian-hurd-i386-20250807.img;scp 需输口令 3-4 次)。

## 5. 一键复现(examples/hello)

§2-4 的脚本化全链 = `scripts/moonbit_hurd_deploy.sh`(§1 一键件
+ 件级 .pre 留档/滚回律内建;工作区父目录自建——/tmp 易失清场后
首跑曾咬 link-core ICE `Llvm_target.Error`,真因 = 写 .o 缺父目录
非夜版漂移,已修入脚本,2026-12-11 实录):

```sh
export HURD_GUEST_PW=<guest 口令>
scripts/moonbit_hurd_deploy.sh "$PWD/examples/hello"
```

预期尾两行 = `hi` + `MOONBIT-ON-HURD=0`。实机判词(2026-12-11,
在役生产 VM):**`DEPLOY-GATE: 2026-12-11 hello-rebuild guest
PASS (exit=0)`**——runtime 19/26(缺口谱 = §3 实测注),guest
`gcc -static` 对代链接,executable-stack 告警 = 已知良性。

冷链第二证(2026-12-11,U22SEV 纯净根):**`REPRO-GATE: 2026-12-11
U22SEV third-party cold-chain PASS (exit=0)`**——第三方机器克隆
本仓 + 按 §0-§5 从零走到 `hi`,全链读数与暖环境证逐字同谱(i686.o
ELF 80386 / PASS=19 FAIL=7 同缺口谱 / guest gcc 15 对代链接)。
   注记:该轮起机以等价运维脚本代 §4 第 2 步(qemu 命令行同形:
   i386/KVM/hostfwd),不影响复现等价性。两证 = 暖环境(在役 VM)与
   冷环境(纯净根第三方场)各一。

   官方镜像第三证(2026-12-11,U22SEV 同日):官方 debian-hurd
   镜像走 §4 主径(自动配网 + PermitRootLogin 刀)→ 同谱全绿
   (`hi` + `MOONBIT-ON-HURD=0`,guest gcc 14.2 对代链)。三证 =
   暖环境 × preview 圣盘 × 官方镜像,复现面全闭环。

## 验收判据(四验)

1. sysroot:`crt1.o` + `libgcc.a` 在堂;
2. `i686.o`:`file` 报 Intel 80386 relocatable;
3. runtime:PASS 19/26,archive 含 19 件成员;
4. 目标侧:静态链出可执行件,运行输出正确,退出码 0。

## 版本纪律

- 一切上游版本(三树 commit / 夜版工具链 / sysroot 五 deb)唯一
  真源 = `upstream.lock`;本指南与脚本面一律读 lock,不读记忆。
- 夜版工具链滚动:取到非钉版 = re-test 全链,升钉 = 役次 commit。
- 核心链脚本已收编 `scripts/`(五件:sysroot 组装/交叉编三段/
  投喂对代链接);`.workspace/` 仍是其正本区与运维扩展件(现役
  不入仓)——步骤漂移以脚本实跑为准、勘定后回灌本指南。
- 许可与再分发义务见 README「二进制分发」节:本仓仅分发源码,
  预编译工件计划亦见该节。

## 5. 64 位演进线(x86_64-gnu)

> 双线取舍评审拍(2026-12-15):i386 = 验收冻结线(§0-§4 快照),
> **本节 = 唯一演进线**。上游 gnumach 钉 `52f226e3`(upstream.lock),
> 补丁堆 `patches/series` 全量应用(0004 = rd116-rd186 x64 全量
> 收编:真硬件使能刀族+①面中断交付刀族+内存面+诊断仪器族+rd173 普查/
> 堵刀段[R41 核:vm_page_manage 旁路拒发+任务普查 rd173t+十秒普查行
> rd173c+异常印带 task=]+rd174-186 段[HM-MED-001 三层病灶链:R49 让出
> 罚金刀(调度稀释愈)→rd183/184 读数仪(IOAPIC RTE/AHCI 设备面)→
> rd185 AHCI 开闸刀(INTxDIS bit7 清+PxIE 置+PxIS 清——0x80 位修后
> #27 实锤)→rd186 唤醒自测刀;钉点 git apply --check 过])。

### 5.1 内核构建

```
# 交叉工具链:x86_64-gnu binutils+gcc → $STAGE/cross64
#   (构建一次,多役复用;版本随 upstream.lock 工具链条)
git clone --depth 1 https://git.savannah.gnu.org/git/hurd/gnumach.git
cd gnumach && git checkout 52f226e3178261257f01251161779323e28385ff
quilt import $REPO/patches/gnumach/*.patch && quilt push -a   # 或 git apply 逐件
./configure --host=x86_64-gnu CROSS_BUILD=x86_64 \  # 交叉形;细目以树内
  --prefix=$STAGE/sysroot-x64                        #  scripts 实跑为准
PATH=$STAGE/cross64/bin:$PATH make -j$(nproc)        # 产物 = ./gnumach (ELF64 multiboot)
```

判词形态(QEMU 车验,2026-12-18):**八轮全绿 login 达成**(三内存拓扑
×2 核代 + 脏盘差分 + 600s soak;heartbeat `rd171h:` 五计数节律在案,
诊单 HM-MED-001)。

### 5.2 磁盘与用户态(OL 工作盘)

- ext2 rootfs 布局:`/boot/gnumach-1.8-amd64-up.gz`(内核 gz)+
  `/hurd/rumpdisk.static`(rumpdisk 用户态盘驱动静态件)+
  GRUB multiboot2 项(内核行 `root=part:2:device:wd0 init=/sbin/init`,
  模块链 pci-arbiter→acpi→rumpdisk→exec→ext2fs)。
- `rumpdisk.static` = rumpkernel 交叉构建链产物(buildrump.sh 形,
  `patches/rump/0001` 在堆)。**构建链收编候令(剩债注记)**——现役
  产物以 md5 对拍流转(r16 世代形)。
- 热复位脏盘律:ext2 无日志,qemu 强杀/真机硬切 = 盘必脏 → 下轮前
  宿侧 `qemu-nbd` + `e2fsck -fy`(rd163 定谳复用;真机同律,诊单 #7)。

### 5.3 轮驱动

`scripts/x64_gnumach_round.sh`:构建→nbd 注盘→QEMU 车验→机械化判读
(LINES/SENT/RD141/HB/LOGIN/VERDICT)。heartbeat 判读:
`rd171h: hb=<秒> pend=<泵积压> unack=<ack 泄漏> arr=<到达年龄s> m19=<线19mask深度>`
——停点分岔器(pend>0 泵饿/unack>0 ack 泄漏/m19>0 mask 漏/三常=闲等)。

### 5.4 64 位 hello 判词(钉形)

**`HELLO64-GATE: 2026-12-14 x86_64-gnu hello on Hurd-amd64 PASS
(RC=0)`**(rd163 step0)——MoonBit `--target llvm -llvm-target
x86_64-pc-gnu` → 交叉 gcc 15.3 runtime archive(19/26 缺口谱与 i686
同族)→ 静态链 1.4MB 自包含 guest 零依赖;两行印 RC=0,加载链定谳。
同役 MVP:`proc_getprivports`→`host_reboot` 两跳 mig RPC 行为级真跑
(libhurduser/libmachuser 静态烤入)。

**现日复验(2026-12-18,R39 仪器核 eff88c9a 之上)**:
**`HELLO64-GATE: 2026-12-18 re-verify on R39 PASS (STEP0-RC=0)`**
——R29-R39 刀族/仪器族零回归实证(串口直驾 login→root→step0,
`MOONBIT-STEP0-HELLO-X86_64` + `STEP0-RC=0` 双判据,driver =
`scripts/serial_console_step0.py`);交互 shell 同轮健康实证
(`-bash-5.3#` 活提示符)。**同日续轮 mbt-reboot R39 复验
REBOOT-PASS**(六行状态机全序+三级 mig 链 getproc→
proc_getprivports→host_reboot+VM 自退;盘 FSCLEAN 净收尾——
全录 = .workspace/hello64_reverify_report.md §八)。

### 5.4.1 mbt-reboot 第三方复跑(2026-12-18 U22SEV-PROD 实证)

> 纯净 Ubuntu 22.04.5(非开发机)从克隆到 `VERDICT: REBOOT-PASS`
> 全链复跑判词在案。工具供给三层:

| 层 | 件 | 取得 |
|---|---|---|
| 系统(apt 自取) | qemu-system-x86(kvm)/e2fsprogs(e2fsck)/util-linux(losetup,mount ext2)/python3/nc(手动直驾)/libmpc3(cross64 gcc 运行依) | `apt install qemu-system-x86 e2fsprogs libmpc3 netcat-openbsd` |
| 仓内(克隆即得) | `scripts/build_runtime_x64.sh`(runtime)/`mbt-reboot/`(源+gen mig 桩)/`serial_mbt_reboot.py`(自动判读,可选) | git clone master |
| **仓外资产(两件,断供明示)** | ①**cross64 交叉工具链** = x86_64-gnu binutils+gcc 15.3 + sysroot(libhurduser.a/libmachuser.a/libc.a 静态族);②**hurd64 基盘** = 7G raw(gnumach 内核+GRUB+debootstrap 用户态树) | ①候 = upstream.lock 补 [toolchain.x64] 钉 + `build_cross64.sh` 构建脚本役(§1 的 x64 对位版);②候 = §六判据②「64 位镜像通道入仓」役;**过渡期 = 向作者索取**(cross64 tar ~650M/基盘 ~2G 压缩,U22SEV 复跑即此形) |

四步:

```sh
# ① runtime archive(kit = 软链组:$KIT/runtime + $KIT/include,
#    moon 安装面布局是 lib/runtime 与 include 分居)
mkdir -p $STAGE/kit && ln -s <moon>/lib/runtime $STAGE/kit/runtime \
  && ln -s <moon>/include $STAGE/kit/include
scripts/build_runtime_x64.sh $STAGE/kit $STAGE/mbrt64   # PASS=19/26
# ② MoonBit 侧(仓根,moon.work)
moon build ./mbt-reboot/src --target llvm
# ③ shim 真臂重编(moon 产的 reboot_shim.o = host 编译器 dummy 臂,
#    跑出 SHIM-DUMMY*/RC=999 即此坑) + 静态链
$CROSS/bin/x86_64-gnu-gcc -O2 -D__GNU__ -c mbt-reboot/src/reboot_shim.c \
  -o /tmp/reboot_shim_x64.o
$CROSS/bin/x86_64-gnu-gcc -static -o mbt-reboot \
  _build/llvm/debug/build/thy1016/mbt-reboot/src/src.o /tmp/reboot_shim_x64.o \
  $STAGE/libmoonbitrun64.a -L$CROSS/sysroot/usr/lib/x86_64-gnu \
  -lhurduser -lmachuser -lpthread    # ELF64 static "for GNU/Hurd"
# ④ 车验:件注入盘(loop offset 1048576 或 nbd)→ QEMU(-no-reboot,
#    ich9-ahci,serial tcp)→ boot ~4min → 串口 login root →
#    /root/mbt-reboot → 判词 = 六行状态机 + SHIM-STAGE1/2/3 +
#    VM 自退(qemu 进程消亡)= REBOOT-PASS
```

判读 marker 序:`MBT-REBOOT-START → SYNC(8s,rc=0) → FSCLEAN(5s,
rc=0) → NOW → SHIM-STAGE1 getproc → STAGE2 proc_getprivports →
STAGE3 host_reboot` → 串口断线 = 复位即证。盘律:ext2 无日志,
QEMU 中途强杀/复位未走 FSCLEAN = 下轮前必 `e2fsck -fy`(盘脏
login 不现,先疑此例);`rd141:/rd171h:` 噪声行 = 仪器核常态,
判读过滤之。

### 5.5 真机形

- 探针项 = GRUB 'GNU/Hurd 64 (A-R1 probe)'(模块链同 §5.2);内核
  件 scp → 挂载 sda2 → cp → **md5 双侧对拍放行**。
- 现状(2026-12-18):QEMU login 达成;真硬件 boot 于载入段静默失速
  (固定里程碑,内核活——heartbeat 仪实证),停点分岔仪 R39 就位,
  诊单 HM-MED-001 全程。

### 剩债

- rumpdisk 交叉构建链收编候令(§5.2 剩债注记);
- Debian gnumach-amd64 打包观察哨(月探;触发 = 复现面迁移役)。
