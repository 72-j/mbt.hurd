# vbench —— virtio 运力玩耍区(立项「virtio 运力」S1-S3 的落码与勘定场)

立项章程 = `.mingspace/hurd_os_cluster_review_ming.md` §13.8。
本目录在 `.playground/`(git-ignore)内,代码可改可弃;判词只回灌
茗篇与实验报告,此处只养实验件。

## 目标

重装配 `rumpdisk`(用户态 translator,不碰内核),补链 virtio 组件,
**盘线(ld0)与 NIC 线(vioif)两线兑付**:
- 盘线 = 脱 PIIX3/IDE(§12.6;在役 rumpdisk 对 `1af4:1001` 亲见不认)
- NIC 线 = rtl8139 panic 的绕雷(§11.3;M2 红臂换「换路免疫」)

## 已钉事实(S0,2026-12-05)

- rumpdisk translator 源 = `../hurd/rumpdisk/`(Makefile + block-rump.c/h + main.c)
- 缺件根因 = Makefile 装配清单:`RUMPSATA` 无 virtio 两件
- 补链库名:`rumpdev_pci_virtio`(virtio 总线)/`rumpdev_virtio_ld`(盘驱)/
  `rumpdev_virtio_if_vioif`(NIC)——LIB= 名核自 `../netbsd-rump/sys/rump/dev/lib/*/Makefile`
- 驱动本体在 `sys/dev/pci`(virtio.c / virtio_pci.c / ld_virtio.c / if_vioif.c)
- guest(生产 VM 836571)带全套 `librump*`(含 `_pic.a`)+ `/usr/include/rump`
  头,但**无 virtio 两件**;guest gcc 可用(阶段 5 对代链接先例)
- guest 靶点:GRUB 行 7/13(`root=part:1:device:wd0 noide`)、fstab 行 2/3、
  MAKEDEV 无 ld0

## 布局(逐件落码时补)

```
patches/    rumpdisk/Makefile 的补链改动(盘线两件起)
guest/      上 guest 的装配脚本(scp 清单 + gcc 命令形;对代链接)
boot/       GRUB 第三项草案(串口形,rumpdisk 模块行指新件,IDE 项留回退)
logs/       勘定读数(编译/链接/起机)
```

## 护栏(红线,章程 §13.8)

- 圣盘 `hurd-i686-preview.qcow2` 与生产 VM(/tmp/hurd.pid)分毫不动;
  一切起机走 devref 对照径(`/tmp/hurd_probe/run_devref.sh`)
- guest 内新件只装 `/hurd/rumpdisk-virtio.static`,**不覆盖**原
  `/hurd/rumpdisk.static`;GRUB 只加第三项,IDE/串口原项留回退
- 时间盒:S1 装配链勘不出即结清(章程红线②)
