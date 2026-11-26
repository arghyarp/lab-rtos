#include <stdint.h>
#include "stm32f103_regs.h"
#include "FreeRTOS.h"
#include "task.h"

/* Requires configMAX_PRIORITIES >= 5 and sufficient FreeRTOS heap. */

/* External LEDs on PA0, PA1, PA2, PA3 (active high). */
static uint32_t pin[4] = {0, 1, 2, 3};

void led_task(void *p)
{
    uint32_t n = *(uint32_t *)p;
    while (1) {
        GPIOA->BSRR = (1U << n);        // LED on
        vTaskDelay(pdMS_TO_TICKS(500));
        GPIOA->BSRR = (1U << (n + 16)); // LED off
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

int main(void)
{
    RCC->APB2ENR |= RCC_APB2ENR_IOPAEN;
    GPIOA->CRL = (GPIOA->CRL & ~0xFFFFU) | 0x2222U;
    GPIOA->BSRR = 0x000F0000U; // Initially all LEDs off

    xTaskCreate(led_task, "T1", configMINIMAL_STACK_SIZE, &pin[0], 1, NULL);
    xTaskCreate(led_task, "T2", configMINIMAL_STACK_SIZE, &pin[1], 2, NULL);
    xTaskCreate(led_task, "T3", configMINIMAL_STACK_SIZE, &pin[2], 3, NULL);
    xTaskCreate(led_task, "T4", configMINIMAL_STACK_SIZE, &pin[3], 4, NULL);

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
