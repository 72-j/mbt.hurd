#!/bin/bash
# fetch_hurd_sysroot.sh —— Debian ports hurd-i386 sysroot 组装器
# 用法: fetch_hurd_sysroot.sh [sysroot根目录]   (默认 ~/kvm/hurd-sysroot)
# 产物: <root>/root/{usr/include,usr/lib/i386-gnu,usr/lib/gcc/i686-gnu}
# 坑账:
#   ① binary-hurd-i386 只有 deb.debian.org 有(常见镜像 404)
#   ② Packages.gz 并行 range 分块必走"全量从零"(CDN 混版=gzip 坏)
#   ③ 五件缺一不可: libc0.3-dev/libc0.3/hurd-dev/libgcc-14-dev/gnumach-dev
set -euo pipefail
ROOT="${1:-$HOME/kvm/hurd-sysroot}"
BASE="https://deb.debian.org/debian-ports"
PKGDIR="$ROOT/_debs"; SYS="$ROOT/root"
mkdir -p "$PKGDIR" "$SYS"; cd "$PKGDIR"

# --- 1. 索引:并行 range 全量从零 ---
URL="$BASE/dists/unstable/main/binary-hurd-i386/Packages.gz"
T=$(curl -fsSI --max-time 30 "$URL" | awk 'tolower($1)=="content-length:"{print $2}' | tr -d '\r')
[ -n "$T" ] || { echo "content-length 探测失败"; exit 1; }
rm -f Packages.gz Packages part*
N=6; C=$((T/N))
for i in $(seq 0 $((N-1))); do
  S=$((i*C)); E=$(( (i+1)*C - 1 )); [ "$i" -eq $((N-1)) ] && E=$((T-1))
  curl -fsSL --max-time 240 -r "$S-$E" -o "part$i" "$URL" &
done
wait
cat part0 part1 part2 part3 part4 part5 > Packages.gz
gzip -t Packages.gz || { echo "gzip 坏(混版嫌疑)→ 重跑本脚本"; exit 1; }
zcat Packages.gz > Packages
echo "索引 OK: $(grep -c '^Package:' Packages) 包"

# --- 2. 五件定位+下载+解包 ---
pkgs="libc0.3-dev libc0.3 hurd-dev libgcc-14-dev gnumach-dev"
for p in $pkgs; do
  F=$(grep -A40 "^Package: $p\$" Packages | grep -m1 '^Filename: ' | cut -d' ' -f2)
  [ -n "$F" ] || { echo "找不到 $p"; exit 1; }
  D="$PKGDIR/$(basename "$F")"
  if [ ! -s "$D" ]; then
    echo "拉 $p: $F"
    curl -fsSL --max-time 300 -O "$BASE/$F"
  fi
  dpkg-deb -x "$D" "$SYS"
  echo "解包 $p ✅"
done
echo "sysroot 就位: $SYS"
ls "$SYS/usr/lib/i386-gnu/crt1.o" "$SYS/usr/lib/gcc/i686-gnu/"*/libgcc.a >/dev/null && echo "验证: crt1.o + libgcc.a 在堂"
