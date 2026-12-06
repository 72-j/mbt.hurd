/*	$NetBSD: ld_at_virtio.c,v 1.5 2022/03/31 19:30:18 pgoyette Exp $	*/

/*
 * Copyright (c) 2010 Antti Kantee.  All Rights Reserved.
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
__KERNEL_RCSID(0, "$NetBSD: ld_at_virtio.c,v 1.5 2022/03/31 19:30:18 pgoyette Exp $");

#include <sys/param.h>
#include <sys/conf.h>
#include <sys/device.h>
#include <sys/bus.h>
#include <sys/stat.h>
#include <sys/disklabel.h>

#include <rump-sys/kern.h>
#include <rump-sys/vfs.h>
#include <sys/kauth.h>

#include "ioconf.c"

/* vbench 补丁:bmaj/cmaj 原在 RUMP_COMPONENT_DEV 局部,POSTINIT(:79)同用——提升文件域(上游作用域疏漏,2026-12-05) */
static devmajor_t bmaj = -1, cmaj = -1;

RUMP_COMPONENT(RUMP_COMPONENT_DEV)
{
	extern const struct bdevsw ld_bdevsw;
	extern const struct cdevsw ld_cdevsw;

	int error;

	aprint_error("vbench: ld pre-devsw\n");
	if ((error = devsw_attach("ld", &ld_bdevsw, &bmaj,
	    &ld_cdevsw, &cmaj)) != 0)
		panic("cannot attach ld: %d", error);
	aprint_error("vbench: ld post-devsw bmaj=%d cmaj=%d\n", bmaj, cmaj);
	aprint_error("vbench: ld pre-cfg\n");
	config_init_component(cfdriver_ioconf_ld_virtio,
	    cfattach_ioconf_ld_virtio, cfdata_ioconf_ld_virtio);
	aprint_error("vbench: ld post-cfg\n");
}

/*
 * Pseudo-devfs.  Since creating device nodes is non-free, don't
 * speculatively create hundreds of them (= milliseconds slower
 * bootstrap).  Instead, after the probe is done, see which units
 * were found and create nodes only for them.
 */
RUMP_COMPONENT(RUMP_COMPONENT_POSTINIT)
{
	int error, i;

	/* vbench 印(2026-12-06,K-M 楔点6):
	 * mknodfn = rump.c:124 初值 nullop,rump_vfs.c:189 builddevs 才赋真形
	 *   ——指针值即「VFS faction init 是否先于 POSTINIT」运行时判;
	 * euid = cred 面读数;
	 * VBN-KA = kauth_authorize_system 直探,vintage vfs_syscalls.c:2429
	 *   六参原样(cred,MKNOD,req=0,NULL,NULL,NULL)——返回值即监听器面定谳,
	 *   零 kauth 源读 */
	printf("VBN-POSTINIT bmaj=%d cmaj=%d mknodfn=%p euid=%u\n",
	    bmaj, cmaj, (void *)rump_vfs_makedevnodes,
	    kauth_cred_geteuid(curlwp->l_cred));
	printf("VBN-KA r=%d\n",
	    kauth_authorize_system(curlwp->l_cred, KAUTH_SYSTEM_MKNOD,
	    0, NULL, NULL, NULL));

	for (i = 0; i < 10; i++) {
		char bbase[] = "/dev/ldX";
		char rbase[] = "/dev/rldX";

		if (device_lookup(&ld_cd, i) == NULL)
			break;

		bbase[sizeof(bbase)-2] = '0' + i;
		rbase[sizeof(rbase)-2] = '0' + i;

		if ((error = rump_vfs_makedevnodes(S_IFBLK, bbase, 'a',
		    bmaj, DISKMINOR(i, 0), 5)) != 0) {
			printf("VBN-FAIL blk i=%d err=%d\n", i, error);
			panic("cannot create cooked ld dev nodes: %d", error);
		}
		if ((error = rump_vfs_makedevnodes(S_IFCHR, rbase, 'a',
		    cmaj, DISKMINOR(i, 0), 5)) != 0)
			panic("cannot create raw ld dev nodes: %d", error);
	}
}
