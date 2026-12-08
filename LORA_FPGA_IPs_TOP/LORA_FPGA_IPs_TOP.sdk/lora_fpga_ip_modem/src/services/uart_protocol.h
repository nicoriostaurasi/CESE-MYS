/*
 * uart_protocol.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_SERVICES_UART_PROTOCOL_H_
#define SRC_SERVICES_UART_PROTOCOL_H_

#include <stddef.h>
#include <stdint.h>

#include "lora_messages.h"
#include "lora_protocol.h"

typedef enum {
    UART_PROTOCOL_WAITING,
    UART_PROTOCOL_FRAME_READY,
    UART_PROTOCOL_FRAME_ERROR
} uart_protocol_result_t;

typedef struct {
    uint8_t frame[UART_COMMAND_FRAME_LENGTH];
    size_t byte_index;
} uart_protocol_decoder_t;

void uart_protocol_decoder_init(uart_protocol_decoder_t *decoder);

/* Incorpora un byte y reporta si la trama sigue incompleta, es valida o falla. */
uart_protocol_result_t uart_protocol_decoder_push(
    uart_protocol_decoder_t *decoder,
    uint8_t byte,
    lora_request_t *request);

size_t uart_protocol_encode_response(const lora_response_t *response,
                                     uint8_t *frame,
                                     size_t frame_capacity);

#endif /* SRC_SERVICES_UART_PROTOCOL_H_ */
