#!/bin/sh
# vb-build.sh —— guest 侧装配(在 guest 内运行;宿主经 scp 投入 /tmp/vbench/)
# 输入:/tmp/vbench/{main.c,block-rump.c,block-rump.h,ioccom-rump.h,
#   version.h,libmachdev/,libshouldbeinlibc/,vb-stub.c,六对象}
#   宿主已编好 virtio 侧六对象(compile-virtio.sh);guest 只编 rumpdisk
#   本体两件 + 兼容桩(guest gcc,阶段 5 对代先例)并静链。
# 输出:/tmp/vbench/rumpdisk-virtio.static(部署步装到 /hurd/,不覆盖原件)
set -x
cd /tmp/vbench
SEAL=$(date +%m%d-%H%M%S)
echo "VBUILD: seal=$SEAL"
printf 'const char *vb_seal = "VB_SEAL %s";\n' "$SEAL" > vb-seal.c

for d in /usr/include/hurd /usr/include/mach /usr/include/rump \
         /usr/lib/librump_pic.a /usr/lib/libmachdev.a /usr/lib/libpciaccess.a; do
  [ -e "$d" ] || { echo "VBUILD:FAIL 缺 $d"; exit 2; }
done

# rumpdisk 本体 = Hurd 用户态件(glibc 环境):不 -nostdinc/-ffreestanding;
# -D_GNU_SOURCE(pthread_setname_np 面);-D_RUMP_SATA 沿上游 Makefile 形
CFLAGS="-D_GNU_SOURCE -D_RUMP_SATA -I/usr/include/rump -I/tmp/vbench"
gcc $CFLAGS -c main.c -o main.disk.o || exit 2
gcc $CFLAGS -c block-rump.c -o block-rump.disk.o || exit 2
gcc $CFLAGS -c pci_user-gnu.c -o pci_user-gnu.o || exit 2
gcc -c vb-stub.c -o vb-stub.o || exit 2
gcc -c vb-seal.c -o vb-seal.o || exit 2

# rumpns 重命名通道(rump 上游 = 建库后 objcopy 归档手术;组件对象同法):
# 我方对象未定义符 ∩ 库内 rumpns_<sym> → 逐对象 objcopy 改名
RUMPNSLIBS=$(ls /usr/lib/librump*_pic.a 2>/dev/null)
for o in virtio.o virtio_pci.o component-virtio.o ld_at_virtio.o ld_virtio.o ld.o; do
  for s in $(nm -u $o 2>/dev/null | awk '{print $NF}' | sort -u); do
    if nm $RUMPNSLIBS 2>/dev/null | grep -qE "[A-Z] rumpns_$s\$"; then
      objcopy --redefine-sym $s=rumpns_$s $o
      echo "rumpns: $o $s -> rumpns_$s"
    fi
  done
done

# 链线 = 严格复刻上游 rumpdisk.static-LDLIBS 形(HURDLIBS 先,RUMPSTATIC
# nofifofs whole,RUMPEXTRA scsipi as-needed,再 whole-archive RUMPSATA+
# RUMPLIBS——组件注册员 unreferenced,必须 whole 才入 link_set;
# #1 链的教训:group 化 rump 库 = PCI/ata 组件全不注册 = 零枚举,
# rump 内核能起但 wd0 不现,ext2fs 找不到根)。nvme 族 guest 无库裁除;
# ld/virtio 由六对象直供(组件注册在对象内,同吃 whole 语义)。
gcc -static -o rumpdisk-virtio.static \
  main.disk.o block-rump.disk.o \
  virtio.o virtio_pci.o component-virtio.o \
  ld_at_virtio.o ld_virtio.o ld.o vb-stub.o vb-seal.o subr_autoconf-inst.o pci_user-gnu.o \
  -Wl,--whole-archive -lrumpvfs_nofifofs_pic -Wl,--no-whole-archive \
  -Wl,--whole-archive \
    -lrumpdev_ahcisata_pic -lrumpdev_piixide_pic -lrumpdev_ata_pic \
    -lrumpdev_pic -lrumpdev_disk_pic -lrumpdev_pci_pic -lrumpvfs_pic \
  -Wl,--no-whole-archive \
  -Wl,--start-group \
    -lrump_pic -lrumpuser_pic \
    -lmachdev -lports -ltrivfs -lshouldbeinlibc -liohelp -lihash -lfshelp \
    -lpthread -lpciaccess -ldl -lz -lirqhelp_pic \
    -lrumpdev_scsipi_pic \
  -Wl,--end-group
rc=$?
[ $rc -ne 0 ] && { echo "VBUILD:FAIL 链接 rc=$rc"; exit 2; }
# 印三角闸(源桩==bin strings) + 尺寸量级闸(原件 3971520,±25%)
strings rumpdisk-virtio.static | grep -q "VB_SEAL $SEAL" || { echo "BG:FAIL 印三角"; exit 2; }
SZ=$(stat -c%s rumpdisk-virtio.static)
[ "$SZ" -gt 2900000 ] && [ "$SZ" -lt 5100000 ] || { echo "BG:FAIL 尺寸 $SZ"; exit 2; }
echo "BG: PASS seal=$SEAL size=$SZ"
# 部署读回门(活体部署;/hurd 件 strings 读回对印)
cp rumpdisk-virtio.static /hurd/rumpdisk-virtio.static
chmod 755 /hurd/rumpdisk-virtio.static
strings /hurd/rumpdisk-virtio.static | grep -q "VB_SEAL $SEAL" || { echo "DEPLOY:FAIL 读回对印"; exit 2; }
echo "DEPLOY-GATE: PASS seal=$SEAL"
ls -la rumpdisk-virtio.static
file rumpdisk-virtio.static
echo "VBUILD:OK"
