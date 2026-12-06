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
# -D_FILE_OFFSET_BITS=64(K-M 楔点8 判词,2026-12-06):Hurd 宿主缺省
# off_t=4B,内核侧 NetBSD off_t=8B——DIOCGMEDIASIZE cmd len 位错位
# (0x40046484 vs 真身 0x40086484)=ENOTTY;stat 结构布局/rump_sys_
# pwrite 偏移 ABI 同旗同治(律 6 编旗一致性第三形:ABI 字宽编旗)。
# 真身 rumpdisk 构建带此旗(真身活/我们死之别)。
CFLAGS="-D_GNU_SOURCE -D_RUMP_SATA -D_FILE_OFFSET_BITS=64 -I/usr/include/rump -I/tmp/vbench"
gcc $CFLAGS -c main.c -o main.disk.o || exit 2
gcc $CFLAGS -c block-rump.c -o block-rump.disk.o || exit 2
# pci_user-gnu.c = guest-exact recon 正源(VBP 印组;K-L 枚举段分段刀
# 2026-12-06:trunk 遗物已换成 salsa 系列重构形,refactor-irq 终形+
# 六印=glue 链分段,见 /tmp/vb2023/recon)
gcc $CFLAGS -c pci_user-gnu.c -o pci_user-gnu.o || exit 2
gcc -c vb-stub.c -o vb-stub.o || exit 2
gcc -c vb-seal.c -o vb-seal.o || exit 2
# pv 族(K-L 七跑揭底):vb-stub.o 早已定义 pmap_pv_* 桩 = 绿靴时代
# provider;shim 无 pv 族不假,但供给面在自家桩族,无需第二桩。

# rumpns 改名律(K-L 命名空间案定谳,2026-12-06;六对象窄形 + overlay
# 镜像形同一路径):逐符 --redefine-sym,库内 rumpns_<s> 在册才改
# (选择性映射,非 --prefix-symbols 粗改);例外 = rump_*/rumpdev_*/
# rumpuser_* API 面。pmap_* 不例外(K-L 五跑实证:shim = librump_pic.a
# 内 rumpns_pmap_*,裸名无处存在——活库 grep 即裁,无需白名单)。
# overlay 三件(subr_autoconf-inst/rump_dev-inst/vb-intxdrain)必须
# 定义面同改 = archive 成员面镜像律:成员唯一符全被我解 → 成员永不
# 被拉 → 撞 stubs 不会发生 → 先链者赢 skip 真生效(K-L:裸名 overlay
# 与成员不同名 = shadow 从未生效 = 拍丁 VBCF 印死代码翻案)。
RUMPNSLIBS=$(ls /usr/lib/librump*_pic.a 2>/dev/null)
rumpns_one() {
  o=$1; mirror=$2
  syms=$({ nm -u "$o" 2>/dev/null | awk '{print $NF}'
    [ "$mirror" = 1 ] && nm -g --defined-only "$o" | awk '$3 != "" {print $3}'
  } | sort -u)
  for s in $syms; do
    case "$s" in rump_*|rumpdev_*|rumpuser_*|__*) continue;; esac
    if nm $RUMPNSLIBS 2>/dev/null | grep -qE "[A-Za-z] rumpns_$s\$"; then
      objcopy --redefine-sym "$s=rumpns_$s" "$o" && echo "rumpns: $o $s -> rumpns_$s"
    fi
  done
}
for o in virtio.o virtio_pci.o component-virtio.o ld_at_virtio.o ld_virtio.o ld.o; do
  rumpns_one "$o" 0
done
for o in subr_autoconf-inst.o rump_dev-inst.o vb-intxdrain.o pci_user-gnu.o; do
  [ -e "$o" ] && rumpns_one "$o" 1
done

# 归档手术(K-L 七跑判词,2026-12-06):-lrumpdev_pic 住 whole-archive 块
# = 成员无条件拉出,先链者赢在此块内原理性无效 → 摘成员制:rump_dev.pico
# 摘除,面由 rump_dev-inst.o 独供(镜像律已验),组件 link_set 随成员
# 消失 = 单次注册;上游同法(建库后 objcopy 归档手术)。
# librump_pic.a 不手术:group 内惰性拉出,sa-rns 镜像面已罩,shadow 生效。
cp /usr/lib/librumpdev_pic.a /tmp/vbench/librumpdev_pic.a
ar d /tmp/vbench/librumpdev_pic.a rump_dev.pico
nm /tmp/vbench/librumpdev_pic.a 2>/dev/null | grep -q "rump_dev" && { echo "VBUILD:FAIL 手术未净"; exit 2; }
echo "rumpns: archive surgery librumpdev_pic.a - rump_dev.pico"
# 第二手术(K-L 九跑:pci_user-gnu.pico 同住 librumpdev_pci_pic 的
# whole-archive 块 = 同款无条件拉出;摘除后 VBP overlay 独供)
cp /usr/lib/librumpdev_pci_pic.a /tmp/vbench/librumpdev_pci_pic.a
ar d /tmp/vbench/librumpdev_pci_pic.a pci_user-gnu.pico
nm /tmp/vbench/librumpdev_pci_pic.a 2>/dev/null | grep -q "pci_user" && { echo "VBUILD:FAIL 二手术未净"; exit 2; }
echo "rumpns: archive surgery librumpdev_pci_pic.a - pci_user-gnu.pico"

# suser 入舱(K-M 楔点6 EPERM 判词,2026-12-06):kauth 缺省臂 =
# secmodel_nsecmodels()==0 放行 / >0 拒(NetBSD kern_auth canonical,
# WebFetch trunk 实文)。静态按需拉取制下 secmodel_suser.pico(住
# librump_pic.a,U2 盘点)零引用不入舱;而 extensions 核心(sysctl
# 静态表拽入,O2 调用方 080f14e7)注册模型对 MKNOD 沉默 → root
# MKNOD EPERM(VBN-KA r=1 实测)。真身 librump.so 整舱制 suser 在场
# (O4 nm -D:suser_device_cb=T)开口 root ALLOW——显式抽取入链 =
# 镜像真身组成。成员已是 rumpns 域,禁过 rumpns_one(二次改名破面)。
ar p /usr/lib/librump_pic.a secmodel_suser.pico > secmodel_suser.o \
  || { echo "VBUILD:FAIL suser 抽取失败"; exit 2; }
nm secmodel_suser.o 2>/dev/null | grep -q "rumpns_secmodel_suser_device_cb" \
  || { echo "VBUILD:FAIL suser 成员面不对"; exit 2; }
echo "rumpns: suser 抽取入舱 secmodel_suser.o"

# syscall establishment 入舱(K-M 楔点7,2026-12-06;修形 v2):sysent
# 全表初始 = enosys/nomodule 占位(表字节 objdump 实测),真身由各族
# *_syscalls 成员的 link_set 组件回调经 rump_syscall_boot_establish
# →syscall_establish 运行期填真。**vfs 侧两件(rumpvfs_syscalls/
# vfs_syscalls)已住 -lrumpvfs_pic whole-archive 块=早已在链早已在
# 跑(open 槽活实证);显式再拉=自撞 multiple definition(首轮实测
# 12+ 重定义)。真正缺席者唯一:librump_pic.a 侧 rumpkern_syscalls
# .pico——librump_pic 住 group 块(按需拉取),该成员零强 API 符号
# (U boot_establish+0x22 回调+link_set 4B)永不被拉 → kern 族
# (ioctl/fstat)槽永占 enosys(VBN-SLOT 实测)。律 9 显式入舱;成员
# 已 rumpns 域,禁过 rumpns_one。
ar p /usr/lib/librump_pic.a rumpkern_syscalls.pico > rumpkern_syscalls.o \
  || { echo "VBUILD:FAIL establish 抽取 rumpkern"; exit 2; }
echo "rumpns: syscall establishment rumpkern_syscalls 单件入舱"

# 链线 = 严格复刻上游 rumpdisk.static-LDLIBS 形(HURDLIBS 先,RUMPSTATIC
# nofifofs whole,RUMPEXTRA scsipi as-needed,再 whole-archive RUMPSATA+
# RUMPLIBS——组件注册员 unreferenced,必须 whole 才入 link_set;
# #1 链的教训:group 化 rump 库 = PCI/ata 组件全不注册 = 零枚举,
# rump 内核能起但 wd0 不现,ext2fs 找不到根)。nvme 族 guest 无库裁除;
# ld/virtio 由六对象直供(组件注册在对象内,同吃 whole 语义)。
gcc -static -L/tmp/vbench -o rumpdisk-virtio.static \
  main.disk.o block-rump.disk.o \
  virtio.o virtio_pci.o component-virtio.o \
  ld_at_virtio.o ld_virtio.o ld.o vb-stub.o vb-seal.o subr_autoconf-inst.o rump_dev-inst.o vb-intxdrain.o pci_user-gnu.o \
  secmodel_suser.o rumpkern_syscalls.o \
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
# 命名空间对齐闸(K-L 钉3):shadow 三符裸名定义应零残留
# (config_finalize/do_sys_sync/rootspec 若裸名在场 = overlay 未镜像,
#  印死代码复辟)
if nm rumpdisk-virtio.static 2>/dev/null | grep -qE " [TWDDBGR] (config_finalize|do_sys_sync|rootspec)\$"; then
  echo "VBUILD:FAIL 裸名 kernel 符残留(shadow 失效)"; exit 2
fi
# secmodel 轴组成闸(K-M 楔点6):suser 必须入舱——否则 kauth 对 root
# MKNOD 沉默拒(extensions 注册而 suser 缺席),devnode EPERM panic 复辟
if nm rumpdisk-virtio.static 2>/dev/null | grep -q "rumpns_secmodel_suser_device_cb"; then
  echo "suser-gate: PASS suser 入舱"
else
  echo "VBUILD:FAIL suser 未入舱(root MKNOD 将 EPERM)"; exit 2
fi
# 印三角闸(源桩==bin strings) + 尺寸量级闸(原件 3971520,±25%)
strings rumpdisk-virtio.static | grep -q "VB_SEAL $SEAL" || { echo "BG:FAIL 印三角"; exit 2; }
SZ=$(stat -c%s rumpdisk-virtio.static)
[ "$SZ" -gt 2900000 ] && [ "$SZ" -lt 5100000 ] || { echo "BG:FAIL 尺寸 $SZ"; exit 2; }
echo "BG: PASS seal=$SEAL size=$SZ"
# 部署读回门(活体部署;/hurd 件 strings 读回对印)
# 件级 .pre 留档(备份纪律 2026-12-06:换件必留旧;滚回 = cp .pre-戳 回位;
# prune = keep 3,留档即清点)
DST=/hurd/rumpdisk-virtio.static
if [ -e "$DST" ]; then
  PSTAMP=$(date +%Y%m%d-%H%M%S)
  cp -p "$DST" "$DST.pre-$PSTAMP"
  ls -1t "$DST".pre-* 2>/dev/null | tail -n +4 | xargs -r rm -f
  echo "pre-kept: rumpdisk-virtio.static.pre-$PSTAMP (keep 3)"
fi
cp rumpdisk-virtio.static "$DST"
chmod 755 /hurd/rumpdisk-virtio.static
strings /hurd/rumpdisk-virtio.static | grep -q "VB_SEAL $SEAL" || { echo "DEPLOY:FAIL 读回对印"; exit 2; }
echo "DEPLOY-GATE: PASS seal=$SEAL"
ls -la rumpdisk-virtio.static
file rumpdisk-virtio.static
sync; sync
echo "VBUILD:OK"
