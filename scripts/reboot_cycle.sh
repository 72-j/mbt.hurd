#!/bin/bash
# reboot_cycle.sh —— mbt-reboot 车辆一键发车(b 机跑;名实随工具,mvp 史名退役)
# 全链:清场→宿侧修盘→发车(-no-reboot)
# 用法: reboot_cycle.sh [boot|auto]
#   boot(默认) = 发车后交人工(nc 127.0.0.1 4390;凭据走盘谱系账,不入仓)
#   auto       = 发车+driver 判读 mb-poweroff+收车(全自动 PASS/FAIL)
# 判据链(2026-12-14 定谳):
#   ① 热复位本性=不卸盘 → ext2 脏+真伤累积 → 宿侧 e2fsck 必修,
#      不修=guest fsck 人工闸 drop 到 # 壳,login 永不现(病灶非 IRQ 风暴)
#   ② -no-reboot:复位=qemu 退场=PASS 二值信号;循环测=每轮一键重来
#   ③ 只动 step0-ol 系,alpine 试点双客机勿扰(pkill 单笔,模式引号内)
set -uo pipefail
STAGE=~/kvm/stage
OL=$STAGE/step0-ol.qcow2
PORT=4390

# 1) 清场
pkill -f 'step0-ol[.]qcow2' 2>/dev/null
sleep 2

# 2) 宿侧修盘
sudo qemu-nbd -c /dev/nbd0 "$OL"
sleep 1
sudo e2fsck -fy /dev/nbd0p1 > /tmp/reboot-fsck.log 2>&1
FSCK_RC=$?
REAL_FIX=$(grep -ciE "Fix\\? yes|FIXED|corrected" /tmp/reboot-fsck.log)
sudo qemu-nbd -d /dev/nbd0 >/dev/null 2>&1
# e2fsck 退出码面:0=clean 1=已修 2=需重启 4=未修尽(读码不读串,串面是盲区)
# 三档分类(step4 语义):rc=1 零修正行 = 脏旗位例清(step4 后常态,无结构损伤)
case $FSCK_RC in
  0) echo "fsck: clean" ;;
  1) if [ "$REAL_FIX" -gt 0 ]; then
       echo "fsck: repaired ($REAL_FIX 修正行,看 /tmp/reboot-fsck.log)"
     else
       echo "fsck: dirty-flag-cleared(零结构损伤,step4 常态)"
     fi ;;
  2) echo "fsck: REBOOT-WAS-REQUIRED(重跑一轮)" ;;
  *) echo "fsck: ATTENTION rc=$FSCK_RC(看 /tmp/reboot-fsck.log)" ;;
esac

# 3) 发车
cd "$STAGE"
nohup qemu-system-x86_64 -m 2G -M pc -enable-kvm -no-reboot \
  -drive file="$OL",format=qcow2,if=none,id=d0 \
  -device ich9-ahci,id=ahci -device ide-hd,drive=d0,bus=ahci.0 \
  -nic none -display none -serial tcp:127.0.0.1:$PORT,server,nowait \
  >/tmp/reboot-qemu.log 2>&1 &
echo "QEMU-UP pid=$!"
sleep 50

case "${1:-boot}" in
  auto)
    python3 "$STAGE/serial_mbt_reboot.py" $PORT
    CYCLE_RC=$?
    pkill -f 'step0-ol[.]qcow2' 2>/dev/null
    echo "CYCLE-RC=$CYCLE_RC"
    ;;
  *)
    echo "READY: nc 127.0.0.1 $PORT   (login 凭据见盘谱系账,不入仓)"
    ;;
esac
