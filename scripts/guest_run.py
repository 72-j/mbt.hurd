#!/usr/bin/env python3
"""guest_run.py —— Hurd guest 一次一发探针(pty 喂密码 + 硬杀顶)

用法: guest_run.py '远端命令' [deadline秒,默认45]
       guest_run.py --put 本地件... :远端路径     # scp 上传
       guest_run.py --get 远端路径 本地件 [deadline秒]   # scp 下载
旋钮: HURD_GUEST_PW(口令,必设——仓内零凭据) /
      HURD_GUEST_PORT(宿主转口,默认 2222;对照 VM 用 2223)
判词:
  ① waitpid 前必硬杀顶(os.kill(pid,9))——远端挂起 = 本地永等;读 pty 必先
     select(远端静默挂住时裸 os.read 不返回,deadline 形同虚设)
  ② python 必须 -u / flush(缓冲 = 日志空,假读数)
  ③ 口令不内置——必经 HURD_GUEST_PW 环境变量注入(未设即拒跑)
"""
import os, pty, select, sys, time

PORT = os.environ.get("HURD_GUEST_PORT", "2222")
PW = os.environ.get("HURD_GUEST_PW", "")
HOST = "root@127.0.0.1"
SSHOPTS = ["-o", "StrictHostKeyChecking=no", "-o", "UserKnownHostsFile=/dev/null"]


def feed(prog, args, deadline=45):
    """跑一个 ssh/scp 子进程,喂密码,deadline 硬杀,回全量输出。"""
    pid, fd = pty.fork()
    if pid == 0:
        os.execvp(prog, [prog] + args)
        os._exit(1)
    buf = b""
    sent = False
    t0 = time.time()
    while time.time() < t0 + deadline:
        # 远端静默挂住时 os.read 一直阻塞,deadline 永远轮不到——先 select
        # 再读,空转也计时
        if not select.select([fd], [], [], 1.0)[0]:
            continue
        try:
            data = os.read(fd, 4096)
        except OSError:
            break
        if not data:
            break
        buf += data
        if not sent and b"assword" in buf:
            os.write(fd, PW.encode() + b"\n")
            sent = True
    try:
        os.kill(pid, 9)      # 硬杀顶:远端挂起时不等
        os.waitpid(pid, 0)
    except (ProcessLookupError, ChildProcessError):
        pass
    return buf.decode(errors="replace")


def main():
    if not PW:
        sys.exit("HURD_GUEST_PW 未设——口令必经环境变量注入(仓内零凭据律)")
    args = sys.argv[1:]
    if not args:
        print(__doc__)
        sys.exit(2)
    # 末位纯数字 = deadline(可选);其余按文档形解析(旧码错取 argv[1] 当命令,已勘)
    if args[-1].isdigit():
        deadline, args = int(args[-1]), args[:-1]
    else:
        deadline = 45
    if args[0] == "--put":
        files, remote = args[1:-1], args[-1].lstrip(":")
        print(feed("/usr/bin/scp", ["-P", PORT] + SSHOPTS + files + [f"{HOST}:{remote}"]))
    elif args[0] == "--get":
        remote, local = args[1], args[2]
        print(feed("/usr/bin/scp", ["-P", PORT] + SSHOPTS + [f"{HOST}:{remote}", local], deadline))
    else:
        print(feed("/usr/bin/ssh", ["-p", PORT] + SSHOPTS + [HOST, args[0]], deadline))


if __name__ == "__main__":
    main()
