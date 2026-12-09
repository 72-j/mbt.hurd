# patches —— 内核/服务器补丁队列(quilt 形制)

顶层补丁队列,四钉一轨第二钉(源卷 =
`.mingspace/hurd_mixed_dev_git_ming.md` §三.3.3)。上游钉(commit)
真源在仓根 `upstream.lock`;本队列 = 钉在之上的补丁堆,上游升级 =
补丁堆重放,diff 可审(Debian Hurd 本家同法)。

## 形制

- 一补丁一文件:`<树>/<NNNN>-<名>.patch`(如
  `gnumach/0001-boot-redgreen.patch`),标准 git format-patch 形;
  三树 = `gnumach/` `hurd/` `rump/`,对位 upstream.lock 三钉。
- 定序唯一真源 = `series`:每行一条相对 patches/ 的路径,按行序
  应用;改补丁堆与 series 同笔 commit。
- patch 文件自含**判词头**:为什么 + 影响面 + 上游态势——审读
  不需出 patch;**借道件另带来源血统行**(2026-12-09 纪律):凡补丁
  取自发行版包装层(Gentoo/Guix/Debian)而非上游本尊,判词头附
  `上游: Savannah <commit 或位> | 借道: <发行版/文件位>`——溯上游
  取原补丁为准,包装层只记路条;归属与原许可行不删。

## 入库门(红绿臂双证)

1. **红臂**——无补丁(或补丁摘除)时目标编译面呈基线态,判词在案;
2. **绿臂**——补丁应用后编译过,判词在案;
3. **最小化**——内核补丁能三行不三十行;改面越大,重放越贵。

## 许可

- 队列随目标树许可(补丁不改源许可,逐件判词头自含许可行):
  `gnumach/*` = GPL-2.0+;`hurd/*` = GPL-2.0+;`rump/*` = 按目标件
  (NetBSD 系=BSD)。
- **GPL-3.0-only 件禁入**(2026-12-09 血统勘定):GPL-3-only 代码贴进
  GPL-2.0+ 树 = 合成件被迫按 GPL-3+ 分发,与上游分叉;借道 Guix 的
  一律溯上游 Savannah 取原补丁,Guix Guile 包装层(GPL-3.0+)不入
  本队列、不混 MoonBit 二进制。
- 队列自身工文(本 README/series)= 仓面 Apache-2.0。

## 边界

- vbench 线旧补丁(`.playground/vbench/patches/`,S1/S2 ioconf 六件)
  **留原地不搬**(2026-12-06 拍 B 定谳:立新不搬旧)——消费面在
  vbench build 链内自洽;是否收编顶层 = vbench 役程役毕自决。
- 首件 0001(gnumach rtl8139 短帧下溢三修)已立于 2026-12-07
  (红臂判词在案;绿臂编译证候内核交叉工具链勘实,证后转正)。
