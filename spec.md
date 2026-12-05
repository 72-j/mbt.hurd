# spec —— moonbit-hurd 世界卷

## §一 范围

**做**:
1. **现代存储运力**:virtio-blk 经 rumpdisk(S1 装配→S2 盘线→S3 毕业门)。
   根因在卷:在役 rumpdisk 对 `1af4:1001` 亲见不认(PCI not configured)
   = `hurd/rumpdisk/Makefile` RUMPSATA 装配清单缺 virtio 三件套。
2. **现代网络运力**:rumpnet + `libvirtio_if_vioif` + QEMU virtio-net-pci
   (候令⑩;S3 后接线)。
3. **64 位路由**:x86_64 尖刀(gnumach master `x86_64/` 13 件机器层 +
   `enable_user32` 混合档;sysroot 换血 + MoonBit runtime 按 x86_64 重带;
   i686 链转存档不报废——i386 仍是上游最成熟形)。
4. **MoonBit 簇试点**:组合根(runsystem 后继)+ hello 翻译器
   (`io`/`fsys` 服务端);先软区后硬区;每簇=一目录+一 cluster.toml。
5. **运维基建**:两岸 VM 门/串口反应式探针/seal 闸门体系(一烧一印×闸门,
   转抄卷 .mingspace/hurd_seal_gate_ming.md)。

**暂不做**(判词在卷,勿反复):
- **pfinet 换栈**——§10.5:网络簇单点巨石(pfinet = hurd 树 39.7%),
  MoonBit 不该以它为靶。
- **桌面 UI 簇**——console 栈存量 2.1 万行,桌面级是另一个量级的工程。
- **上游 bulk 重写**——存量实测 85.3 万行(自有 36.3 万/借来 49.0 万);
  最大的代码动作是把借来码(57.5%)换掉或收编,不是写新簇。

## §二 形状锚

三层布局(§10.5):`contracts/`(.defs+头) ← `server-kit/`(libports 族)
← `clusters/{boot,identity,storage,device,network,terminal,fault}` +
`tools/`。**依赖规则一条**:簇与簇只经 `/servers/*` 命名与 `.defs` 契约
相认,禁 include 彼此内部头。
六边形对位:MoonBit 核自持 port trait(契约 2);Mach IPC/rump/C stub 全
住 adapter;组合根一行装配;开源版/增强版=装配差异,禁 #ifdef 分叉。

## §三 契约

- **簇清单 schema**(cluster.toml):候立,簇数 7/8 拍定随行;词表=数据
  (gen 宪法〇),组合根读清单起服务。
- **seal 契约**:`SEAL=%m%d-%H%M%S`(同秒不重印,异秒必异印);印三角
  (源桩==bin strings)+尺寸量级闸+部署读回门;判词行家族
  `BG:`/`DEPLOY-GATE:`/`VBUILD:`/`HURDVM:`/`HURDSERIAL`。
- **盘契约**:圣盘永不 boot,work 一次一拷;disks.manifest 一烧一印,
  两岸 md5 对拍;盘在用即拒护栏装在原语上。

## §四 验收门

- **S1**:entry-3 bootstrap 三读数——组件注册 `e=0` + `vendor 1af4` 认领
  + `ld0` 现形。
- **S2**:GRUB 第三项(ld0 root)+fstab+MAKEDEV → 三掷 PASS(同靴测试
  规程:部署件在活 VM 永生,净关机才落盘稳)。
- **S3**:vioif 接线 → NET 四步 PASS。
- **常门**:MoonBit deny-warn 0 警 + 罐计数;VM 门 `HURDVM:PASS`;
  gate.sh 与 CI 同形(基建律 14,候 CI 立)。

## §五 演进承诺

- **同靴测试规程**:一切部署判据取自同靴;「部署→sync→杀机」= fsck
  清场血课,永不再犯。
- **家族仓拆分候触发**(届时独立评审):MoonBit 模块 ≥2 且有 import 依赖;
  某单元需独立发版/独立 CI/独立 remote;registry 上架需求。
- **借来码=战略变量**:磁盘已迁(noide+rumpdisk),网卡仍在内核候 S3
  ——迁移路走了一半。

## §六 血统

- 架构契约:bitbang2 AGENTS 15 律(真源 `../../bitbang2/AGENTS.md`)。
- 家族形:bitbang4/moonmat 评审(2026-12-05)——分生态包不分生态仓,
  单仓落形,目录升仓零重排预留。
- 上游:gnumach `52f226e`(12-03)/ hurd `49de97f`(12-01)/
  netbsd-rump `9bb4f1d9`(12-04,sys/rump 稀疏);勘证清单
  `.playground/README.md`(迁入件)。
- 立仓评审与坑账:.mingspace/ 茗篇卷(本地)。
