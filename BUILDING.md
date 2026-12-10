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

预期 = 项目自身输出(如 hello)且 `exit=0`。Hurd 系统镜像取得与
QEMU 启动 = 启动文档(M1 文档套件候立件,另卷)。

## 验收判据(四验)

1. sysroot:`crt1.o` + `libgcc.a` 在堂;
2. `i686.o`:`file` 报 Intel 80386 relocatable;
3. runtime:PASS 19/26,archive 含 19 件成员;
4. 目标侧:静态链出可执行件,运行输出正确,退出码 0。

## 版本纪律

- 一切上游版本(三树 commit / 夜版工具链 / sysroot 五 deb)唯一
  真源 = `upstream.lock`;本指南与脚本面一律读 lock,不读记忆。
- 夜版工具链滚动:取到非钉版 = re-test 全链,升钉 = 役次 commit。
- 全链另有本地运维脚本(`.workspace/`,现役不入仓)——本指南即
  其步骤的公开誊真,步骤漂移以脚本实跑为准、勘定后回灌本指南。
- 许可与再分发义务见 README「二进制分发」节:本仓仅分发源码,
  预编译工件计划亦见该节。
