/*
 * Copyright (c) 2018, Linaro Limited. and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * @file	generic/sleep.h
 * @brief	Generic sleep primitives for libmetal.
 */

#ifndef __METAL_SLEEP__H__
#error "Include metal/sleep.h instead of metal/generic/sleep.h"
#endif

#ifndef __METAL_GENERIC_SLEEP__H__
#define __METAL_GENERIC_SLEEP__H__

#include <metal/utilities.h>
#include "FreeRTOS.h"
#include "task.h"

#ifdef __cplusplus
extern "C" {
#endif

static inline int __metal_sleep_usec(unsigned int usec)
{
	if (xTaskGetSchedulerState() == taskSCHEDULER_RUNNING) {
		/* Round up to nearest millisecond tick */
		TickType_t ticks = pdMS_TO_TICKS((usec + 999U) / 1000U);
		if (ticks == 0) {
			/* sub-ms delay: spin a little */
			for (volatile unsigned int i = 0; i < 200; i++) {
				__asm__ __volatile__("nop");
			}
		} else {
			vTaskDelay(ticks);
		}
	} else {
		for (volatile unsigned int i = 0; i < usec * 10U; i++) {
			__asm__ __volatile__("nop");
		}
	}
	return 0;
}

/** @} */

#ifdef __cplusplus
}
#endif

#endif /* __METAL_GENERIC_SLEEP__H__ */
