#include "FreeRTOS.h"
#include "task.h"

/* Requires configMAX_PRIORITIES >= 5 and sufficient FreeRTOS heap. */
#include <stdint.h>

/* Watch these counters in the debugger. */
volatile uint32_t count[4];

void task(void *p)
{
    uint32_t i = *(uint32_t *)p;
    while (1) {
        count[i]++;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

int main(void)
{
    static uint32_t id[4] = {0, 1, 2, 3};
    xTaskCreate(task, "T1", configMINIMAL_STACK_SIZE, &id[0], 1, NULL);
    xTaskCreate(task, "T2", configMINIMAL_STACK_SIZE, &id[1], 2, NULL);
    xTaskCreate(task, "T3", configMINIMAL_STACK_SIZE, &id[2], 3, NULL);
    xTaskCreate(task, "T4", configMINIMAL_STACK_SIZE, &id[3], 4, NULL);
    vTaskStartScheduler();
    while (1);
}

#if configCHECK_FOR_STACK_OVERFLOW > 0
void vApplicationStackOverflowHook(TaskHandle_t t, char *name)
{
    (void)t;
    (void)name;
    while (1);
}
#endif

#if configUSE_TICK_HOOK == 1
void vApplicationTickHook(void) {}
#endif
