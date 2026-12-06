/*	gnumach_U.h —— 自锻头(K-L 枚举分段刀,2026-12-06;guest 头面缺,
 *	桩本体 = librumpuser_pic.a gnumachUser.pico 在册 nm 实证;
 *	vm_allocate_contiguous 新形 8 参签名 = machirqdev 用面反推) */
#ifndef GNUMACH_U_H
#define GNUMACH_U_H
#include <mach/mach_types.h>
kern_return_t vm_allocate_contiguous(mach_port_t, mach_port_t,
    vm_address_t *, unsigned long long *, vm_size_t,
    vm_address_t, vm_address_t, vm_size_t);
#endif
