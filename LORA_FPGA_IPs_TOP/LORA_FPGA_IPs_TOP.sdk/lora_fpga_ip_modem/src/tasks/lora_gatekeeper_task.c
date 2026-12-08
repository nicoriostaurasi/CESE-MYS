/*
 * lora_gatekeeper_task.c
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"
#include "xil_printf.h"
#include "xparameters.h"

#include "app_resources.h"
#include "lora_gatekeeper_task.h"
#include "lora_messages.h"
#include "lora_gpio_driver.h"
#include "lora_protocol.h"
#include "lora_types.h"
#include "sx1278_service.h"
#include "status_led_events.h"

static void publish_led_event(status_led_event_t event)
{
    (void)xQueueSend(status_led_event_queue,&event,0U);
}

static void dio0_irq_callback(void *context)
{
    BaseType_t higher_priority_task_woken=pdFALSE;
    SemaphoreHandle_t semaphore=(SemaphoreHandle_t)context;

    (void)xSemaphoreGiveFromISR(semaphore,&higher_priority_task_woken);
    portYIELD_FROM_ISR(higher_priority_task_woken);
}

static void publish_command_response(const lora_request_t *request,
                                     uint8_t status)
{
    lora_response_t response;

    memset(&response,0,sizeof(response));
    response.type=LORA_RESPONSE_COMMAND;
    response.command=request->command;
    response.status=status;
    response.data=(status==UART_ACK) ? request->value : 0U;
    xQueueSend(lora_response_queue,&response,portMAX_DELAY);
}

static void publish_rx_packet(const uint8_t *payload, size_t payload_length)
{
    lora_response_t response;

    memset(&response,0,sizeof(response));
    response.type=LORA_RESPONSE_RX_PACKET;
    response.payload_length=(uint8_t)payload_length;
    memcpy(response.payload,payload,payload_length);
    xQueueSend(lora_response_queue,&response,portMAX_DELAY);
}

static void handle_idle_request(const lora_request_t *request,
                                lora_gatekeeper_state_t *state,
                                uint8_t *tx_payload,
                                size_t *tx_length)
{
    int result=-1;

    switch (request->command) {
        case CMD_CONFIG_WRITE:
            result=sx1278_service_set_config(request->parameter,
                                             request->value);
            break;

        case CMD_TX_WRITE:
            if (*tx_length<LORA_MAX_PAYLOAD_LENGTH) {
                tx_payload[*tx_length]=request->value;
                (*tx_length)++;
                result=0;
            }
            break;

        case CMD_CONTROL:
            switch (request->parameter) {
                case CTRL_APPLY_CONFIG:
                    result=sx1278_service_apply_config();
                    break;

                case CTRL_RESET_PERIPH:
                    result=sx1278_service_reset();
                    if (result==0) {
                        *tx_length=0U;
                        *state=LORA_GATEKEEPER_IDLE;
                    }
                    break;

                case CTRL_TX_BEGIN:
                    *tx_length=0U;
                    result=0;
                    break;

                case CTRL_TX_START:
                    if (*tx_length>0U &&
                        sx1278_service_start_tx(tx_payload,*tx_length)==0) {
                        *state=LORA_GATEKEEPER_WAIT_TX_DONE;

                        /*
                         * El ACK confirma que TX_START fue aceptado. La
                         * finalizacion fisica se procesa luego mediante la
                         * interrupcion de DIO0,
                         * sin retener la respuesta UART ni provocar reintentos
                         * de una transmision que ya comenzo.
                         */
                        publish_command_response(request,UART_ACK);
                        return;
                    }
                    break;

                case CTRL_RX_START:
                    if (sx1278_service_start_rx()==0) {
                        *state=LORA_GATEKEEPER_WAIT_RX_DONE;
                        result=0;
                    }
                    break;

                default:
                    break;
            }
            break;

        default:
            break;
    }

    publish_command_response(request,(result==0) ? UART_ACK : UART_NACK);
}

static void process_dio0_level(lora_gatekeeper_state_t *state)
{
    uint8_t rx_payload[LORA_MAX_PAYLOAD_LENGTH];
    size_t rx_length=0U;
    sx1278_event_t event;

    event=sx1278_service_process_dio0(rx_payload,
                                      sizeof(rx_payload),
                                      &rx_length);

    switch (*state) {
        case LORA_GATEKEEPER_WAIT_TX_DONE:
            if (event==SX1278_EVENT_TX_DONE) {
                publish_led_event(STATUS_LED_EVENT_TX_DONE);
                *state=LORA_GATEKEEPER_IDLE;
            } else if (event==SX1278_EVENT_ERROR) {
                publish_led_event(STATUS_LED_EVENT_ERROR);
                *state=LORA_GATEKEEPER_IDLE;
            }
            break;

        case LORA_GATEKEEPER_WAIT_RX_DONE:
            if (event==SX1278_EVENT_RX_DONE) {
                publish_led_event(STATUS_LED_EVENT_RX_DONE);
                publish_rx_packet(rx_payload,rx_length);
                /*
                 * El SX1278 permanece en RX_CONTINUOUS. La limpieza de
                 * RegIrqFlags realizada por sx1278_service_process_dio0()
                 * baja DIO0; el siguiente paquete volvera a elevarlo. Se
                 * conserva este estado para continuar consultando el GPIO.
                 */
            } else if (event==SX1278_EVENT_RX_CRC_ERROR) {
                publish_led_event(STATUS_LED_EVENT_ERROR);
                /* RX_CONTINUOUS sigue activo; limpiar la IRQ es suficiente. */
            } else if (event==SX1278_EVENT_ERROR) {
                publish_led_event(STATUS_LED_EVENT_ERROR);
                *state=LORA_GATEKEEPER_IDLE;
            }
            break;

        case LORA_GATEKEEPER_IDLE:
        default:
            break;
    }
}

void lora_gatekeeper_task(void *parameters)
{
    lora_gatekeeper_state_t state=LORA_GATEKEEPER_IDLE;
    lora_request_t request;
    uint8_t tx_payload[LORA_MAX_PAYLOAD_LENGTH];
    size_t tx_length=0U;
    QueueSetMemberHandle_t active_event;

    (void)parameters;

    if (sx1278_service_init()!=0) {
        publish_led_event(STATUS_LED_EVENT_ERROR);
        vTaskDelete(NULL);
        return;
    }

    if (lora_gpio_driver_interrupt_init(dio0_irq_callback,
                                        dio0_irq_semaphore)!=0) {
        publish_led_event(STATUS_LED_EVENT_ERROR);
        xil_printf("ERROR: no se pudo inicializar la IRQ de DIO0\r\n");
        vTaskDelete(NULL);
        return;
    }

    xil_printf("IRQ DIO0 habilitada (GIC ID %lu)\r\n",
               (unsigned long)XPAR_FABRIC_AXI_LORA_GPIO_CONTRO_0_IRQ_INTR);

    while (1) {
        active_event=xQueueSelectFromSet(lora_gatekeeper_event_set,
                                         portMAX_DELAY);

        if (active_event==lora_request_queue &&
            xQueueReceive(lora_request_queue,&request,0U)==pdPASS) {
            if (state==LORA_GATEKEEPER_IDLE ||
                (request.command==CMD_CONTROL &&
                 request.parameter==CTRL_RESET_PERIPH)) {
                handle_idle_request(&request,
                                    &state,
                                    tx_payload,
                                    &tx_length);
            } else {
                publish_command_response(&request,UART_NACK);
            }
        } else if (active_event==dio0_irq_semaphore &&
                   xSemaphoreTake(dio0_irq_semaphore,0U)==pdPASS) {
            /* La ISR despierta al gatekeeper. La lectura de nivel valida que
             * DIO0 siga activo antes de consultar RegIrqFlags del SX1278. */
            if (state!=LORA_GATEKEEPER_IDLE &&
                lora_gpio_driver_dio0_status_read()!=0) {
                process_dio0_level(&state);
            }
        }
    }
}

