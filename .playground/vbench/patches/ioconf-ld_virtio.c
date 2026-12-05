/*	ioconf-ld_virtio.c —— 手写 ioconf(对应 VIRTIO_LD.ioconf 的
 *	`ioconf ld_virtio`;`ld* at virtio?`)
 *
 *	依据(同 ioconf-virtio.c 头注):
 *	  - CFDRIVER_DECL(ld, DV_DISK, NULL)  —— files:`device ld: disk`;
 *	    ld_at_virtio.c:72 引用 ld_cd(即由本文件供给,ld.c 不供)
 *	  - cfattach = ld_virtio_ca           —— ld_virtio.c:198
 *	    CFATTACH_DECL_NEW(ld_virtio, ...)
 *	  - pspec { "virtio", NULL }          —— `ld* at virtio?`
 *	  - ld_at_virtio.c 还要 ld_bdevsw/ld_cdevsw(来自 ld.c)与
 *	    ld_cd(:72)——前者 ld.c 供,后者本文件供
 */
#include <sys/cdefs.h>
__KERNEL_RCSID(0, "vbench hand ioconf ld_virtio I 2026-12-05");
#include <sys/param.h>
#include <sys/device.h>

/* config 生成器必发的简写(mkioconf.c emitcfdata 头两行) */
#define NORM FSTATE_NOTFOUND
#define STAR FSTATE_STAR
#include <sys/conf.h>

CFDRIVER_DECL(ld, DV_DISK, NULL);

extern struct cfattach ld_virtio_ca;

/* Test I ABI 判词(同 ioconf-virtio.c 头注):guest librump = 旧 2 成员
 * cfattachinit ABI,第三成员恒 NULL(cfattachiattr 机制旧库不存在,
 * 37 库探针 SYM:0 实证;ld 子件认领走父驱动 cd_attrs 一径)。 */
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
	/* Test F:条目复活(NORM)。cf_loc 保持 NULL = 生成器正形
	 * (virtio 接口属性 `device virtio {}` 零 locator,emitcfdata
	 * 出 i_locoff<0→"NULL";config_stdsubmatch nlocs=0 循环跳过) */
	{ "ld",	"ld_virtio",	0,	NORM,	NULL,	0,	&pspec_ld_at_virtio },
	{ NULL,	NULL,		0,	0,	NULL,	0,	NULL }
};

static struct cfdriver * const cfdriver_ioconf_ld_virtio[] = {
	&ld_cd,
	NULL
};
