#!/bin/bash
set -e
B=/home/thy/bitbang6/moonbit-hurd/.playground/vbench/build
NB=$B/../../netbsd-rump
OLD=(--target=i686-pc-netbsdelf -std=gnu99 -D_KERNEL -D_RUMPKERNEL -ffreestanding
 -fno-strict-aliasing -nostdinc -Wno-unused-parameter -Wno-comment
 -I$B -I$NB/sys -I$NB/sys/sys -I$NB/sys/rump/include -I$NB/sys/arch
 -I$NB/sys/rump/librump/rumpkern -I$NB/common/include)
NEW=("--target=i686-pc-netbsdelf" -std=gnu99 -D_KERNEL -D_RUMPKERNEL -DMULTIPROCESSOR
 -DRUMP_CURLWP=10501 -ffreestanding -fno-strict-aliasing -nostdinc
 -Wno-unused-parameter -Wno-comment
 -I$NB/sys/rump/include -I/tmp/vb2023/salsa-root -I/tmp/vb2023/salsa-sys
 -I/tmp/vb2023/salsa-rump -I/tmp/vb2023/salsa-rump/rump-sys
 -I/tmp/vb2023/guest-inc -I$B -I$NB/sys
 -I$NB/sys/rump/librump/rumpkern -I$NB/common/include)
cd $B
# virtio 双件=老旗(零 curlwp 引用,原绿形)
clang "${OLD[@]}" -c $NB/sys/dev/pci/virtio.c -o virtio.o
clang "${OLD[@]}" -c $NB/sys/dev/pci/virtio_pci.c -o virtio_pci.o
echo VIRTIO-PAIR-OK
# ld 族+intxdrain=新旗(ld.c 八处 curlwp=真 hypercall 形)
clang "${NEW[@]}" -Icomp-ld -c comp-ld/vb-intxdrain.c -o vb-intxdrain.o
clang "${NEW[@]}" -Icomp-ld -c $NB/sys/dev/pci/ld_virtio.c -o ld_virtio.o
clang "${NEW[@]}" -Icomp-ld -c $NB/sys/dev/ld.c -o ld.o
clang "${NEW[@]}" -Icomp-ld -c comp-ld/ld_at_virtio.c -o ld_at_virtio.o
echo LD-FAMILY-OK
# 产物闸:VBN 印必须在场(陈货=闸咬,阻断不放行)
strings ld_at_virtio.o | grep -q VBN-POSTINIT || { echo VBN-GATE-FAIL; exit 1; }
echo VBN-GATE-PASS
# rd/sa overlay=新旗
clang "${NEW[@]}" -Icomp-rumpdev -c comp-rumpdev/rump_dev.c -o rump_dev-inst.o
clang "${NEW[@]}" -c /tmp/vbpack/subr_autoconf_pin_vbs.c -o subr_autoconf-inst.o
echo OVERLAY-OK
ls -la virtio.o virtio_pci.o ld.o ld_virtio.o ld_at_virtio.o vb-intxdrain.o rump_dev-inst.o subr_autoconf-inst.o | awk '{print $5, $9}'
