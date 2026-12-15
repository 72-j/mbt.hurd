#!/bin/bash
# build_runtime_x64.sh —— MoonBit runtime C 件 x86_64-gnu(cross64 gcc)编译 + archive
# 用法(b 机跑): build_runtime_x64.sh <kit目录(runtime/ + include/)> [输出目录] [gcc全径]
# 产物: <out>/*.o + <out>../libmoonbitrun64.a
# 前案: build_runtime_i686.sh(clang i686 形,rd11x);本件 = hurd64 现役形:
#   ① cross64 gcc 15.3 直编——clang floatn 撒谎旗(-D__clang_major__=3)不需要
#   ② --sysroot=cross64/sysroot + -isystem usr/include/x86_64-gnu(multiarch 头)
#   ③ MOONBIT_ALLOCATOR_SYSTEM 全件;backtrace.o 去 ALLOW_STACKTRACE(同前案判词)
#   ④ 逐件记成败不 -e(缺件可见);archive 全收.o,链接期选择性拉取挡缺件尾巴
set -uo pipefail
KIT="${1:?用法: $0 <kit目录> [输出目录] [gcc全径]}"
OUT="${2:-/tmp/mbrt64}"
CROSS="${CROSS64:-$HOME/kvm/stage/cross64}"
CCBIN="${3:-$CROSS/bin/x86_64-gnu-gcc}"
SYS="$CROSS/sysroot"
MA="$SYS/usr/include/x86_64-gnu"
ARCHIVE="$(dirname "$OUT")/libmoonbitrun64.a"
mkdir -p "$OUT"

BASEFLAGS="-fwrapv -fno-strict-aliasing -ffp-contract=off -O2 -I$KIT/include --sysroot=$SYS -isystem $MA"
PASS=0; FAIL=0; FAILED=""
for f in "$KIT"/runtime/*.c; do
  n=$(basename "$f" .c)
  if [ "$n" = "backtrace" ]; then
    EXTRA="-DMOONBIT_ALLOCATOR=MOONBIT_ALLOCATOR_SYSTEM"
  else
    EXTRA="-DMOONBIT_ALLOW_STACKTRACE -DMOONBIT_ALLOCATOR=MOONBIT_ALLOCATOR_SYSTEM"
  fi
  if "$CCBIN" $BASEFLAGS $EXTRA -c "$f" -o "$OUT/$n.o" 2> "$OUT/$n.err"; then
    PASS=$((PASS+1))
  else
    FAIL=$((FAIL+1)); FAILED="$FAILED $n"
  fi
done
echo "PASS=$PASS FAIL=$FAIL"
[ -n "$FAILED" ] && echo "FAILED:$FAILED"
cd "$OUT" && "$CROSS/bin/x86_64-gnu-ar" rcs "$ARCHIVE" ./*.o
echo "archive: $ARCHIVE"
