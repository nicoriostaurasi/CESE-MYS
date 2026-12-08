/*
 * app_resources.c
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"

#include "app_config.h"
#include "app_resources.h"
#include "lora_messages.h"
#include "status_led_events.h"

QueueHandle_t lora_request_queue=NULL;
QueueHandle_t lora_response_queue=NULL;
SemaphoreHandle_t dio0_irq_semaphore=NULL;
QueueSetHandle_t lora_gatekeeper_event_set=NULL;
QueueHandle_t status_led_event_queue=NULL;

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
        return pdFAIL;
    }

    status_led_event_queue=xQueueCreate(APP_STATUS_LED_QUEUE_LENGTH,
                                        sizeof(status_led_event_t));
    if (status_led_event_queue==NULL) {
        return pdFAIL;
    }

    dio0_irq_semaphore=xSemaphoreCreateBinary();
    if (dio0_irq_semaphore==NULL) {
        return pdFAIL;
    }

    lora_gatekeeper_event_set=xQueueCreateSet(APP_REQUEST_QUEUE_LENGTH+1U);
    if (lora_gatekeeper_event_set==NULL) {
        return pdFAIL;
    }

    if (xQueueAddToSet(lora_request_queue,lora_gatekeeper_event_set)!=pdPASS ||
        xQueueAddToSet(dio0_irq_semaphore,lora_gatekeeper_event_set)!=pdPASS) {
        return pdFAIL;
    }

    return pdPASS;
}
