#	rumpdisk.mk —— hurd/rumpdisk/Makefile 的补链增补(S2 盘线;S3 NIC 线另计)
#
#	上游形:rumpdisk-LDLIBS += ... -Wl,--whole-archive $(RUMPSATA:%=-l%_pic) ...
#	本增补把 virtio 两件并进 RUMPSATA(装配清单缺件 = §12.6 铁证的直接修法)。
#	顺序:总线(rumpdev_pci_virtio)先于盘驱(rumpdev_virtio_ld)。
#
#	宿主直链用法(对代装配,见 guest/assemble.sh):
#	  make -f rumpdisk-virtio.mk rumpdisk-virtio.static
RUMPLIBS  = rump rumpuser rumpdev rumpdev_disk rumpdev_pci rumpvfs
RUMPSATA  = rumpdev_ahcisata rumpdev_piixide rumpdev_ata rumpdev_nvme rumpdev_ld_nvme rumpdev_ld
RUMPVIRTIO = rumpdev_pci_virtio rumpdev_virtio_ld
RUMPEXTRA = rumpdev_scsipi

VB_OBJS  = main.disk.o block-rump.disk.o
VB_OBJS += virtio.o virtio_pci_within_virtio.o
VB_OBJS += component-virtio.o
VB_OBJS += ld_at_virtio.o ld_virtio.o ld.o

CFLAGS_COMMON = -D_RUMP -D_KERNTYPES -D_RUMP_SATA -D_RUMP_COMPONENT_ISA_dev \
	-ffreestanding -fno-strict-aliasing -std=gnu99

# 编译旗与 -I 链在 guest/assemble.sh 里逐条勘定后回填;此件先记结构。
