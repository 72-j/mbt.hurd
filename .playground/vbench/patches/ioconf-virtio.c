/*	ioconf-virtio.c —— 手写 ioconf(K2 终局正形,2026-12-05 S1 达成靴;
 *	真源 = tools/config mkioconf.c 发射形,vbench/templates/mkioconf.c;
 *	对应 PCI_VIRTIO.ioconf 的 `ioconf virtio`)
 *
 *	组件合同(= component_simple.c §38-49):本文件被组件包装
 *	#include,提供 cfdriver_ioconf_virtio / cfattach_ioconf_virtio /
 *	cfdata_ioconf_virtio 三符号;static 即可(同 TU)。
 *
 *	三契约(S1 五靴二分定谳;细节 = AGENTS 坑账 vbench/S1 节 +
 *	.workspace/s1_virtio_campaign_report.md):
 *	  ① cf_loc 按接口属性 locator 数压表——pci 属性带 2 locator
 *	    (files.pci:19),条目 cf_loc = {-1,-1} 通配;NULL 只属零
 *	    locator 属性。NULL 在 config_stdsubmatch 的 cf->cf_loc[i]
 *	    (subr_autoconf.c:863)空解引用 = 挂死。
 *	  ② cfparent_match 父驱动门(subr_autoconf.c:989)——持接口
 *	    属性的驱动必发 <drv>_attrs 进 CFDRIVER_DECL 第三参
 *	    (ci_name 与 cd_attrs@0x1c 为读点);NULL = 子件游走全跳
 *	    (no matching child driver)。
 *	  ③ cfiattrdata 按**链接库 vintage** 布局锻形——guest librump
 *	    (2026-03)与源树(12 月)同版次号异布局:库形
 *	    {name@0,loclen@4,pad@8,locdesc@12} vs 我树 {...locdesc@8}
 *	    (subr_autoconf.pico 反汇编出土);按我树头文件直锻 = 越界
 *	    野读静默崩。零 locator 属性 locdesc 永不触读,pad 填 0。
 *	  另:cfattachinit 第三成员恒 NULL(guest 库无 cfattachiattr
 *	  机制,生成器三成员形只属新库;nm 查符号定 ABI)。
 */
#include <sys/cdefs.h>
__KERNEL_RCSID(0, "vbench hand ioconf virtio K2 2026-12-05");
#include <sys/param.h>
#include <sys/device.h>

/* config 生成器必发的简写(mkioconf.c emitcfdata 头两行) */
#define NORM FSTATE_NOTFOUND
#define STAR FSTATE_STAR

/* 接口属性数据:virtio{} 零 locator(files.virtio),按库 vintage
 * 布局锻形(契约③;cfparent_match 门读点 = ci_name@+0)。 */
extern struct cfattach virtio_pci_ca;

struct cfiattrdata_vb {
	const char *ci_name;	/* +0x00 */
	int ci_loclen;		/* +0x04 */
	int ci_pad08;		/* +0x08 lib vintage extra field */
	const void *ci_locdesc;	/* +0x0c (loclen=0,never read) */
};
static const struct cfiattrdata_vb virtiocf_vb = {
	"virtio", 0, 0, NULL
};

static const struct cfiattrdata * const virtio_attrs[] = {
	(const struct cfiattrdata *)(const void *)&virtiocf_vb,
	NULL
};

CFDRIVER_DECL(virtio, DV_DULL, virtio_attrs);

static struct cfattach * const virtio_cfattachinit[] = {
	&virtio_pci_ca,
	NULL
};

static const struct cfattachinit cfattach_ioconf_virtio[] = {
	{ "virtio", virtio_cfattachinit, NULL },
	{ NULL, NULL, NULL }
};

static const struct cfparent pspec_virtio_at_pci = { "pci", NULL };

/* 生成器 emitloc 形:pci 接口属性 2 locator(dev/function),无显式
 * locator 时压默认通配值 -1(config_stdsubmatch:cf_loc[i]==cld_default
 * 即跳过=通配)。 */
static int loc_virtio_at_pci[] = { -1, -1 };

static struct cfdata cfdata_ioconf_virtio[] = {
    /* driver           attachment       unit  state  loc     flags  pspec */
	{ "virtio",	"virtio_pci",	0,	NORM,	loc_virtio_at_pci,	0,	&pspec_virtio_at_pci },
	{ NULL,		NULL,		0,	0,	NULL,	0,	NULL }
};

static struct cfdriver * const cfdriver_ioconf_virtio[] = {
	&virtio_cd,
	NULL
};
