/* reboot_shim.c —— mbt-reboot FFI 直调 mig 桩形(双形)
   __GNU__ 真臂: getproc → proc_getprivports → host_reboot(hp, options)
   (勘定项①拍定;mach_host.defs:292;kern/machine.c 二值语义,options=0
   →复位循环;成功不返回)。
   step4 盘脱面:mb_fsclean = fork 子进程 settrans -fg /(FORCE goaway
   →diskfs_shutdown:sync_everything+set_hypermetadata+_diskfs_diskdirty=0
   clean 位必落盘,libdiskfs/shutdown.c:44 实证;挂 alarm 预算,卡死
   杀子强推)。调用序:sync_guard → fsclean → host_reboot。
   非 GNU 本地臂: dummy rc——保 Linux 本地 moon build 链接绿
   (src.o 只含未定符号,真实现 b 机 cross64 链接期注入)。 */
#include <stdio.h>

#ifdef __GNU__
#include <hurd.h>
#include <hurd/process.h>
#include <mach/mach.h>
#include <mach/mach_host.h>
#include <errno.h>
#include <stdlib.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

/* sync_guard(step3 短路形):fork 子进程跑全量 sync,父进程 alarm 预算收割;
   超时 = kill 子进程 + rc=1(数据损失认账,由调用方日志先行)。
   rc:0=sync 完;1=超时强推;2000=fork 失败。 */
static void sync_alarm_handler(int sig) {
  (void)sig; /* no-op handler——只为把 waitpid 打成 EINTR */
}

int mb_sync_guard(int timeout_sec) {
  pid_t pid = fork();
  if (pid < 0) {
    return 2000;
  }
  if (pid == 0) {
    sync();
    _exit(0);
  }
  signal(SIGALRM, sync_alarm_handler);
  alarm(timeout_sec);
  int st;
  pid_t r;
  do {
    r = waitpid(pid, &st, 0);
  } while (r < 0 && errno == EINTR);
  alarm(0);
  if (r == pid) {
    return 0;
  }
  kill(pid, SIGKILL);
  waitpid(pid, &st, 0);
  return 1;
}

/* mb_fsclean(step4 盘脱):fork 子进程 settrans -fg /(根 fs FORCE goaway
   →diskfs_shutdown 走到 clean 位落盘后 exit(0));父进程 alarm 预算收割,
   超时 kill 强推(rc=1,脏盘认账)。rc:0=clean 落盘;1=超时/失败;
   2000=fork 失败。 */
int mb_fsclean(int timeout_sec) {
  pid_t pid = fork();
  if (pid < 0) {
    return 2000;
  }
  if (pid == 0) {
    int rc = system("settrans -fg /");
    _exit(rc == -1 ? 1 : 0);
  }
  signal(SIGALRM, sync_alarm_handler);
  alarm(timeout_sec);
  int st;
  pid_t r;
  do {
    r = waitpid(pid, &st, 0);
  } while (r < 0 && errno == EINTR);
  alarm(0);
  if (r == pid) {
    if (st != 0) {
      return 1;
    }
    return 0;
  }
  kill(pid, SIGKILL);
  waitpid(pid, &st, 0);
  return 1;
}

int mb_reboot(int options) {
  process_t proc;
  mach_port_t host_priv, device_master;
  kern_return_t err;
  printf("SHIM-STAGE1 getproc\n");
  fflush(stdout);
  proc = getproc();
  if (proc == MACH_PORT_NULL) {
    printf("SHIM-FAIL getproc null\n");
    fflush(stdout);
    return 1001;
  }
  printf("SHIM-STAGE2 proc_getprivports\n");
  fflush(stdout);
  host_priv = MACH_PORT_NULL;
  device_master = MACH_PORT_NULL;
  err = proc_getprivports(proc, &host_priv, &device_master);
  if (err != KERN_SUCCESS) {
    printf("SHIM-FAIL privports err=%d\n", err);
    fflush(stdout);
    return (int)err;
  }
  printf("SHIM-STAGE3 host_reboot options=%d\n", options);
  fflush(stdout);
  err = host_reboot(host_priv, options);
  printf("SHIM-FAIL host_reboot err=%d\n", err);
  fflush(stdout);
  return (int)err;
}
#else
int mb_reboot(int options) {
  (void)options;
  printf("SHIM-DUMMY(local)\n");
  fflush(stdout);
  return 999;
}

int mb_fsclean(int timeout_sec) {
  (void)timeout_sec;
  printf("SHIM-DUMMY-FSCLEAN(local)\n");
  fflush(stdout);
  return 0;
}

int mb_sync_guard(int timeout_sec) {
  (void)timeout_sec;
  printf("SHIM-DUMMY-SYNC(local)\n");
  fflush(stdout);
  return 0;
}
#endif
