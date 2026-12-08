/*
 * app_main.c
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#include "FreeRTOS.h"
#include "task.h"
#include "xil_printf.h"

#include "app_config.h"
#include "app_resources.h"
#include "lora_gatekeeper_task.h"
#include "status_led_task.h"
#include "uart_command_task.h"

static BaseType_t app_tasks_init(void)
{
    BaseType_t result;

    result=xTaskCreate(status_led_task,
                       APP_STATUS_LED_TASK_NAME,
                       APP_STATUS_LED_TASK_STACK,
                       NULL,
                       APP_STATUS_LED_TASK_PRIORITY,
                       NULL);
    if (result!=pdPASS) {
        return pdFAIL;
    }

    result=xTaskCreate(lora_gatekeeper_task,
                       APP_LORA_GATEKEEPER_TASK_NAME,
                       APP_LORA_GATEKEEPER_TASK_STACK,
                       NULL,
                       APP_LORA_GATEKEEPER_TASK_PRIORITY,
                       NULL);
    if (result!=pdPASS) {
        return pdFAIL;
    }

    result=xTaskCreate(uart_command_task,
                       APP_UART_COMMAND_TASK_NAME,
                       APP_UART_COMMAND_TASK_STACK,
                       NULL,
                       APP_UART_COMMAND_TASK_PRIORITY,
                       NULL);
    if (result!=pdPASS) {
        return pdFAIL;
    }

    return pdPASS;
}

int main(void)
{
    xil_printf("\r\n");
    xil_printf("========================================\r\n");
    xil_printf(" LoRa FPGA IP Modem - FreeRTOS\r\n");
    xil_printf(" PS: Cortex-A9 | Radio: SX1278\r\n");
    xil_printf("========================================\r\n");

    if (app_resources_init()!=pdPASS) {
        xil_printf("ERROR: no se pudieron crear las colas RTOS\r\n");
        return -1;
    }

    if (app_tasks_init()!=pdPASS) {
        xil_printf("ERROR: no se pudieron crear las tareas RTOS\r\n");
        return -1;
    }

    xil_printf("Aplicacion inicializada. Iniciando scheduler.\r\n");
    vTaskStartScheduler();

    xil_printf("ERROR: el scheduler se detuvo\r\n");
    while (1) {
    }
}

