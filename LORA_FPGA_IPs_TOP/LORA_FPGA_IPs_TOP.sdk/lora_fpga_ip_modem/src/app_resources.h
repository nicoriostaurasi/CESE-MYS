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

extern QueueHandle_t lora_request_queue;
extern QueueHandle_t lora_response_queue;

/* Crea las colas que desacoplan la interfaz UART del gatekeeper LoRa. */
BaseType_t app_resources_init(void);

#endif /* SRC_APP_RESOURCES_H_ */
