#!/bin/bash
# x64_gnumach_round.sh —— 64 位 gnumach 轮驱动(构建→注盘→QEMU 车验→判读)
# C8 收编役伴生件(2026-12-18);形源 = rd171 战役轮脚本族消毒泛化版。
# 依赖:cross64 交叉工具链($STAGE/cross64)、qemu-nbd、qemu-system-x86_64、python3。
# 用法:STAGE=~/kvm/stage OL=$STAGE/step0-ol.qcow2 TAG=r39 ./x64_gnumach_round.sh
#       环境旋钮:MEM(缺省 2G)/SECS(捕获窗,缺省 300)/PORT(串口 tcp 口,缺省 4390)
# 判读:LINES/SENT/RD141/LOGIN/VERDICT(GREEN=login 达成);heartbeat 行样例
#       「rd171h: hb=N pend=M unack=K arr=A m19=X」(patches/gnumach/0004 仪器面)。
set -uo pipefail
STAGE=${STAGE:-$HOME/kvm/stage}
OL=${OL:-$STAGE/step0-ol.qcow2}
TAG=${TAG:-round}
MEM=${MEM:-2G}
SECS=${SECS:-300}
PORT=${PORT:-4390}
G=$STAGE/gnumach-src/gnumach

cd "$STAGE/gnumach-src" || exit 9
PATH=$STAGE/cross64/bin:$PATH make > /tmp/${TAG}_build.log 2>&1
RC=$?
echo "MAKE-RC=$RC"
[ $RC -ne 0 ] && { echo BUILD-FAIL; grep -E "error:" /tmp/${TAG}_build.log | tail -4; exit 9; }
[ -x "$G" ] || { echo NO-GNUMACH; exit 9; }

gzip -9 -c "$G" > /tmp/gnumach_${TAG}.gz
echo "GZ md5=$(md5sum /tmp/gnumach_${TAG}.gz | cut -c1-8)"

# 注盘(OL 工作盘;盘锁纪律:qemu 持盘时不可注)
ps aux | grep "[q]emu-system-x86" | awk '{print $2}' | while read -r p; do kill -9 "$p" 2>/dev/null; done
sleep 2
sudo -n qemu-nbd -d /dev/nbd0 >/dev/null 2>&1; sleep 1
sudo -n modprobe nbd max_part=8 2>/dev/null
sudo -n qemu-nbd -c /dev/nbd0 "$OL" || exit 9
sleep 1
sudo -n e2fsck -fy /dev/nbd0p1 > /tmp/${TAG}_fsck.log 2>&1; echo "fsck-rc=$?"
sudo -n mkdir -p /mnt/hg
sudo -n mount /dev/nbd0p1 /mnt/hg
sudo -n cp /tmp/gnumach_${TAG}.gz /mnt/hg/boot/gnumach-1.8-amd64-up.gz
sudo -n sh -c "sync; md5sum /mnt/hg/boot/gnumach-1.8-amd64-up.gz"
sudo -n umount /mnt/hg
sudo -n qemu-nbd -d /dev/nbd0 >/dev/null 2>&1
echo FLASHED

# QEMU 车验(串口 tcp 捕获;发车与捕获背靠背——server 无缓存字节全丢)
cd "$STAGE" || exit 9
nohup qemu-system-x86_64 -m "$MEM" -M pc -enable-kvm -no-reboot \
  -drive file="$OL",format=qcow2,if=none,id=d0 \
  -device ich9-ahci,id=ahci -device ide-hd,drive=d0,bus=ahci.0 \
  -nic none -display none -serial tcp:127.0.0.1:${PORT},server,nowait \
  -monitor unix:/tmp/${TAG}_monitor.sock,server,nowait \
  > /tmp/${TAG}_qemu.log 2>&1 &
echo "QEMU-UP pid=$!"
python3 "$STAGE/rd171_capture.py" "$PORT" "$SECS" "/tmp/${TAG}_serial.log" 2>/dev/null \
  || python3 /home/thy/kvm/stage/rd171_capture.py "$PORT" "$SECS" "/tmp/${TAG}_serial.log"

f=/tmp/${TAG}_serial.log
echo "LINES=$(wc -l < $f)"
echo "SENT=$(grep -c 'rd171g: intr sent' $f)"
echo "RD141=$(grep -c rd141 $f)"
echo "HB=$(grep -c 'rd171h:' $f)"
echo "LOGIN=$(grep -c 'login>' $f)"
grep -q "login>" $f && echo "VERDICT: GREEN" || echo "VERDICT: DEAD"
