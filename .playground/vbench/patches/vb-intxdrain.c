/*	vb-intxdrain.c —— config_interrupts 排水线程补生(S2 楔案拍丁,
 *	2026-12-06)
 *
 *	根因:NetBSD 的 config_create_interruptthreads() 是 main() 专属
 *	调用;rump 侧无 main = 全 rump 树零调用 = "configintr" 排水
 *	kthread 从未出生。任何 config_interrupts 注册(ld 的 dkwedge
 *	钩 = rumpdisk 生涯首位注册者)→ config_pending 增计 → 永无人
 *	排 → config_finalize preamble 等待环死转 = vbench 靴楔。
 *
 *	本组件 = RUMP_COMPONENT_DEV 相补生排水线程(常驻服务,注册
 *	时序无关;config_finalize 迭代前即位即排)。
 *
 *	依据:sys/kern/subr_autoconf.c config_create_interruptthreads
 *	(kthread_create(PRI_NONE,0,NULL,config_interrupts_thread,NULL,
 *	NULL,"configintr"));guest librump 同符号在册(nm 实测),调用
 *	缺位 = rump 侧结构性,非 vintage 差。
 */
#include <sys/cdefs.h>
#include <rump-sys/kern.h>

void config_create_interruptthreads(void);

RUMP_COMPONENT(RUMP_COMPONENT_DEV)
{

	config_create_interruptthreads();
}
