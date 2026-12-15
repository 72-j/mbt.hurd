///|
// mbt-reboot —— MoonBit-on-Hurd 复位协调器(moonbit-hurd 工具首件;行为名
// 诚实改——硬复位器名 reboot,gnumach 无掉电面,名字阶梯
// reboot→shutdown→poweroff 跟能力阶梯)
// 状态机(step4 盘脱入列):SYNC-BEGIN(8s 预算) → SYNC-DONE(0=sync 完;
// 1=超时强推,损失认账+日志先行) → FSCLEAN-BEGIN(5s 预算,settrans -fg /
// FORCE goaway→diskfs_shutdown clean 位必落盘) → FSCLEAN-DONE(0=clean
// 落盘;1=脏盘认账) → REBOOT-NOW → host_reboot(0) 复位循环。
// FFI 直调 mig 桩形(勘定项①拍定):glibc reboot() 旗翻译面勘不清即绕,
// 旗自定;host_reboot 成功不返回——RC 印即失败诊断面。

///|
extern "C" fn mb_sync_guard(timeout_sec : Int32) -> Int32 = "mb_sync_guard"

///|
extern "C" fn mb_reboot(options : Int32) -> Int32 = "mb_reboot"

///|
extern "C" fn mb_fsclean(timeout_sec : Int32) -> Int32 = "mb_fsclean"

///|
fn main {
  println("MBT-REBOOT-START")
  println("MBT-REBOOT-SYNC-BEGIN budget=8s")
  let rc = mb_sync_guard(8)
  println("MBT-REBOOT-SYNC-DONE rc=\{rc}")
  println("MBT-REBOOT-FSCLEAN-BEGIN budget=5s")
  let frc = mb_fsclean(5)
  println("MBT-REBOOT-FSCLEAN-DONE rc=\{frc}")
  println("MBT-REBOOT-NOW")
  let rc2 = mb_reboot(0)
  println("MBT-REBOOT-RC=\{rc2}")
}
