#!/bin/sh
# strip-stamps.sh —— 楔靴捕获日志剥戳器(律 7 扩条实件,2026-12-06)
# 用法: strip-stamps.sh <stamped-log>  → 剥 [HOST +t] 戳+NUL 到 stdout
# 背景:[HOST +NNN.NNN] 捕获戳逐字节一枚,原文被戳串分隔,多字节
# grep 恒空 = 假无读数;检索前必剥(手册律 7 扩条)。
# 在 37 宿主用法: /tmp 路径候打捞改指此仓内件。
sed "s/\[HOST +[0-9.]*\] //g" "$1" | tr -d "\000"
