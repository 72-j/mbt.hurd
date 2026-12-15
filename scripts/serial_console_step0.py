#!/usr/bin/env python3
"""serial_console_step0.py —— step0 判读驱动 v2(b 机跑;console login> 形)

用法: python3 serial_console_step0.py [serial口=4390]
背景: 此盘 rd141 探针内核 AHCI IRQ 印刷刷屏(rd141: 行)——读数一律滤行;
      console 登录形 = "login>" 提示符(Hurd console login 非 getty 形)。
流程: 候 login> → login root → Password(hurd64) → marker 核 →
      /root/mb-hurd-step0 → STEP0 verdict。
判据: 见 MOONBIT-STEP0-HELLO-X86_64 且 STEP0-RC=0 → PASS
"""
import socket
import sys
import time

PORT = int(sys.argv[1]) if len(sys.argv) > 1 else 4390
NOISE = b"rd141:"
MARK = "STEP0-MARK-OK"


def drain(sock, seconds):
    sock.settimeout(0.5)
    buf = b""
    end = time.time() + seconds
    while time.time() < end:
        try:
            data = sock.recv(65536)
            if not data:
                break
            buf += data
        except (socket.timeout, OSError):
            pass
    return buf


def clean(buf):
    keep = []
    for line in buf.replace(b"\r", b"").split(b"\n"):
        t = line.strip()
        if t and not t.startswith(NOISE):
            keep.append(t)
    return b" | ".join(keep).decode(errors="replace")


def send(sock, data, seconds):
    sock.sendall(data)
    return drain(sock, seconds)


def main():
    sock = socket.create_connection(("127.0.0.1", PORT))
    logged = False
    for attempt in range(3):
        sock.sendall(b"\n")
        seen = drain(sock, 6)
        if b"login>" not in seen:
            print(f"[attempt {attempt}] login> 未现,候 15s")
            drain(sock, 15)
            continue
        sock.sendall(b"login root\n")
        seen = drain(sock, 5)
        sock.sendall(b"hurd64\n")
        seen = drain(sock, 6)
        sock.sendall(("echo " + MARK + "\n").encode())
        seen = drain(sock, 5)
        cl = clean(seen)
        print(f"[attempt {attempt}] post-login: {cl[-500:]}")
        if MARK in cl:
            logged = True
            break
    if not logged:
        print("VERDICT: LOGIN-FAIL")
        return 2
    sock.sendall(b"/root/mb-hurd-step0; echo STEP0-RC=$?\n")
    run_out = clean(drain(sock, 15))
    print("RUN:", run_out[-900:])
    verdict = "PASS" if (
        "MOONBIT-STEP0-HELLO-X86_64" in run_out and "STEP0-RC=0" in run_out
    ) else "FAIL"
    print("STEP0:", verdict)
    return 0 if verdict == "PASS" else 1


if __name__ == "__main__":
    sys.exit(main())
