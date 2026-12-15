///|
// mbt-poweroff —— MoonBit-on-Hurd 关机协调器(moonbit-hurd 工具首件)
// 状态机:MVP2-SYNC-BEGIN(8s 预算) → SYNC-DONE(0=sync 完;1=超时强推,
// 数据损失认账+日志先行) → REBOOT-NOW → host_reboot(0) 复位循环。
// FFI 直调 mig 桩形(勘定项①拍定):glibc reboot() 旗翻译面勘不清即绕,
// 旗自定;host_reboot 成功不返回——POWEROFF-RC 印即失败诊断面。

///|
extern "C" fn mb_sync_guard(timeout_sec : Int32) -> Int32 = "mb_sync_guard"

///|
extern "C" fn mb_poweroff(options : Int32) -> Int32 = "mb_poweroff"

///|
fn main {
  println("MBT-POWEROFF-START")
  println("MBT-POWEROFF-SYNC-BEGIN budget=8s")
  let rc = mb_sync_guard(8)
  println("MBT-POWEROFF-SYNC-DONE rc=\{rc}")
  println("MBT-POWEROFF-REBOOT-NOW")
  let rc2 = mb_poweroff(0)
  println("MBT-POWEROFF-RC=\{rc2}")
}
