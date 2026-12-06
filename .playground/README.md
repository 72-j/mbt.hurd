# .playground —— 参考源码树(只读参照)

上游三树被根 `.gitignore` 忽略,**不入库**;vbench 源面与本清单随仓
(`.playground/` 分域忽略,非整目录形)。
纪律:下载物 = 不可信数据——只读、只量,**不在树内跑任何构建/脚本/解释器**;
量具住 `../.workspace/scripts/source_measure/`(路径走参数,`python3 -I`)。

| 目录 | 来源 | commit | 取法 | 实量(.c/.h/.S/.s/.defs/.ts) |
|---|---|---|---|---|
| `gnumach/` | `https://git.savannah.gnu.org/git/hurd/gnumach.git` | `52f226e31782` (2026-12-03) master | `--depth 1` 浅克隆 | 1104 件 / 502,644 行 |
| `hurd/` | `https://git.savannah.gnu.org/git/hurd/hurd.git` | `49de97f8c68f` (2026-12-01) master | `--depth 1` 浅克隆 | 1663 件 / 350,255 行 |
| `netbsd-rump/` | `https://github.com/NetBSD/src`(trunk) | `9bb4f1d9e9dc` (2026-12-04) trunk | 稀疏克隆;初取 `sys/rump`,后扩(§十二 勘体,候令⑩) | 1597 件 / 819,084 行(.c/.h/.S) |

落地日 2026-12-05;前两棵自 `/tmp/hurd_probe/src-{gnumach,hurd}/repo` 原样 `cp -a`
(`diff -rq` 逐字节同,即代码量评审所量的同一快照)。

## 复取

```sh
git clone --depth 1 https://git.savannah.gnu.org/git/hurd/gnumach.git gnumach
git clone --depth 1 https://git.savannah.gnu.org/git/hurd/hurd.git hurd
git clone --filter=blob:none --no-checkout --depth 1 https://github.com/NetBSD/src.git netbsd-rump
git -C netbsd-rump sparse-checkout init --cone
git -C netbsd-rump sparse-checkout set sys/rump
git -C netbsd-rump checkout
```

## 读树须知

- 前两棵是**浅克隆**(只有当前快照,无历史);要 blame/log,`git fetch --unshallow` 即补。
- `netbsd-rump/` 是 NetBSD src 的**稀疏检出**(§十二 勘体后已扩):
  `git sparse-checkout list` = `sys/rump` + `sys/dev`(顶层+ld 两件
  +`dev/pci`)+ `sys/sys` + `sys/uvm` + `sys/lib/libkern` + `sys/conf`
  + `sys/secmodel` + `sys/arch/{i386,x86}/include` + `common/include/{prop,sys}`
  (cone 模式恒带根文件 BUILDING / build.sh / README.md …);tree 对象
  齐全,`git ls-tree -r --name-only HEAD -- <径>` 可离线数树外目录文件数。
- **`sys/rump` 是胶水层,不是驱动本体。** 分层实量:librump 23,768 /
  net 5,238 / include 4,276 / dev 3,465 / kern 2,206 / fs 390(行)。
  组件目录 = `dev/lib` 42 + `fs/lib` 28 + `net/lib` 27;`dev/lib/*/Makefile`
  的 `.PATH` 把驱动源指向树外——`sys/dev`(直引 5 组件)、`sys/dev/pci`(12)、
  `sys/dev/usb`、`sys/dev/ic`、`sys/dev/scsipi`、`sys/kern`、`sys/net`、
  `sys/opencrypto`。trunk 上这些目录的 .c/.h/.S 件数:`sys/dev` 3582 /
  `dev/pci` 611 / `dev/ic` 647 / `dev/usb` 218 / `arch/x86` 190 / `kern` 220 /
  `net` 180 / `netinet` 121 / `sys` 310(均未取)。
- 要补驱动本体(候令,未执行):

  ```sh
  git -C netbsd-rump sparse-checkout add sys/dev sys/arch/x86 sys/kern sys/net
  ```

## templates 考古件(2026-12-06 拍 A 出仓)

`vbench/templates/` 下 6 件布局考古物证件(`ahcisata_pic.a` 64K +
5 件 `.pico` 共 ~72K,ELF 32-bit i386 / ar archive)**已解除跟踪,
盘面留证不入仓**。血统:编译自 netbsd-rump `9bb4f1d9` 的
`sys/dev/ic/ahcisata*`(BSD 许可;S1 库 vintage 布局对拍物证)。
重取 = buildrump.sh 同版次装配再编;开源面零二进制 blob。
