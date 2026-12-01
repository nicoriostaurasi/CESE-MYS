/*
 * app_resources.c
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#include "FreeRTOS.h"
#include "queue.h"

#include "app_config.h"
#include "app_resources.h"
#include "lora_messages.h"

QueueHandle_t lora_request_queue=NULL;
QueueHandle_t lora_response_queue=NULL;

BaseType_t app_resources_init(void)
{
    lora_request_queue=xQueueCreate(APP_REQUEST_QUEUE_LENGTH,
                                    sizeof(lora_request_t));
    if (lora_request_queue==NULL) {
        return pdFAIL;
    }

    lora_response_queue=xQueueCreate(APP_RESPONSE_QUEUE_LENGTH,
                                     sizeof(lora_response_t));
    if (lora_response_queue==NULL) {
        vQueueDelete(lora_request_queue);
        lora_request_queue=NULL;
        return pdFAIL;
    }

    return pdPASS;
}

