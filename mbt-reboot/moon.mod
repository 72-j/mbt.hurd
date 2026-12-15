// mbt-reboot —— MoonBit-on-Hurd 复位协调器(风岭域工具首件;行为名诚实改,
// 2026-12-15:硬复位器名 reboot,shutdown/poweroff 名留能力阶梯)
// 编排:sync_guard(fork+SIGALRM 短路形,超时强推 rc=1 损失认账)
//       → proc_getprivports → host_reboot(options=0 复位循环)
// 血统:.workspace/mvp/poweroff64 孵化毕业(2026-12-15;MVP 役三段
//       PASS,ctx rd163);const §8 命名律=mbt-* MoonBit 血统前缀;
//       名实评审与 init 六阶梯住 .mingspace/system_shutdown_review_ming.md
// 判据:QEMU 门 mvp_cycle.sh auto(moonbit-hurd/scripts/,战役侧);
//       本仓 CI 面=llvm build+dummy 臂冒烟(本地两臂)
// binary 分发注:Hurd 静态链(libhurduser/libmachuser GPL-2+ combined)
//       → Hurd 实件按 GPL-3.0-or-later 分发;本源码面 Apache-2.0
//       (逐条勘定住 .mingspace/mbt_hurd_governance_ming.md §二)
name = "thy1016/mbt-reboot"

version = "0.1.0"

license = "Apache-2.0"

preferred_target = "native"

description = "MoonBit-on-Hurd shutdown coordinator: sync with forced-progress timeout, then host_reboot via mig stubs"
