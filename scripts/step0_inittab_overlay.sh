#!/bin/bash
# step0_inittab_overlay.sh —— step0 直跑行注入(b 机跑;nbd overlay,基盘零写)
# 判据: inittab 加 c2 once 行 = 开机经 console-run 直跑 mb-hurd-step0 于 com0
# (此盘无 runsystem,getty 对空 /dev/console 静默 respawn 死循环——console-run
#  内核 console 直通为唯一可靠用户面出口)。
# 用法: step0_inittab_overlay.sh   (幂等: overlay 重建,inittab 备份 .pre-step0)
set -euo pipefail
RAW=~/kvm/stage/hurd64.raw
OL=~/kvm/stage/step0-ol.qcow2
MNT=/mnt/step0

qemu-img create -f qcow2 -b "$RAW" -F raw "$OL" >/dev/null
sudo qemu-nbd -c /dev/nbd0 "$OL"
sleep 1
sudo mkdir -p "$MNT"
sudo mount /dev/nbd0p1 "$MNT"
sudo cp -p "$MNT/etc/inittab" "$MNT/etc/inittab.pre-step0"
if ! grep -q "console-run" "$MNT/etc/inittab"; then
  echo 'c2:2:once:/sbin/console-run /bin/sh -c "/root/mb-hurd-step0; echo STEP0-RC=$?"' \
    | sudo tee -a "$MNT/etc/inittab" >/dev/null
fi
tail -2 "$MNT/etc/inittab"
sudo umount "$MNT"
sudo qemu-nbd -d /dev/nbd0 >/dev/null
echo "OVERLAY-READY: $OL"
