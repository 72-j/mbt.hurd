/*	ioconf-ld_virtio.c —— 手写 ioconf(K2 终局正形,2026-12-05;
 *	对应 VIRTIO_LD.ioconf 的 `ioconf ld_virtio`;`ld* at virtio?`)
 *
 *	依据(三契约详注 = ioconf-virtio.c 头注):
 *	  - CFDRIVER_DECL(ld, DV_DISK, NULL)  —— files:`device ld: disk`
 *	    (leaf 驱动无 attrs);ld_at_virtio.c:72 引用 ld_cd(本文件
 *	    供给,_MODULE 关闭时 ld.c 不供)
 *	  - cfattach = ld_virtio_ca           —— ld_virtio.c:198
 *	    CFATTACH_DECL_NEW(ld_virtio, ...)
 *	  - pspec { "virtio", NULL }          —— `ld* at virtio?`
 *	  - cf_loc = NULL 正形——virtio{} 零 locator 属性,loclen=0
 *	    循环跳过;cfattachinit 第三成员恒 NULL(认领走父驱动
 *	    cd_attrs 一径,cfattachiattr 机制旧库不存在)
 *	  - ld_at_virtio.c 还要 ld_bdevsw/ld_cdevsw(来自 ld.c)与
 *	    ld_cd(:72)——前者 ld.c 供,后者本文件供
 */
#include <sys/cdefs.h>
__KERNEL_RCSID(0, "vbench hand ioconf ld_virtio K2 2026-12-05");
#include <sys/param.h>
#include <sys/device.h>

/* config 生成器必发的简写(mkioconf.c emitcfdata 头两行) */
#define NORM FSTATE_NOTFOUND
#define STAR FSTATE_STAR
#include <sys/conf.h>

CFDRIVER_DECL(ld, DV_DISK, NULL);

extern struct cfattach ld_virtio_ca;

static struct cfattach * const ld_cfattachinit[] = {
	&ld_virtio_ca,
	NULL
};

static const struct cfattachinit cfattach_ioconf_ld_virtio[] = {
	{ "ld", ld_cfattachinit, NULL },
	{ NULL, NULL, NULL }
};

static const struct cfparent pspec_ld_at_virtio = { "virtio", NULL };

static struct cfdata cfdata_ioconf_ld_virtio[] = {
    /* driver  attachment     unit  state  loc     flags  pspec */
	{ "ld",	"ld_virtio",	0,	NORM,	NULL,	0,	&pspec_ld_at_virtio },
	{ NULL,	NULL,		0,	0,	NULL,	0,	NULL }
};

static struct cfdriver * const cfdriver_ioconf_ld_virtio[] = {
	&ld_cd,
	NULL
};
