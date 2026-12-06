/*	rump/rumpuser_component.h —— 自锻头(S2.5 拍丁;guest
 *	librumpuser_pic.a 七符号 nm 实证,签名 = pci_user-gnu.c 用面,
 *	2026-12-06) */
#ifndef RUMPUSER_COMPONENT_H
#define RUMPUSER_COMPONENT_H
struct lwp;
__BEGIN_DECLS
struct lwp *rumpuser_component_curlwp(void);
int rumpuser_component_errtrans(int);
void rumpuser_component_kthread(void);
void rumpuser_component_kthread_release(void);
void rumpuser_component_schedule(struct lwp *);
void rumpuser_component_switchlwp(struct lwp *);
void *rumpuser_component_unschedule(void);
__END_DECLS
#endif
