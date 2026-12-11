#!/bin/bash
# moonbit_hurd_deploy.sh —— MoonBit 产物投喂 guest + 对代链接 + 真机跑
# 用法: moonbit_hurd_deploy.sh [moon项目根] [main包路径(默认相对项目)]
# 全链(三段):
#   [宿主] moonc link-core → i686.o(scripts/moonc_link_i686.sh)
#   [宿主] runtime 26 件 i686 + archive(scripts/build_runtime_i686.sh)
#   [scp]  i686.o + libmoonbitrun686.a → guest
#   [guest] gcc -static(对代 crt/libc;必走 archive 选择性拉取)
# 依赖: guest 已起且 ssh 通(guest_run.py 的 HURD_GUEST_PW/HURD_GUEST_PORT
#   环境变量已配——口令不内置,仓内零凭据)
# 件级 .pre 自动化(备份纪律 2026-12-06 用户令:怎么留+怎么清两半):
#   deploy_component <新件> <部署位> [保留N=3]
#     部署位已有件 → .pre-<时间戳> 留档,滚回 = cp <部署位>.pre-<戳> <部署位>;
#     prune 内建(每次留档后仅保最新 N)——留档即清点,生命周期在册,
#     无名无台账备份 = damaged/tainted 同款下场(堆积混淆大清扫)。
#   盘级滚回 = qemon.py 快照桥(本地运维件,不入仓;关机态断言+圣盘红线)。
deploy_component() {
  local src=$1 dst=$2 keep=${3:-3} stamp
  if [ -e "$dst" ]; then
    stamp=$(date +%Y%m%d-%H%M%S)
    cp -p "$dst" "$dst.pre-$stamp"
    ls -1t "$dst".pre-* 2>/dev/null | tail -n +$((keep + 1)) | xargs -r rm -f
    echo "pre-kept: $dst.pre-$stamp (keep $keep;滚回 = cp 回位)"
  fi
  cp -p "$src" "$dst"
}
set -euo pipefail
HERE=$(cd "$(dirname "$0")" && pwd)
WORK=/tmp/hurd_probe
SRC="$WORK/i686.o"; ARC="$WORK/libmoonbitrun686.a"

# 1) moonc i686 对象(参数 = 探针场 hello 项目;真项目换第一个参数)
PROJ="${1:-$WORK/hello}"
"$HERE/moonc_link_i686.sh" "$PROJ" "$SRC"

# 2) runtime 体检 + archive
"$HERE/build_runtime_i686.sh" "$WORK/rt686"

# 3) 上投 + guest 对代链接 + 真机跑(件级 .pre:旧 mb-hurd guest 侧留档,
#    prune=keep 3;deploy_component 函数供宿主侧部署位复用)
python3 "$HERE/guest_run.py" --put "$SRC" "$ARC" :/tmp/
python3 "$HERE/guest_run.py" \
  'if [ -e /tmp/mb-hurd ]; then cp -p /tmp/mb-hurd /tmp/mb-hurd.pre-$(date +%Y%m%d-%H%M%S); ls -1t /tmp/mb-hurd.pre-* 2>/dev/null | tail -n +4 | xargs -r rm -f; fi; gcc -static -o /tmp/mb-hurd /tmp/i686.o /tmp/libmoonbitrun686.a -lm 2>&1 | grep -v executable-stack | head -3; /tmp/mb-hurd; echo MOONBIT-ON-HURD=$?' \
  90
