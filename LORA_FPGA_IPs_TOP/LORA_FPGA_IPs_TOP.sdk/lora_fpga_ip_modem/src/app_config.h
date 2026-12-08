/*
 * app_config.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_APP_CONFIG_H_
#define SRC_APP_CONFIG_H_

#include "FreeRTOS.h"
#include "task.h"

#define APP_UART_COMMAND_TASK_NAME         "uart_command"
#define APP_LORA_GATEKEEPER_TASK_NAME      "lora_gatekeeper"
#define APP_STATUS_LED_TASK_NAME           "status_led"

#define APP_UART_COMMAND_TASK_STACK        (configMINIMAL_STACK_SIZE * 2U)
#define APP_LORA_GATEKEEPER_TASK_STACK     (configMINIMAL_STACK_SIZE * 3U)
#define APP_STATUS_LED_TASK_STACK          (configMINIMAL_STACK_SIZE * 2U)

#define APP_UART_COMMAND_TASK_PRIORITY     (tskIDLE_PRIORITY + 1U)
#define APP_LORA_GATEKEEPER_TASK_PRIORITY  (tskIDLE_PRIORITY + 2U)
#define APP_STATUS_LED_TASK_PRIORITY       (tskIDLE_PRIORITY + 1U)

#define APP_REQUEST_QUEUE_LENGTH           8U
#define APP_RESPONSE_QUEUE_LENGTH          8U
#define APP_STATUS_LED_QUEUE_LENGTH        8U

#define APP_LED_TASK_UPDATE_PERIOD         pdMS_TO_TICKS(20U)
#define APP_LED_HEARTBEAT_CYCLES           25U
#define APP_LED_EVENT_PULSE_CYCLES         8U

#endif /* SRC_APP_CONFIG_H_ */
