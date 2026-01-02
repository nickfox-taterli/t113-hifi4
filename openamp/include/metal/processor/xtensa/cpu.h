/*
 * Copyright (c) 2015, Xilinx Inc. and Contributors. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

/*
 * @file	cpu.h
 * @brief	CPU specific primatives
 */

#ifndef __METAL_XTENSA_CPU__H__
#define __METAL_XTENSA_CPU__H__

#include "FreeRTOS.h"
#include "task.h"

static inline void metal_cpu_yield(void)
{
	if (xTaskGetSchedulerState() == taskSCHEDULER_RUNNING) {
		vTaskDelay(1);
	} else {
		for (volatile unsigned int i = 0; i < 10000; i++) {
			__asm__ __volatile__("nop");
		}
	}
}

#endif /* __METAL_XTENSA_CPU__H__ */
