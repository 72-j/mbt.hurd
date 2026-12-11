#!/bin/bash
# moonc_link_i686.sh —— moonc link-core i686-pc-gnu 靶重放器
# 用法: moonc_link_i686.sh <moon项目根> <输出.o> [llvm-target三段串]
# 前置: nightly 工具链(~/kvm/moon-nightly, install 脚本 nightly 参数所装)
# 判词: ① stable/dev 版 LLVM 焊死,必 nightly;② moon build 不透传
#        -llvm-target → --dry-run 抓形手工重放;③ 手工调用必全径。
set -euo pipefail
MN="${MOON_NIGHTLY:-$HOME/kvm/moon-nightly}"
PROJ="${1:?用法: $0 <项目根> <输出.o> [triple]}"
OUT="${2:?}"
TRIPLE="${3:-i686-pc-gnu}"
PROJ=$(cd "$PROJ" && pwd)
MOON="$MN/bin/moon"; MOONC="$MN/bin/moonc"
mkdir -p "$(dirname "$OUT")"   # OUT 父目录自建(/tmp 易失清场后首跑必咬,2026-12-11 hello 笔4 实录)

cd "$PROJ"
# 1) 真构建(src.core 必须在堂;成功后 mooncakes 中间件被清,src.core 幸存)
MOON_HOME="$MN" MOON_TOOLCHAIN_ROOT="$MN" "$MOON" clean >/dev/null
MOON_HOME="$MN" MOON_TOOLCHAIN_ROOT="$MN" "$MOON" build --target llvm >/dev/null
# 2) dry-run 抓 link-core 命令形(成功构建不回显,dry-run 是唯一窗口)
MOON_HOME="$MN" MOON_TOOLCHAIN_ROOT="$MN" "$MOON" build --target llvm --dry-run > /tmp/moon_dry.txt
LN=$(grep -n 'link-core' /tmp/moon_dry.txt | head -1 | cut -d: -f1)
[ -n "$LN" ] || { echo "dry-run 里没有 link-core 行"; exit 1; }
# 3) 重放: 展开占位 → 裸 moonc 换全径 → 换 -o → 追 -llvm-target;强制单行
sed -n "${LN}p" /tmp/moon_dry.txt \
  | sed "s|\$MOON_HOME|$MN|g" \
  | sed "s|^moonc |$MOONC |" \
  | sed "s| -o [^ ]*| -o $OUT|" \
  | tr -d '\n' > /tmp/moon_link.sh
printf ' -llvm-target %s\n' "$TRIPLE" >> /tmp/moon_link.sh
LD_LIBRARY_PATH="$MN/lib" bash /tmp/moon_link.sh
file "$OUT"
