/*
 * lora_types.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_COMMON_LORA_TYPES_H_
#define SRC_COMMON_LORA_TYPES_H_

#include <stdint.h>

#define LORA_MAX_PAYLOAD_LENGTH 50U

typedef enum {
    LORA_RESPONSE_COMMAND,
    LORA_RESPONSE_RX_PACKET
} lora_response_type_t;

typedef enum {
    LORA_GATEKEEPER_IDLE,
    LORA_GATEKEEPER_WAIT_TX_DONE,
    LORA_GATEKEEPER_WAIT_RX_DONE
} lora_gatekeeper_state_t;


#endif /* SRC_COMMON_LORA_TYPES_H_ */
