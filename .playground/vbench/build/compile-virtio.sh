#!/bin/bash
# compile-virtio.sh —— S1 宿主侧交叉编(vbench/build 内运行)
# 前置:netbsd-rump sparse 树已含 sys/sys + arch include + sys/dev/pci
#       + sys/uvm + sys/lib/libkern + sys/secmodel + common/include/prop
# 产物:component-virtio.o virtio.o virtio_pci.o ld_at_virtio.o ld_virtio.o ld.o
# 编旗真源 = sys/rump/Makefile.rump;-D_KERNEL(types.h 的 pthread 守卫)+
#           target i686-pc-netbsdelf(要 __NetBSD__;对象 ABI 与 i686-gnu 同形)
# klinks = build 下 machine/x86 软链(bsd.klinks.mk 的手工形)
# ld_at_virtio.c = comp-ld/ 补丁副本(bmaj/cmaj 提文件域,上游 :79 作用域疏漏)
set -x
cd "$(dirname "$0")"
NB=../../netbsd-rump
FLAGS="--target=i686-pc-netbsdelf -std=gnu99 -D_KERNEL -D_RUMPKERNEL -DMULTIPROCESSOR -DRUMP_CURLWP=10501 -ffreestanding \
 -fno-strict-aliasing -nostdinc -Wno-unused-parameter -Wno-comment \
 -I. -I$NB/sys/rump/include -I$NB/sys \
 -I$NB/sys/sys -I$NB/sys/rump/include \
 -I$NB/sys/arch \
 -I$NB/sys/rump/librump/rumpkern \
 -I$NB/common/include"

mkdir -p comp-virtio comp-ld
cp ../patches/ioconf-virtio.c comp-virtio/ioconf.c
cp ../patches/ioconf-ld_virtio.c comp-ld/ioconf.c
cp ../patches/component-virtio.c comp-virtio/
cp ../patches/vb-intxdrain.c comp-ld/
if [ ! -f comp-ld/ld_at_virtio.c ]; then
  cp $NB/sys/rump/dev/lib/libvirtio_ld/ld_at_virtio.c comp-ld/ld_at_virtio.c
  sed -i 's|^#include "ioconf.c"|#include "ioconf.c"\n\n/* vbench 补丁:bmaj/cmaj 原在 RUMP_COMPONENT_DEV 局部,POSTINIT(:79)同用——提升文件域(上游作用域疏漏,2026-12-05) */\nstatic devmajor_t bmaj = -1, cmaj = -1;|; s|^\tdevmajor_t bmaj = -1, cmaj = -1;$||' comp-ld/ld_at_virtio.c
fi

clang $FLAGS -Icomp-virtio -c comp-virtio/component-virtio.c -o component-virtio.o
clang $FLAGS -c $NB/sys/dev/pci/virtio.c -o virtio.o
clang $FLAGS -c $NB/sys/dev/pci/virtio_pci.c -o virtio_pci.o
clang $FLAGS -Icomp-ld -c comp-ld/ld_at_virtio.c -o ld_at_virtio.o
clang $FLAGS -Icomp-ld -c comp-ld/vb-intxdrain.c -o vb-intxdrain.o
clang $FLAGS -Icomp-ld -c $NB/sys/dev/pci/ld_virtio.c -o ld_virtio.o
clang $FLAGS -Icomp-ld -c $NB/sys/dev/ld.c -o ld.o
ls -la *.o
