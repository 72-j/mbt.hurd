#!/bin/bash
# build_runtime_i686.sh —— MoonBit runtime C 26 件 i686-pc-gnu 编译 + archive
# 用法: build_runtime_i686.sh [输出目录]   (默认 /tmp/hurd_probe/rt686)
# 产物: <out>/*.o + <out>/../libmoonbitrun686.a
# 判词:
#   ① gnumach-dev/libgcc-14-dev 必在 sysroot(sigcontext/unwind 面)
#   ② -isystem usr/include/i386-gnu(bits/ 走 multiarch 头目录)
#   ③ floatn 撒谎旗(-D__clang_major__=3 -D__clang_minor__=8)过 clang-14 i386 门
#   ④ MOONBIT_ALLOCATOR_SYSTEM(i686 无 mimalloc 现货)
#   ⑤ backtrace.o 去 MOONBIT_ALLOW_STACKTRACE(无 i686 libbacktrace.a)
#   ⑥ 期望 19/26:缺口 = dir/fs/tty/thread_pool(需 __GNU__ POSIX 臂)
#      + kqueue×2(BSD 专件,永不适用);archive 选择性拉取挡尾巴
set -uo pipefail   # 不 -e:逐件记成败
MN="${MOON_NIGHTLY:-$HOME/kvm/moon-nightly}"
SYS="${HURD_SYSROOT:-$HOME/kvm/hurd-sysroot/root}"
OUT="${1:-/tmp/hurd_probe/rt686}"
MA="$SYS/usr/include/i386-gnu"
ARCHIVE="$(dirname "$OUT")/libmoonbitrun686.a"
mkdir -p "$OUT"

BASEFLAGS="-fwrapv -fno-strict-aliasing -ffp-contract=off -O2 -I$MN/include"
PASS=0; FAIL=0; FAILED=""
for f in "$MN"/lib/runtime/*.c; do
  n=$(basename "$f" .c)
  if [ "$n" = "backtrace" ]; then
    EXTRA="-DMOONBIT_ALLOCATOR=MOONBIT_ALLOCATOR_SYSTEM"   # 不带 STACKTRACE
  else
    EXTRA="-DMOONBIT_ALLOW_STACKTRACE -DMOONBIT_ALLOCATOR=MOONBIT_ALLOCATOR_SYSTEM"
  fi
  if clang -target i686-pc-gnu --sysroot="$SYS" -isystem "$MA" \
      -D__clang_major__=3 -D__clang_minor__=8 $BASEFLAGS $EXTRA \
      -c "$f" -o "$OUT/$n.o" 2> "$OUT/$n.err"; then
    PASS=$((PASS+1))
  else
    FAIL=$((FAIL+1)); FAILED="$FAILED $n"
  fi
done
echo "PASS=$PASS FAIL=$FAIL"
[ -n "$FAILED" ] && echo "FAILED:$FAILED"
cd "$OUT" && ar rcs "$ARCHIVE" ./*.o
echo "archive: $ARCHIVE"
