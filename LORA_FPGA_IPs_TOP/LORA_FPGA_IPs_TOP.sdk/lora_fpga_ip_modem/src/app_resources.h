/*
 * app_resources.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_APP_RESOURCES_H_
#define SRC_APP_RESOURCES_H_

#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"

extern QueueHandle_t lora_request_queue;
extern QueueHandle_t lora_response_queue;
extern SemaphoreHandle_t dio0_irq_semaphore;
extern QueueSetHandle_t lora_gatekeeper_event_set;
extern QueueHandle_t status_led_event_queue;

/* Crea las colas y el evento de IRQ que alimentan al gatekeeper LoRa. */
BaseType_t app_resources_init(void);

#endif /* SRC_APP_RESOURCES_H_ */
