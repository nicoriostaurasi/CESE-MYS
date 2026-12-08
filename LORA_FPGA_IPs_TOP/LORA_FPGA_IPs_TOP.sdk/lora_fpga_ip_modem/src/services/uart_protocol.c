/*
 * uart_protocol.c
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#include <stddef.h>
#include <stdint.h>

#include "lora_messages.h"
#include "lora_protocol.h"
#include "uart_protocol.h"

static uint8_t command_checksum(uint8_t command,
                                uint8_t parameter,
                                uint8_t value)
{
    return command ^ parameter ^ value;
}

void uart_protocol_decoder_init(uart_protocol_decoder_t *decoder)
{
    size_t byte_index;

    if (decoder==NULL) {
        return;
    }

    decoder->byte_index=0U;
    for (byte_index=0U;byte_index<UART_COMMAND_FRAME_LENGTH;byte_index++) {
        decoder->frame[byte_index]=0U;
    }
}

uart_protocol_result_t uart_protocol_decoder_push(
    uart_protocol_decoder_t *decoder,
    uint8_t byte,
    lora_request_t *request)
{
    uint8_t received_checksum;
    uint8_t expected_checksum;

    if (decoder==NULL || request==NULL) {
        return UART_PROTOCOL_FRAME_ERROR;
    }

    /* Fuera de una trama se descarta todo hasta encontrar '#'. */
    if (decoder->byte_index==0U) {
        if (byte==UART_FRAME_START) {
            decoder->frame[0]=byte;
            decoder->byte_index=1U;
        }
        return UART_PROTOCOL_WAITING;
    }

    decoder->frame[decoder->byte_index]=byte;
    decoder->byte_index++;

    if (decoder->byte_index<UART_COMMAND_FRAME_LENGTH) {
        return UART_PROTOCOL_WAITING;
    }

    request->command=decoder->frame[1];
    request->parameter=decoder->frame[2];
    request->value=decoder->frame[3];

    received_checksum=decoder->frame[4];
    expected_checksum=command_checksum(request->command,
                                       request->parameter,
                                       request->value);

    decoder->byte_index=0U;

    if (decoder->frame[5]!=UART_FRAME_END ||
        received_checksum!=expected_checksum) {
        /* Si el último byte era '#', también puede iniciar la trama siguiente. */
        if (decoder->frame[5]==UART_FRAME_START) {
            decoder->frame[0]=UART_FRAME_START;
            decoder->byte_index=1U;
        }
        return UART_PROTOCOL_FRAME_ERROR;
    }

    return UART_PROTOCOL_FRAME_READY;
}

size_t uart_protocol_encode_response(const lora_response_t *response,
                                     uint8_t *frame,
                                     size_t frame_capacity)
{
    size_t byte_index;
    size_t frame_length;
    uint8_t checksum;

    if (response==NULL || frame==NULL) {
        return 0U;
    }

    /*
     * Las respuestas a comandos conservan la trama fija de seis bytes:
     *   '#' | comando | ACK/NACK | dato | checksum | '$'
     * El checksum cubre los tres campos variables, igual que en la solicitud.
     */
    if (response->type==LORA_RESPONSE_COMMAND) {
        if (frame_capacity<UART_COMMAND_FRAME_LENGTH) {
            return 0U;
        }

        frame[0]=UART_FRAME_START;
        frame[1]=response->command;
        frame[2]=response->status;
        frame[3]=response->data;
        frame[4]=command_checksum(response->command,
                                  response->status,
                                  response->data);
        frame[5]=UART_FRAME_END;
        return UART_COMMAND_FRAME_LENGTH;
    }

    /*
     * La respuesta RX tiene longitud variable. El tipo y el tamaño se validan
     * antes de acceder al payload almacenado en la estructura de respuesta.
     */
    if (response->type!=LORA_RESPONSE_RX_PACKET ||
        response->payload_length>LORA_MAX_PAYLOAD_LENGTH) {
        return 0U;
    }

    /*
     * Además del payload se transmiten cinco bytes:
     *   '#' | evento 0x80 | longitud | payload | checksum | '$'
     */
    frame_length=(size_t)response->payload_length+5U;
    if (frame_capacity<frame_length) {
        return 0U;
    }

    frame[0]=UART_FRAME_START;
    frame[1]=UART_EVENT_RX_PACKET;
    frame[2]=response->payload_length;
    checksum=UART_EVENT_RX_PACKET ^ response->payload_length;

    /* El checksum RX incluye el evento, la longitud y todos los datos. */
    for (byte_index=0U;byte_index<response->payload_length;byte_index++) {
        frame[3U+byte_index]=response->payload[byte_index];
        checksum^=response->payload[byte_index];
    }

    frame[3U+response->payload_length]=checksum;
    frame[4U+response->payload_length]=UART_FRAME_END;
    return frame_length;
}
