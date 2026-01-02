/*
 * Copyright (c) 2018, Linaro Inc. and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * @file	generic/template/sys.c
 * @brief	machine specific system primitives implementation.
 */

#include <metal/io.h>
#include <metal/sys.h>
#include <metal/utilities.h>
#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"
#include <xtensa/hal.h>
#include <xtensa_api.h>

void sys_irq_restore_enable(unsigned int flags)
{
	/* Restore previously enabled interrupt mask */
	xt_ints_on(flags);
}

unsigned int sys_irq_save_disable(void)
{
	/* Disable all interrupts and return previous mask */
	return xt_ints_off(0xFFFFFFFFU);
}

void sys_irq_enable(unsigned int vector)
{
	xt_ints_on(1U << vector);
}

void sys_irq_disable(unsigned int vector)
{
	xt_ints_off(1U << vector);
}

void metal_machine_cache_flush(void *addr, unsigned int len)
{
	if (!addr && !len) {
		xthal_dcache_all_writeback();
		return;
	}

	xthal_dcache_region_writeback(addr, len);
}

void metal_machine_cache_invalidate(void *addr, unsigned int len)
{
	if (!addr && !len) {
		xthal_dcache_all_writeback_inv();
		return;
	}

	xthal_dcache_region_writeback_inv(addr, len);
}

void metal_generic_default_poll(void)
{
	if (xTaskGetSchedulerState() == taskSCHEDULER_NOT_STARTED) {
		for (volatile unsigned int i = 0; i < 5000; i++) {
			__asm__ __volatile__("nop");
		}
	} else {
		vTaskDelay(pdMS_TO_TICKS(1));
	}
}

void *metal_machine_io_mem_map(void *va, metal_phys_addr_t pa,
			       size_t size, unsigned int flags)
{
	metal_unused(pa);
	metal_unused(size);
	metal_unused(flags);

	if (va)
		return va;

	return (void *)(uintptr_t)pa;
}
