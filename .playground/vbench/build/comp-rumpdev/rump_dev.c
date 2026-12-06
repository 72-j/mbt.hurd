/*	$NetBSD: rump_dev.c,v 1.29 2023/04/23 07:03:30 riastradh Exp $	*/
/*	vb-rumpdev overlay —— VBRD 十印(S2.5 K-L 主攻第一刀,2026-12-06)
 *
 *	判词头:楔窗 = DEV faction 内 :77 rump_mainbus_attach(纯表注册,
 *	不可能楔)→ :78 config_rootfound("mainbus")(= pci 枚举真身,
 *	7.58 印出生地)→ :81 rump_component_init(DEV_AFTERMAINBUS)
 *	(mach RPC 面候选)→ :83 config_finalize(VBCF-ENTRY=0 = 从未达)。
 *	十印三段一分:VBRD-1..4(faction 前/中段)/5-6(attach 表注册后
 *	/枚举前)/7(枚举返回后)/8(AFTERMAINBUS 后)/9-10(finalize 进/出)
 *	——一靴读遗言序列,楔段=最后一印与第一缺印之间。
 *	依据:rump_dev.c @ rump pin 9bb4f1d9(RCSID v1.29 2023-04-23,
 *	与 guest librump vintage 面 same-form);stderr 直出通道 = irqhelp
 *	log_error 活体实证(K-J);编译形 = compile-virtio.sh FLAGS 真源。
 */

/*
 * Copyright (c) 2009 Antti Kantee.  All Rights Reserved.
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

#include <sys/cdefs.h>
__KERNEL_RCSID(0, "$NetBSD: rump_dev.c,v 1.29 2023/04/23 07:03:30 riastradh Exp $");

#include <sys/param.h>
#include <sys/device.h>
#include <sys/kernel.h> /* getticks(9) 窗时戳:hz=100=10ms 粒(K-L 用户令补窗) */

#include <rump-sys/kern.h>
#include <rump-sys/dev.h>

int rumpdev_do_sys_sync_stub(struct lwp *);
int
rumpdev_do_sys_sync_stub(struct lwp *l)
{
	return 0;
}
__weak_alias(do_sys_sync,rumpdev_do_sys_sync_stub);

int rumpdev_vfs_syncwait_stub(void);
int
rumpdev_vfs_syncwait_stub(void)
{
	return 0;
}
__weak_alias(vfs_syncwait,rumpdev_vfs_syncwait_stub);

const char *rootspec = "rump0a"; /* usually comes from config */

RUMP_COMPONENT(RUMP__FACTION_DEV)
{
	extern int cold;
	device_t mbdev;

	pmf_init();

	KERNEL_LOCK(1, curlwp);
	printf("VBRD-1-LOCK\n @%lu\n", (unsigned long)getticks());

	rump_mainbus_init();
	printf("VBRD-2-MBINIT\n @%lu\n", (unsigned long)getticks());

	rump_component_init(RUMP_COMPONENT_DEV);
	printf("VBRD-3-DEVCOMP\n @%lu\n", (unsigned long)getticks());

	rump_pdev_finalize();
	printf("VBRD-4-PDEV\n @%lu\n", (unsigned long)getticks());

	cold = 0;

	/*
	 * XXX: does the "if" make any sense?  What if someone wants
	 * to dynamically load a driver later on?
	 */
	if (rump_component_count(RUMP_COMPONENT_DEV) > 0
	    || rump_component_count(RUMP_COMPONENT_DEV_AFTERMAINBUS) > 0) {
		rump_mainbus_attach();
		printf("VBRD-5-MBATT-OK\n @%lu\n", (unsigned long)getticks());
		printf("VBRD-6-ROOTF\n @%lu\n", (unsigned long)getticks());
		mbdev = config_rootfound("mainbus", NULL);
		if (mbdev == NULL)
			panic("no mainbus");
		printf("VBRD-7-ROOT-OK\n @%lu\n", (unsigned long)getticks());

		rump_component_init(RUMP_COMPONENT_DEV_AFTERMAINBUS);
		printf("VBRD-8-AMCOMP-OK\n @%lu\n", (unsigned long)getticks());
	}
	printf("VBRD-9-FIN\n @%lu\n", (unsigned long)getticks());
	config_finalize();
	printf("VBRD-10-FIN-OK\n @%lu\n", (unsigned long)getticks());

	KERNEL_UNLOCK_LAST(curlwp);

	/* if there is a vfs, perform activity deferred until mountroot */
	if (rump_component_count(RUMP__FACTION_VFS)) {
		config_create_mountrootthreads();
		yield();
	}
}

void
cpu_rootconf(void)
{

	panic("%s: unimplemented", __func__);
}

void
cpu_bootconf(void)
{
}

void
device_register(device_t dev, void *v)
{

	/* nada */
}

void
device_register_post_config(device_t dev, void *v)
{

	/* nada */
}
