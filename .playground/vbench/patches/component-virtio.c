/*	component-virtio.c —— virtio 总线组件包装(照 component_simple.c
 *	§28-49 的契约手写;IOCONF 固定为 virtio,免去 -DIOCONF 传递)
 *
 *	与 ld_at_virtio.c 的差异:ld 侧有 devsw_attach(ld 的块设备开关来自
 *	ld.c)+ POSTINIT 造节点;总线侧只需 config_init_component。
 */
#include <sys/cdefs.h>
__KERNEL_RCSID(0, "vbench component virtio 2026-12-05");
#include <sys/param.h>
#include <sys/device.h>

#include <rump-sys/kern.h>

#include "ioconf.c"

RUMP_COMPONENT(RUMP_COMPONENT_DEV)
{
	aprint_error("vbench: virtio pre-init\n");
	int e = config_init_component(cfdriver_ioconf_virtio,
	    cfattach_ioconf_virtio, cfdata_ioconf_virtio);
	aprint_error("vbench: virtio component config_init e=%d\n", e);
}
