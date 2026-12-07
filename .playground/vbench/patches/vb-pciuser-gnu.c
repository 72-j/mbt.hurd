/*-
 * Copyright (c) 2014 Antti Kantee.  All Rights Reserved.
 * Copyright (c) 2015 Robert Millan
 * Copyright (c) 2009,2010 Zheng Da
 * Copyright (c) 2019 Damien Zammit
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS
 * OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

/*-
 * intrthread() is based on code from intloop() function, obtained
 * from the Debian version of the Hurd (in libddekit/interrupt.c),
 * which is written by Zheng Da and is licensed under the same terms
 * as the rest of this file. Public statement available at:
 * 
 *  https://www.freelists.org/post/rumpkernel-users/licensing-of-intloop-in-libddekitinterruptc,1
 *  https://lists.gnu.org/archive/html/bug-hurd/2015-11/msg00021.html
 *  https://lists.debian.org/debian-hurd/2015/11/msg00021.html
 */

#define _GNU_SOURCE 1

#include <sys/types.h>
#include <sys/mman.h>
#include <sys/queue.h>
#include <sys/io.h>

#include <assert.h>
#include <stdarg.h>
#include <err.h>
#include <execinfo.h>
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include <rump/rumpuser_component.h>

#include <hurd.h>

#include <pciaccess.h>

#include "pci_user.h"
#include <device/notify.h>
#include <device/device.h>
#include "gnumach_U.h"
#include <hurd/irqhelp.h>
#include <mach/vm_param.h>
#include <mach.h>

#define PCI_COMMAND		0x04
#define PCI_COMMAND_INT_DISABLE	0x400

#if 0
#define MACH_PRINT(x)		mach_print(x)
#else
#define MACH_PRINT(x)
#endif

/* generic mutex for avoiding irq collisions */
static pthread_mutex_t genericmtx = PTHREAD_MUTEX_INITIALIZER;

/* number of pci devices */
static int numdevs = -1;

mach_port_t master_host;

#define PCI_CFG1_START 0xcf8
#define PCI_CFG1_END   0xcff

static void err_backtrace(int eval, const char *fmt, ...)
{
	static const size_t size = 128;
	static const int skip = 1;
	void *buffer[size];
	int nptrs;

	nptrs = backtrace(buffer, size);

	if (nptrs > skip) {
		backtrace_symbols_fd(&buffer[skip], nptrs - skip, STDERR_FILENO);
		fflush(stderr);
	}

	va_list ap;
	va_start(ap, fmt);
	verr(eval, fmt, ap);
	va_end(ap);
}

/* DMA 区底账(楔点9 续刀二,2026-12-06):dmalloc 落账,
 * virt_to_mach 扫描直译——单槽账雷自排(piixide DMA 表分配
 * 同走 dmalloc,第二次落账覆写单槽→OOR 喂 0 卡等)。
 * 槽制编译门(用户四钉二):多槽=功能修复正形(缺省);
 * VB_DMA_SINGLE_SLOT=单槽回退+满账诊断印(调试手段并存,
 * 满账印=覆写实锚取证) */
#ifdef VB_DMA_SINGLE_SLOT
#define VB_DMA_SLOTS 1
#else
#define VB_DMA_SLOTS 8
#endif
static vm_address_t dma_va_tab[VB_DMA_SLOTS];
static rpc_phys_addr_t dma_pa_tab[VB_DMA_SLOTS];
static size_t dma_size_tab[VB_DMA_SLOTS];
static int dma_next_slot;

/* build#13 (楔点11 竞态盾):页翻译缓存——L2 RPC 每页一次 */
#define V2M_CACHE_SLOTS 64
static vm_address_t c_va[V2M_CACHE_SLOTS];
static unsigned long long c_pa[V2M_CACHE_SLOTS];
static int c_next;

int
rumpcomp_pci_iospace_init(void)
{
	/* Avoid giving ioperm to the PCI cfg registers
	 * since GNU/Hurd controls these
	 */

	/* 0-0xcf7 */
	if (ioperm(0, PCI_CFG1_START, 1))
		return rumpuser_component_errtrans(errno);
	/* 0xd00-0xffff */
	if (ioperm(PCI_CFG1_END+1, 0x10000 - (PCI_CFG1_END+1), 1))
		return rumpuser_component_errtrans(errno);

	return 0;
}

#define NUMDEVS	32
static struct pci_device *pci_devices[NUMDEVS];

static void
pci_userspace_init(void)
{
	kern_return_t ret;
	/* FIXME: add a hook to make rump call this, once and only once */
	static int is_init = 0;
	if (is_init)
		return;

	printf("VBP-1-INIT-ENTER\n");
	MACH_PRINT("pci_userspace_init\n");

	if (get_privileged_ports (&master_host, NULL))
		err(1, "get_privileged_ports");
	printf("VBP-2-PRIVPORTS\n");

	printf("VBP-3-PRE-IRQHELP\n");
	irqhelp_init();
	printf("VBP-4-PRE-PCISYSINIT\n");
	pci_system_init ();
	printf("VBP-5-PCISYSINIT-OK\n");

	struct pci_device_iterator *dev_iter;
	struct pci_device *pci_dev;
	dev_iter = pci_slot_match_iterator_create (NULL);
	int i = 0;
	while (((pci_dev = pci_device_next (dev_iter)) != NULL)
			&& (i < NUMDEVS)) {
		pci_device_probe(pci_dev);
		pci_devices[i++] = pci_dev;
	}
	numdevs = i;
	is_init = 1;
}

void *
rumpcomp_pci_map(unsigned long addr, unsigned long len)
{
	void *ret = NULL;
	int residx;
	int i;
	uintptr_t address = (uintptr_t)addr;

	pci_userspace_init();

	/*
	 * We search the pciaccess memory structure for the address
	 */
	for (i = 0; i < numdevs; i++) {
		for (residx = 0; residx < 6; residx++) {
			if (pci_devices[i]->regions[residx].size == 0)
				continue;
			if ((uintptr_t)pci_devices[i]->regions[residx].base_addr == address)
				goto found;
		}
	}
	return NULL;

found:

	pci_device_map_range(pci_devices[i], addr, len, 1, &ret);
	pci_devices[i]->regions[residx].memory = ret;
	return ret;
}

void
rumpcomp_pci_unmap(uintptr_t bus_handle, uintptr_t size)
{
	int residx;
	int i;

	/*
	 * We search the pciaccess memory structure for the address
	 */
	for (i = 0; i < numdevs; i++) {
		for (residx = 0; residx < 6; residx++) {
			if (pci_devices[i]->regions[residx].size != size)
				continue;
			if ((uintptr_t)pci_devices[i]->regions[residx].memory == bus_handle)
				goto found;
		}
	}
	return;

found:
	pci_device_unmap_range(pci_devices[i], (void *)bus_handle, (pciaddr_t)size);
	pci_devices[i]->regions[residx].memory = NULL;
}

int
rumpcomp_pci_confread(unsigned bus, unsigned dev, unsigned fun,
	int reg, unsigned int *rv)
{
	static int cr_first = 1;
	int i;
	*rv = 0xffffffff;
	if (cr_first) { printf("VBP-0-FIRST-CONFREAD %x:%x.%x reg=%x\n", bus, dev, fun, reg); cr_first = 0; }
	pci_userspace_init();


	for (i = 0; i < numdevs; i++) {
		if ((pci_devices[i]->bus == bus) &&
		    (pci_devices[i]->dev == dev) &&
		    (pci_devices[i]->func == fun)) {
			goto found;

		}
	}
	return 1;

found:
	pci_device_cfg_read_u32(pci_devices[i], rv, reg);
	return 0;
}

int
rumpcomp_pci_confwrite(unsigned bus, unsigned dev, unsigned fun,
	int reg, unsigned int v)
{
	int i;

	printf("VBD-CFG-W %x:%x.%x reg=%x val=%x\n", bus, dev, fun, reg, v);
	fflush(stdout);
	pci_userspace_init();

	for (i = 0; i < numdevs; i++) {
		if ((pci_devices[i]->bus == bus) &&
		    (pci_devices[i]->dev == dev) &&
		    (pci_devices[i]->func == fun)) {
			goto found;
		}
	}
	return 1;

found:
	pci_device_cfg_write_u32(pci_devices[i], v, reg);
	return 0;
}

struct wrapped {
	int (*raw_handler)(void *);
	void *raw_data;
};

static void
wrapped_handler(void *arg)
{
	struct wrapped *w = (struct wrapped *)arg;

	printf("VBD-IRQ-HANDLER\n");
	fflush(stdout);
	rumpuser_component_schedule(NULL);
	w->raw_handler(w->raw_data);
	rumpuser_component_unschedule();

}

/* enough to peek at gsi */
struct irq {
	void (*handler)(void *);
	void *context;
	int gsi;
};

/* this is a multifunction data structure! */
struct irq_multi {
	unsigned magic_cookie;
	unsigned bus;
	unsigned dev;
	unsigned fun;

	struct wrapped w;
	int intrline;
	struct irq *irqhelp;
	sem_t sema;

	LIST_ENTRY(irq_multi) entries;
};
static LIST_HEAD(, irq_multi) irqs = LIST_HEAD_INITIALIZER(&irqs);

static void *
intrthread(void *arg)
{
	struct irq_multi *irq = arg;

	printf("VBD-IRQ-THREAD-ENTER\n");
	fflush(stdout);

	rumpuser_component_kthread();
	printf("VBD-IRQ-KTHREAD-OK\n");
	fflush(stdout);

	sem_post(&irq->sema);
	printf("VBD-IRQ-POSTED\n");
	fflush(stdout);
	irqhelp_server_loop(irq->irqhelp);

	printf("VBD-IRQ-LOOP-EXIT\n");
	fflush(stdout);
	rumpuser_component_kthread_release();
	return NULL;
}

int
rumpcomp_pci_irq_map(unsigned bus, unsigned dev, unsigned fun,
	int intrline, unsigned cookie)
{
	struct irq_multi *irq;
	/* build#12 (楔点11 诊断):map 入口印 */
	printf("VBD-IRQ-MAP-CALL b=%d d=%d f=%d line=%d cookie=%d\n",
	       bus, dev, fun, intrline, cookie);
	fflush(stdout);
	irq = malloc(sizeof(*irq));
	if (irq == NULL)
		return ENOENT;

	irq->magic_cookie = cookie;
	irq->bus = bus;
	irq->dev = dev;
	irq->fun = fun;
	irq->intrline = intrline;

	pthread_mutex_lock(&genericmtx);
	LIST_INSERT_HEAD(&irqs, irq, entries);
	pthread_mutex_unlock(&genericmtx);

	return 0;
}

void *
rumpcomp_pci_irq_establish(unsigned cookie, int (*handler)(void *), void *data)
{
	struct irq_multi *irq;
	void *cookie2;	
	pthread_t pt;

	cookie2 = rumpuser_component_unschedule();

	printf("VBD-IRQ-EST cookie=%d\n", cookie);
	fflush(stdout);

	pthread_mutex_lock(&genericmtx);
	LIST_FOREACH(irq, &irqs, entries) {
		if (irq->magic_cookie == cookie)
			break;
	}
	pthread_mutex_unlock(&genericmtx);
	if (!irq) {
		printf("VBD-IRQ-NOMATCH cookie=%d\n", cookie);
		fflush(stdout);
		rumpuser_component_schedule(cookie2);
		return NULL;
	}
	printf("VBD-IRQ-MATCH line=%d\n", irq->intrline);
	fflush(stdout);

	irq->w.raw_handler = handler;
	irq->w.raw_data = data;

	/* We can do better by trying acpi, but with fallback */
	irq->irqhelp = irqhelp_install_interrupt_handler(-1, irq->bus, irq->dev, irq->fun, wrapped_handler, &irq->w);
	printf("VBD-IRQ-INSTALL1 %p\n", irq->irqhelp);
	fflush(stdout);
	if (irq->irqhelp) {
		irq->intrline = irq->irqhelp->gsi;
	} else {
		MACH_PRINT("acpi_get_pci_irq failed, continue with intrline\n");
		irq->irqhelp = irqhelp_install_interrupt_handler(irq->intrline, -1, -1, -1, wrapped_handler, &irq->w);
		printf("VBD-IRQ-INSTALL2 %p\n", irq->irqhelp);
		fflush(stdout);
		if (!irq->irqhelp) {
			MACH_PRINT("irqhelp failed to register handler\n");
			free(irq);
			rumpuser_component_schedule(cookie2);
			return NULL;
		}
	}

	sem_init(&irq->sema, 0, 0);

	if (pthread_create(&pt, NULL, intrthread, irq) != 0) {
		printf("VBD-IRQ-TCREATE-FAIL\n");
		fflush(stdout);
		irqhelp_remove_interrupt_handler(irq->irqhelp);
		free(irq);
		rumpuser_component_schedule(cookie2);
		return NULL;
	}
	printf("VBD-IRQ-TCREATE-OK\n");
	fflush(stdout);

	sem_wait(&irq->sema);

	printf("VBD-IRQ-READY\n");
	fflush(stdout);

	rumpuser_component_schedule(cookie2);
	return irq;
}

/*
 * Allocate physically contiguous memory.  We could be slightly more
 * efficient here and implement an allocator on top of the
 * hugepages to ensure that they get used more efficiently.  TODO4u
 */
int
rumpcomp_pci_dmalloc(size_t size, size_t align,
	unsigned long long *pap, unsigned long *vap)
{
	vm_address_t vma = 0;
	rpc_phys_addr_t phys = 0;

	/* DMA 区底账(楔点9 续刀):virt_to_mach 算术直译用(文件域在顶) */

	pci_userspace_init();

	if (align > PAGE_SIZE) {
		// TODO: support larger alignment in kernel
		fprintf(stderr,"warning: dmalloc(%ld) requested with %lx alignment, bumping up size\n", (long) size, (long) align);
		fflush(stderr);
		size += align;
	}

	{
		/* vbench 印(楔点9·甲路,2026-12-06;核编雷自排:初稿
		 * ret 未声明[变量在邻函数]+MACH_PRINT 现役 #if 0 全
		 * 静默)——kr 接值+printf 直落 console(VBP 族同法)。
		 * kret 解码 = KERN_INVALID_ADDRESS(1)/KERN_NO_SPACE(3)/
		 * KERN_INVALID_ARGUMENT(4)/KERN_FAILURE(5)...;
		 * master_host=0 = 端口时序面直判 */
		kern_return_t kr;
		/* build#12 (楔点11 诊断):dRPC CALL 前印 */
		printf("DMALLOC-CALL size=%zu mh=0x%x\n", size, (unsigned) master_host);
		fflush(stdout);
		kr = vm_allocate_contiguous (master_host, mach_task_self(),
			    &vma, &phys, size, 0, 0x100000000, PAGE_SIZE);
		if (kr) {
			char vbb[96];
			snprintf (vbb, sizeof vbb,
				  "VBD-DMA-FAIL mh=0x%x kret=%d size=%zu\n",
				  (unsigned) master_host, (int) kr, size);
			printf("%s", vbb);
			fflush(stdout);
			return 1;
		}
	}

	if (align > PAGE_SIZE) {
		vma = (vma + align-1) & ~(align-1);
		phys = (phys + align-1) & ~(align-1);
	}

	*vap = (unsigned long)(vma);
	*pap = (unsigned long long)(phys);

	assert(*pap);

	/* 落账(楔点9 续刀二):环形多槽,rump virtio 环内存全住
	 * dmalloc 段,段内 pap + (va - vma) 精确直译。分配笔数少
	 * (每靴 2-3 笔),逐笔全印 = 直证判据(用户四钉一:槽内容
	 * 在场可见,覆写/不覆写读数自明) */
	{
		int slot = dma_next_slot;
		if (dma_size_tab[slot] != 0)
			printf("VBD-DMA-SLOT-FULL slot=%d old-va=0x%lx "
			       "old-size=%zu\n",
			       slot, (unsigned long) dma_va_tab[slot],
			       dma_size_tab[slot]);
		dma_va_tab[slot] = vma;
		dma_pa_tab[slot] = phys;
		dma_size_tab[slot] = size;
		printf("VBD-DMA-OK pap=0x%llx size=%zu slot=%d "
		       "va=0x%lx\n",
		       (unsigned long long) phys, size, slot,
		       (unsigned long) vma);
		fflush(stdout);
		dma_next_slot = (slot + 1) % VB_DMA_SLOTS;
	}

	return 0;
}

void
rumpcomp_pci_dmafree(unsigned long vap, size_t size)
{
	void *v = (void *) vap;
	int i;

	/* 摘槽(楔点9 续刀二):防同址重配误译 */
	for (i = 0; i < VB_DMA_SLOTS; i++) {
		if (dma_size_tab[i] != 0 && dma_va_tab[i] == (vm_address_t) vap)
			dma_size_tab[i] = 0;
	}

	munmap(v, size);
}

/*
 * "maps" dma memory into virtual address space.  For now, we just
 * rely on it already being mapped.  This means that support for
 * >1 segs is not supported.  We could call mremap() ...
 */
int
rumpcomp_pci_dmamem_map(struct rumpcomp_pci_dmaseg *dss, size_t nseg,
	size_t totlen, void **vap)
{
	if (nseg > 1) {
		MACH_PRINT("dmamem_map for >1 seg currently not supported\n");
		return ENOTSUP;
	}

	*vap = (void *)dss[0].ds_vacookie;
	return 0;
}

/*
 * Finds the physical address for the given virtual address.
 */
unsigned long long
rumpcomp_pci_virt_to_mach(void *virt)
{
	unsigned long long v2m_ret;
	int v2m_layer = 0;
	uintptr_t page = (uintptr_t) virt & ~(PAGE_SIZE - 1);

	/* 层1(楔点9 续刀二):账本扫描——dmalloc 段算术直译,精确零开销 */
	{
		int i;
		for (i = 0; i < VB_DMA_SLOTS; i++) {
			if (dma_size_tab[i] != 0
			    && (uintptr_t) virt >= dma_va_tab[i]
			    && (uintptr_t) virt < dma_va_tab[i] + dma_size_tab[i]) {
				v2m_ret = (unsigned long long) dma_pa_tab[i]
				    + ((uintptr_t) virt - dma_va_tab[i]);
				v2m_layer = 1;
				goto out;
			}
		}
	}

	/* 层1.5(build#13,楔点11 竞态盾):页翻译缓存——每页一次 L2 RPC,
	 * 重复翻译全走缓存(vq 环 VA 被反复翻译=RPC 暴露面 10×;
	 * rumpdisk 全 wired 无换页,页帧稳定=缓存语义安全) */
	{
		int i;
		for (i = 0; i < V2M_CACHE_SLOTS; i++) {
			if (c_va[i] == (vm_address_t) page && c_pa[i] != 0) {
				v2m_ret = c_pa[i] + ((uintptr_t) virt & (PAGE_SIZE - 1));
				v2m_layer = 4;
				goto out;
			}
		}
	}

	/* 层2(楔点9 续刀三,2026-12-06):vm_pages_phys RPC 正体
	 * (recon guest-exact 形)——常规内核堆 VA 也合法前来
	 * (0x103000=rump 早期 arena 实锚),dmalloc 段账罩不住,
	 * 三源齐(defs:204+vm_user.c 内核面+libmachuser 桩在册),
	 * K-L 三源缺墙当场拆墙 */
	{
		unsigned long long phys = 0, *pages = &phys;
		mach_msg_type_number_t count = 1;
		vm_address_t vaddr = (vm_address_t) virt;
		/* build#12 (楔点11 诊断):RPC CALL 前印(茗篇 §四44a:
		 * 归返后印只证归返,CALL 前印定名阻塞调用+其参数) */
		printf("V2M-L2-CALL vaddr=%p\n", vaddr);
		fflush(stdout);
		kern_return_t kr = vm_pages_phys (master_host, mach_task_self(),
			    vaddr & ~(PAGE_SIZE - 1), PAGE_SIZE, &pages, &count);
		if (kr == KERN_SUCCESS) {
			if (pages != &phys) {
				if (count > 0)
					phys = pages[0];
				vm_deallocate (mach_task_self(),
					       (vm_address_t) pages,
					       count * sizeof(*pages));
			}
			if (phys != 0) {
				/* build#13:翻译成功落缓存(页粒度) */
				c_va[c_next] = (vm_address_t) page;
				c_pa[c_next] = phys & ~(unsigned long long)(PAGE_SIZE - 1);
				c_next = (c_next + 1) % V2M_CACHE_SLOTS;
				v2m_ret = phys + (vaddr & (PAGE_SIZE - 1));
				v2m_layer = 2;
				goto out;
			}
		} else {
			printf("VBD-V2M-FAIL kr=%d virt=%p\n", (int) kr, virt);
			fflush(stdout);
		}
	}

	printf("VBP-SENTINEL-OOR virt=%p slot=%d\n", virt, dma_next_slot);
	{
		/* 账本全槽 dump(用户四钉一:OOR 判定点的直接证据) */
		int i;
		for (i = 0; i < VB_DMA_SLOTS; i++)
			printf("VBD-LEDGER slot=%d va=0x%lx size=%zu\n",
			       i, (unsigned long) dma_va_tab[i],
			       dma_size_tab[i]);
	}
	fflush(stdout);
	return 0;

out:
	/* 逐调印(S2 楔面地图,楔点9 续刀四):调次=数十级非洪水,
	 * 翻译序列+层号+停点自明 */
	printf("VBD-V2M virt=%p -> pa=0x%llx (L%d)\n",
	       virt, v2m_ret, v2m_layer);
	fflush(stdout);
	return v2m_ret;
}
