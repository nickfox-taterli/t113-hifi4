#ifndef __METAL_XTENSA_IRQ_H__
#define __METAL_XTENSA_IRQ_H__

#include <stdint.h>
#include <xtensa_api.h>

/* Simple wrappers used by libmetal atomics */
static inline uint32_t hal_interrupt_disable_irqsave(void)
{
	return xt_ints_off(0xFFFFFFFFU);
}

static inline void hal_interrupt_enable_irqrestore(uint32_t flags)
{
	xt_ints_on(flags);
}

#endif /* __METAL_XTENSA_IRQ_H__ */
