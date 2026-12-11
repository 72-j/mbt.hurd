# hello —— MoonBit on GNU/Hurd 首件

2026-12-04 里程碑重建件:nightly moonc 以 `-llvm-target i686-pc-gnu`
发射目标码,宿主交叉编 runtime,MoonBit 程序在真实 GNU/Hurd 系统上
静态链接运行——**MoonBit 生态首次在 GNU/Hurd 上的实机验证**。

## 源

`src/main.mbt` —— 打印 `hi` 的最小可执行件(三行)。

## 跑法(一键)

```sh
scripts/moonbit_hurd_deploy.sh "$PWD/examples/hello"
```

三段全链(细节 = 仓根 `BUILDING.md`):

1. **宿主**:`scripts/moonc_link_i686.sh` —— moonc link-core 重放,
   产 `i686.o`(nightly 工具链,`MOON_NIGHTLY` 可换径);
2. **宿主**:`scripts/build_runtime_i686.sh` —— runtime C 件交叉编 +
   `libmoonbitrun686.a`(Debian Hurd sysroot,`HURD_SYSROOT` 可换径);
3. **guest**:scp 上投 → guest 内 `gcc -static` 对代链接 →
   `/tmp/mb-hurd` 真机跑。

## 预期

```
hi
MOONBIT-ON-HURD=0
```

## 真机重验

`DEPLOY-GATE: 2026-12-11 hello-rebuild guest PASS (exit=0)`——在役
2222 生产 VM(GNU/Hurd)实跑判词;runtime 19/26(7 缺口谱=
`BUILDING.md` 勘误值),guest `gcc -static` 对代链接,`hi` +
`MOONBIT-ON-HURD=0`。前置:`HURD_GUEST_PW` 注入口令。

## 前置

- nightly 工具链(缺省 `~/kvm/moon-nightly`)与 Debian Hurd sysroot
  (缺省 `~/kvm/hurd-sysroot/root`)——取得法 = 仓根 `BUILDING.md`;
- guest VM 已起且 ssh 通(`HURD_GUEST_PW`/`HURD_GUEST_PORT` 环境变量,
  口令不内置)。
