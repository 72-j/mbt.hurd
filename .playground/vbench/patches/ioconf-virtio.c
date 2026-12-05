/*	ioconf-virtio.c —— 手写 ioconf(真源 = tools/config mkioconf.c 发射形,
 *	vbench/templates/mkioconf.c;对应 PCI_VIRTIO.ioconf 的 `ioconf virtio`)
 *
 *	组件合同(= component_simple.c §38-49):本文件被组件包装
 *	#include,提供 cfdriver_ioconf_virtio / cfattach_ioconf_virtio /
 *	cfdata_ioconf_virtio 三符号;static 即可(同 TU)。
 *
 *	依据:
 *	  - CFDRIVER_DECL(virtio, DV_DULL, virtio_attrs)——mkioconf
 *	    emitcfdrivers 形:持接口属性的驱动带 <drv>_attrs 表
 *	    (&virtiocf_iattrdata 入 cd_attrs;NULL 形 = Test G 前旧账,
 *	    使 cfparent_match:989 查父 iattr 落空,ld 子件全跳)
 *	  - cfattach = virtio_pci_ca               —— virtio_pci.c:179
 *	    CFATTACH_DECL3_NEW(virtio_pci, ...)
 *	  - cfattachinit 形                          —— mkioconf.c:368-394
 *	  - cfdata 形(NORM/STAR/终止符)              —— mkioconf.c:455-531
 *	  - pspec { "pci", NULL }                    —— mkioconf.c:428-435
 *	    (`virtio* at pci?`:接口名 pci、无具体父单元)
 *	  - loc = {-1, -1}(Test F 根因修复,2026-12-05)——`virtio* at
 *	    pci?` 虽无显式 locator,但 pci 接口属性自带 2 个 locator
 *	    (files.pci:19 `device pci {[dev = -1], [function = -1]}`);
 *	    生成器 emitloc 按接口属性的 locator 数压共享 loc[] 数组
 *	    (无显式 locator 时压默认通配值),条目出 `loc+off` 指入
 *	    (mkioconf.c emitcfdata: i_locoff>=0→"loc+N", <0→"NULL")。
 *	    NULL 只属零 locator 接口属性(如 virtio{}——ld 条目的
 *	    cf_loc=NULL 正是生成器形)。首版 NULL 在 config_stdsubmatch
 *	    的 `cf->cf_loc[i]`(subr_autoconf.c:863,nlocs=2 必进循环)
 *	    空解引用——37 靴实证:组件 e=0 后、pci0 打印后、首设备
 *	    打印前即挂(Test E 禁用条目跳过此径全绿,反证此径)。
 *	  - cf_unit 取生成器 d_umax 形 = 0(初版取 -1 = 24 位无符号域
 *	    0xFFFFFF,37 靴实证枚举首槽即挂——STAR 走 cf_unit 分配面,
 *	    0xFFFFFF 使游走死循环;2026-12-05 二版定谳候证)
 */
#include <sys/cdefs.h>
__KERNEL_RCSID(0, "vbench hand ioconf virtio K2 2026-12-05");
#include <sys/param.h>
#include <sys/device.h>

/* config 生成器必发的简写(mkioconf.c emitcfdata 头两行) */
#define NORM FSTATE_NOTFOUND
#define STAR FSTATE_STAR

/* 接口属性数据(生成器 cf_locators_print 发射形;符号名 = <attr>cf_iattrdata)
 *   - virtio{}:  零 locator(files.virtio `device virtio {}`)
 * Test G 根因:cfparent_match(subr_autoconf.c:989)对父驱动查
 * device_get_iattr(parent,"virtio")——virtio_cd.cd_attrs 必须含
 * &virtiocf_iattrdata,否则 ld 子件游走全跳(no matching child driver)。
 * Test I ABI 判词(37 guest 库探针实证):/usr/lib/librump_pic.a 零
 * cfattachiattr 符号 + 单 config_cfattach_attach = 旧 2 成员
 * cfattachinit ABI——生成器三成员形(带 cfai_iattrs)只属新库;
 * 第三成员恒 NULL(旧迭代器 16B 步长读 24B 元素,NULL 恰当终止符;
 * 非 NULL 即错位越界读,37 靴 G 轮实证 pre-cfg 后静默崩)。 */
extern struct cfattach virtio_pci_ca;

/* Test K2:cfiattrdata 按库版布局重锻(反汇编出土形,2026-12-05):
 *   lib: { ci_name@0, ci_loclen@4, [pad]@8, ci_locdesc@12 }
 *   我树: { ci_name@0, ci_loclen@4, ci_locdesc@8 }
 * 上游 2026-03→12 间给 cfiattrdata 加了 +8 字段(同版次号不同布局
 * ——37 库真身 subr_autoconf.pico 反汇编实证:loclen@+4、
 * locdesc base=ci+0xc)。virtio 零 locator:loclen=0 → locdesc
 * 永不触读,pad 填 0。cfdriver_get_iattr 只读 +0(ci_name)与
 * cd_attrs@0x1c,均等形。 */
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
	/* Test F:条目复活(NORM)+cf_loc 补通配表(根因修复) */
	{ "virtio",	"virtio_pci",	0,	NORM,	loc_virtio_at_pci,	0,	&pspec_virtio_at_pci },
	{ NULL,		NULL,		0,	0,	NULL,	0,	NULL }
};

static struct cfdriver * const cfdriver_ioconf_virtio[] = {
	&virtio_cd,
	NULL
};
