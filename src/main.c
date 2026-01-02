#include <math.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <xtensa/config/core-matmap.h>
#include <xtensa/config/core.h>
#include <xtensa/core-macros.h>
#include <xtensa/hal.h>
#include <xtensa/tie/xt_externalregisters.h>
#include <xtensa/xtruntime.h>
#include <xtensa_api.h>

#include "FreeRTOS.h"
#include "platform.h"
#include "task.h"
#include "platform/platform.h"

#define LOG_TAG "main"
#include "log.h"

/*
 *  Main task function
 */
void vTaskMain(void *pvParameters) {
    (void) pvParameters;
    struct openamp_platform openamp_ctx;

    LOGI("OpenAMP init...");
    if (platform_rproc_init(&openamp_ctx) != 0) {
        LOGE("OpenAMP init failed");
        goto err;
    }
    LOGI("OpenAMP ready, rpmsg echo endpoint: %s", "hifi4-echo");

    while (1) {
        platform_poll(&openamp_ctx);
        vTaskDelay(pdMS_TO_TICKS(10));
    }

err:
    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/*
 *  Main function
 */
int main(void) {
    xTaskHandle xHandleTaskMain;

    xTaskCreate(vTaskMain, "Task Main", 4096, NULL, 1, &xHandleTaskMain);
    vTaskStartScheduler();

    return 1;
}