/*
 * ps_uart_driver.c
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#include <stddef.h>
#include <stdint.h>

#include "xparameters.h"
#include "xuartps_hw.h"

#include "ps_uart_driver.h"

int ps_uart_driver_read_byte(uint8_t *byte)
{
    if (byte==NULL) {
        return -1;
    }

    if (XUartPs_IsReceiveData(STDIN_BASEADDRESS)==0U) {
        return 0;
    }

    *byte=XUartPs_RecvByte(STDIN_BASEADDRESS);
    return 1;
}

void ps_uart_driver_write(const uint8_t *data, size_t length)
{
    size_t byte_index;

    if (data==NULL) {
        return;
    }

    for (byte_index=0U;byte_index<length;byte_index++) {
        XUartPs_SendByte(STDOUT_BASEADDRESS,data[byte_index]);
    }
}

