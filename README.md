# moonbit-hurd(thy1016/moonbit-hurd)

GNU/Hurd 现代化改造与 MoonBit 簇试点仓。定位三线:

1. **现代运力**——virtio-blk/net 经 rumpdisk/rumpnet(存储总线评审 §12 +
   「virtio 运力」章程 §13.8;S1 装配 → S2 盘线 → S3 NIC 线);
2. **64 位路由**——x86_64 尖刀(§13.7 章程;gnumach master `x86_64/` 13 件
   + `enable_user32` 混合档基线;sysroot 换血 + MoonBit runtime 按 x86_64
   重带,i686 链转存档不报废);
3. **MoonBit 簇试点**——组合根(runsystem 后继,读 cluster.toml 起服务)+
   hello 翻译器(io/fsys 服务端)起步,先软区后硬区。

血统:bitbang2 架构契约 15 律 + moonmat 家族形单仓落形(2026-12-05 评审:
**分生态包,不分生态仓**)。上游基线:gnumach `52f226e` / hurd `49de97f` /
netbsd-rump `9bb4f1d9`(sys/rump 稀疏;参考树不入库)。

## 结构表

| 卷位 | 定位 | 状态 |
|---|---|---|
| contracts/ server-kit/ clusters/ tools/ | 契约←基础库←簇 三层(簇间只经命名空间+.defs 契约相认) | 候立 |
| .playground/vbench/ | virtio 运力实验(六对象/guest 对代装配/seal 闸门) | 现役,随仓 |
| .workspace/ | VM 运维工具与盘引用(两岸同构) | 现役,gitignore |
| .mingspace/ tmp/ | 茗篇方法论卷/打捞证据 | 本地 |

## 测试门与演进位

门:VM 运维门(`HURDVM:` 判词)+ vbench seal 闸门(`BG:`/`DEPLOY-GATE:`)+
MoonBit deny-warn 门(候首件);真网/实机门归役自跑不入常门。
演进位(候令):簇数 7/8 与 clusters/ 骨架;scripts 收编(⑫e
PROD.manifest);S2 盘线/S3 NIC 线;x86_64 尖刀 S1-S3;MoonBit 首件与
preferred_target 钉。
