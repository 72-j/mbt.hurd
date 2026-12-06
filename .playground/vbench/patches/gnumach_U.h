/*	gnumach_U.h —— 自锻头(K-L 枚举分段刀,2026-12-06;guest 头面缺,
 *	桩本体 = librumpuser_pic.a gnumachUser.pico 在册 nm 实证;
 *	vm_allocate_contiguous 新形 8 参签名 = machirqdev 用面反推)
 *	楔点9 定谳修(2026-12-06):三值参 6/7/8 加宽 = rpc_phys_addr_t
 *	(gnumach.defs:183 真协议;pmin/pmax/palign 全 64 位)——初锻
 *	32 位窄声明 × 桩真 64 位 ABI → 栈错位,pmin 读出非零 →
 *	内核 pmin!=0 首检 KERN_INVALID_ARGUMENT=4(VBD-DMA-FAIL
 *	kret=4 三连实证);修 = 6/7/8 参 unsigned long long */
#ifndef GNUMACH_U_H
#define GNUMACH_U_H
#include <mach/mach_types.h>
kern_return_t vm_allocate_contiguous(mach_port_t, mach_port_t,
    vm_address_t *, unsigned long long *, vm_size_t,
    unsigned long long, unsigned long long, unsigned long long);
#endif
