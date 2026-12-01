/*
 * uart_command_task.c
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#include "app_resources.h"
#include "command_parser.h"
#include "lora_messages.h"
#include "lora_protocol.h"
#include "ps_uart_driver.h"
#include "uart_command_task.h"
#include "uart_protocol.h"

static void send_response(const lora_response_t *response)
{
    uint8_t frame[UART_MAX_FRAME_LENGTH];
    size_t frame_length;

    frame_length=uart_protocol_encode_response(response,
                                               frame,
                                               sizeof(frame));
    if (frame_length>0U) {
        ps_uart_driver_write(frame,frame_length);
    }
}

static void send_nack(uint8_t command)
{
    lora_response_t response;

    memset(&response,0,sizeof(response));
    response.type=LORA_RESPONSE_COMMAND;
    response.command=command;
    response.status=UART_NACK;
    send_response(&response);
}

static void process_received_byte(uart_protocol_decoder_t *decoder,
                                  lora_request_t *request,
                                  uint8_t received_byte)
{
    uart_protocol_result_t protocol_result;

    protocol_result=uart_protocol_decoder_push(decoder,
                                               received_byte,
                                               request);

    switch (protocol_result) {
        case UART_PROTOCOL_FRAME_READY:
            if (command_parser_is_valid(request)==0 ||
                xQueueSend(lora_request_queue,request,0)!=pdPASS) {
                send_nack(request->command);
            }
            break;

        case UART_PROTOCOL_FRAME_ERROR:
            send_nack(request->command);
            break;

        case UART_PROTOCOL_WAITING:
        default:
            break;
    }
}

void uart_command_task(void *parameters)
{
    uart_protocol_decoder_t decoder;
    lora_request_t request;
    lora_response_t response;
    uint8_t received_byte;
    int uart_result;

    /* Para cumplir con el formato de funcion y eliminar warnings */
    (void)parameters;

    memset(&request,0,sizeof(request));
    uart_protocol_decoder_init(&decoder);

    while (1) {
        /* Se vacía el FIFO de recepción antes de atender respuestas. */
        do {
            uart_result=ps_uart_driver_read_byte(&received_byte);
            if (uart_result>0) {
                process_received_byte(&decoder,&request,received_byte);
            }
        } while (uart_result>0);

        /* El timeout corto evita espera activa y permite seguir leyendo UART. */
        if (xQueueReceive(lora_response_queue,&response,1)==pdPASS) {
            send_response(&response);
        }
    }
}
