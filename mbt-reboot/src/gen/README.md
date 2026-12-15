# gen/ —— miggen 发射桩(const §9 产物安放律;纯生成器输出)

本目录 byte-exact 件,禁手改禁加工(生成头注等)——手改即破
REGEN≡DISK 罐对拍;账在此,件不改。

## 件面(消费子集:user 面)

- procwireUser.c + procwire_U.h —— proc_getprivports@24004
  (skip×4 对齐序;wire 对真基 proc subsystem 24000)
- machwireUser.c + machwire_U.h —— host_reboot@2635
  (skip×35 对齐序;wire 对真基 mach_host subsystem 2600;真 libmachuser
  桩 0xa4b 实证定谳——defs 版次差一位以真库为基)

## 再生令(dev 侧;miggen 出口)

    cd moonbit-hurd/.workspace/miggen
    moon run emit_run --target native -- <miggen>/../tools/migforge/defs/procwire.defs <abs>/mbt-reboot/src/gen
    moon run emit_run --target native -- <miggen>/../tools/migforge/defs/machwire.defs <abs>/mbt-reboot/src/gen

## 判据(三方闭环)

- miggen 罐面:47/47 全绿(REGEN-DISK byte-exact;golden_*=b 机
  真 mig 参照件直转)
- md5:gen/ 件 ≡ emit_run 输出 ≡ b 机 mig 参照件(/tmp/migref_*)
  实测(2635 版):procwireUser.c=d793756e procwire_U.h=82cfac37
  machwireUser.c/machwire_U.h=重锻后新值(见上方 md5sum)
- 链接面:__proc_getprivports/__host_reboot 强符号与 libhurduser/
  libmachuser 撞——归档手术(ar d 摘库成员)候链接勘定
