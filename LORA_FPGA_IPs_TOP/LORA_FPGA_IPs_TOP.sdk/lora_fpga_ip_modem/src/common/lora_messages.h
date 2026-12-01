/*
 * lora_messages.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_COMMON_LORA_MESSAGES_H_
#define SRC_COMMON_LORA_MESSAGES_H_

#include <stdint.h>

#include "lora_types.h"

typedef struct {
    uint8_t command;
    uint8_t parameter;
    uint8_t value;
} lora_request_t;

typedef struct {
    lora_response_type_t type;
    uint8_t command;
    uint8_t status;
    uint8_t data;
    uint8_t payload_length;
    uint8_t payload[LORA_MAX_PAYLOAD_LENGTH];
} lora_response_t;


#endif /* SRC_COMMON_LORA_MESSAGES_H_ */
