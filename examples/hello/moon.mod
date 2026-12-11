// hello —— 枫林域首个 MoonBit 实机件
// 史:2026-12-04 GNU/Hurd 真机首通(moonc i686-pc-gnu → guest gcc
//     -static → 打印 hi,exit=0);本件 = 里程碑重建入仓
//     (2026-12-11,原探针件测毕即删,按 tallies 命令行实录反推重建)。
// 跑法:仓根 BUILDING.md;一键 = scripts/moonbit_hurd_deploy.sh
//     <本目录>(宿主 moonc → runtime archive → guest 静态链接 → 真机跑)。
// 嵌套模块声明:examples/hello 自持 moon.mod(重建原链 -pkg hello/src),
// 不入根模块构建图——从本目录跑 moon 命令。
name = "hello"

version = "0.1.0"

license = "Apache-2.0"

description = "MoonBit on GNU/Hurd 首件:i686-pc-gnu 交叉链 hello(真机首通件重建)"
