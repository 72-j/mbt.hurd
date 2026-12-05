/*	vb-stub.c —— vbench 兼容桩(guest rump 集缺 seltrue 族;上游镜像
 *	构建环境有更全 rump 集。盘设备无人 kqueue,两桩语义安全,2026-12-05)
 *	依据:sys/conf.h:170 `#define nokqfilter seltrue_kqfilter`;
 *	ld.o 未定义符 = seltrue / seltrue_kqfilter(nm 实测)
 */
#include <sys/types.h>
#include <errno.h>

struct knote;				/* 仅指针参,前向声明足矣 */

int
seltrue(dev_t dev, int rw, void *p)
{
	/* 旧式 select 语义:恒就绪 */
	return 1;
}

int
seltrue_kqfilter(dev_t dev, struct knote *kn)
{
	/* 无 kqueue 支持的设备:拒绝注册 */
	return EINVAL;
}

/* paravirt_membar_sync:PV 虚化内存栏;真同步原语,不可空操作 */
void
paravirt_membar_sync(void)
{
	__sync_synchronize();
}

/* pmap_pv_remove(paddr_t):x86 pv 跟踪清点——mach 侧无对应消费方,
 * 空操作(签名 = sys/arch/x86/include/pmap.h:110;语义判词在卷) */
void
pmap_pv_remove(unsigned pa)	/* paddr_t(guest 侧无 NetBSD 头;i386 = 32 位物理地址) */
{
}

/* pmap_pv 族余员(pmap.h:全族 decl;同一语义判词——mach 侧无 pv 消费方) */
int
pmap_pv_clear_attrs(unsigned pa, unsigned attrs)
{
	return 0;
}

void
pmap_pv_init(void)
{
}

void
pmap_pv_track(unsigned pa, unsigned size)	/* psize_t = u32(i386) */
{
}

void
pmap_pv_untrack(unsigned pa, unsigned size)
{
}
