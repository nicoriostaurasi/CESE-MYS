/*
 * lora_protocol.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_COMMON_LORA_PROTOCOL_H_
#define SRC_COMMON_LORA_PROTOCOL_H_

#include "lora_types.h"

#define UART_FRAME_START              0x23U
#define UART_FRAME_END                0x24U
#define UART_ACK                      0x06U
#define UART_NACK                     0x15U
#define UART_EVENT_RX_PACKET          0x80U

#define CMD_CONFIG_WRITE              0x01U
#define CMD_CONTROL                   0x02U
#define CMD_TX_WRITE                  0x03U

#define CTRL_APPLY_CONFIG             0x01U
#define CTRL_RESET_PERIPH             0x02U
#define CTRL_TX_START                 0x03U
#define CTRL_RX_START                 0x04U
#define CTRL_TX_BEGIN                 0x05U

#define CFG_FRF_MSB                   0x00U
#define CFG_FRF_MID                   0x01U
#define CFG_FRF_LSB                   0x02U
#define CFG_BANDWIDTH                 0x03U
#define CFG_CODING_RATE               0x04U
#define CFG_SPREADING_FACTOR          0x05U
#define CFG_PREAMBLE_MSB              0x06U
#define CFG_PREAMBLE_LSB              0x07U
#define CFG_TX_POWER_DBM              0x08U

#define UART_COMMAND_FRAME_LENGTH     6U
#define UART_MAX_FRAME_LENGTH         (LORA_MAX_PAYLOAD_LENGTH + 5U)


#endif /* SRC_COMMON_LORA_PROTOCOL_H_ */
