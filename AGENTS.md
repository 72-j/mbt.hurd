# moonbit-hurd Agents Guide

GNU/Hurd 现代化改造与 MoonBit 簇试点仓(2026-12-05 立仓;自
`bitbang/moonbit-hurd` 迁址 bitbang6,内容迁入候 S1 役落定)。
**三面一仓**:MoonBit 簇面(`contracts/ server-kit/ clusters/`,候立)、
C/rump 装配面(`.playground/vbench/` 实验区,S1 毕业后按簇位收编)、
VM 运维面(`.workspace/scripts/` 两岸十三件)。区约:**单仓自持**,
互依家族形不拆(2026-12-05 评审;拆仓候触发条件,见 spec §五)。

## 血统

- **bitbang2 架构契约 15 律**(真源 `../bitbang2/AGENTS.md` 新项目架构
  契约;入门位明星仓 moongard):gen 宪法 0-5 / 架构律 1-6 / 验证律
  7-12 / 基建律 13-15。本仓 MoonBit 件立项即受约束——port 让位
  (核自持 port trait,Mach IPC/rump/C stub 全住 adapter)、表驱动
  (cluster.toml 词表=数据)、守恒律双口径在簇面落形。
- **moonbit-hurd 茗篇卷**(`.mingspace/`,本地):hurd_os_cluster_review
  (簇评审+§10 代码量实测+§13 64 路评审)、ming_hurd(坑账)、
  hurd_seal_gate_ming(seal 体系转抄);旧 AGENTS 卷随迁并卷。
- **上游参考树**(`.playground/`,gitignore 不入库):gnumach `52f226e`
  (12-03)/ hurd `49de97f`(12-01)/ netbsd-rump `9bb4f1d9`(12-04,
  稀疏 sys/rump);勘证清单 = `.playground/README.md`(迁入件)。

## 卷位地图

| 卷位 | 内容 | 入库 |
|---|---|---|
| contracts/ server-kit/ clusters/ tools/ | §10.5 三层(契约←基础库←簇)+工具;簇间只经 `/servers/*` 命名与 `.defs` 契约相认,禁 include 彼此内部头 | 候立(簇数 7/8 拍后) |
| .playground/vbench/ | virtio 运力实验区(六对象/guest 对代装配/seal 闸门/patches/templates) | ✓ 随仓 |
| .workspace/ | VM 运维(hurd_vm_up/serial_probe/qemon/guest_run/pcap_summary…)与盘引用;两岸同构,37 岸 md5 对拍 | ✗(收编候令 ⑫e) |
| .playground/{gnumach,hurd,netbsd-rump}/ | 上游参考树 | ✗ 不可信下载物 |
| .mingspace/ tmp/ | 茗篇卷/打捞证据 | ✗ 本地 |

## 门控纪律

- **VM 运维门**:`hurd_vm_up.sh` 判词 `HURDVM:PASS/FAIL`(串口轮
  `HURD_CONSOLE=serial` 判词 `HURDSERIAL`);生产 VM 只经脚本管,
  盘在用即拒护栏装在原语上。
- **vbench 闸门**(seal 体系,转抄卷 §四):编译门(0 undefined)+
  印三角+尺寸量级+部署读回门;判词行家族 `BG: PASS seal=…` /
  `DEPLOY-GATE: PASS seal=…` / `VBUILD:OK`。**同靴测试规程**:部署件
  在活 VM 永生,判据取自同靴;净关机(guest sync/poweroff)才落盘稳。
- **MoonBit 门**(候首件):`moon check --deny-warn && moon test`;
  gate.sh 与 CI 同形同判据(基建律 14)。真网/实机门(VM 起机/串口)
  归役自跑不入常门(验证律 11)。

## git 纪律(承 bitbang 家法,商量制)

- commit/push 候用户令;add 清单与 commit pathspec 同清单,**文件级
  精确**,禁目录级/`git add -A`。
- 每役入库;产物(.mbti/gen 件)与产生它们的改动同笔;文档笔 `docs:…`/
  役次笔 `fix:… 役N:…`。
- remote:origin = gitlink `thy7/mbt.hurd`(仓库名与模块名双名并存,
  用户勘正模块名 thy1016/moonbit-hurd 为准)。

## 工作纪律

主仓 AGENTS 全局律全部适用:一步一步来(工具调用频率忌高)/三震报停/
在途件不代改/共享树 pathspec/pkill 单笔成令/**下载物不可信**(独立
目录、python3 -I、不执行不编译)/大流量与用户实时链路共存。
