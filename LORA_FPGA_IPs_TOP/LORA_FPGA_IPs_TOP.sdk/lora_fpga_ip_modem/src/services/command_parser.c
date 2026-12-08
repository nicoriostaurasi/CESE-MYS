/*
 * command_parser.c
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#include <stddef.h>

#include "command_parser.h"
#include "lora_protocol.h"

static int config_value_is_valid(uint8_t address, uint8_t value)
{
    switch (address) {
        case CFG_FRF_MSB:
        case CFG_FRF_MID:
        case CFG_FRF_LSB:
        case CFG_PREAMBLE_MSB:
        case CFG_PREAMBLE_LSB:
            return 1;

        case CFG_BANDWIDTH:
            /* El SX1278 codifica los anchos de banda LoRa con valores 0..9. */
            return (value<=9U) ? 1 : 0;

        case CFG_CODING_RATE:
            /* Los valores 1..4 representan las tasas 4/5, 4/6, 4/7 y 4/8. */
            return (value>=1U && value<=4U) ? 1 : 0;

        case CFG_SPREADING_FACTOR:
            /* El modo LoRa del SX1278 admite factores desde SF6 hasta SF12. */
            return (value>=6U && value<=12U) ? 1 : 0;

        case CFG_TX_POWER_DBM:
            /* El servicio utiliza PA_BOOST y acepta el rango simple 2..17 dBm. */
            return (value>=2U && value<=17U) ? 1 : 0;

        default:
            return 0;
    }
}

static int control_command_is_valid(uint8_t control)
{
    switch (control) {
        case CTRL_APPLY_CONFIG:
        case CTRL_RESET_PERIPH:
        case CTRL_TX_START:
        case CTRL_RX_START:
        case CTRL_TX_BEGIN:
            return 1;

        default:
            return 0;
    }
}

int command_parser_is_valid(const lora_request_t *request)
{
    if (request==NULL) {
        return 0;
    }

    switch (request->command) {
        case CMD_CONFIG_WRITE:
            return config_value_is_valid(request->parameter,request->value);

        case CMD_CONTROL:
            return control_command_is_valid(request->parameter);

        case CMD_TX_WRITE:
            return 1;

        default:
            return 0;
    }
}
