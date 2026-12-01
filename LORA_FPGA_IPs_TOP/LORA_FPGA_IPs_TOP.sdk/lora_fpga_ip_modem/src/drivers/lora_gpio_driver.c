/*
 * lora_gpio_driver.c
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#include <stdint.h>

#include "xil_io.h"
#include "xparameters.h"

#include "lora_gpio_driver.h"

#define GPIO_BASE_ADDRESS             XPAR_AXI_LORA_GPIO_CONTRO_0_S_AXI_BASEADDR
#define GPIO_CONTROL_OFFSET           0x00U
#define GPIO_STATUS_OFFSET            0x04U
#define GPIO_EVENT_CLEAR_OFFSET       0x0CU
#define GPIO_CONTROL_RESET            0x01U
#define GPIO_STATUS_DIO0_LEVEL         0x01U
#define GPIO_STATUS_RESET_ACTIVE      0x02U
#define GPIO_EVENT_PENDING            0x01U
#define GPIO_TIMEOUT_ITERATIONS       1000000U

int lora_gpio_driver_reset(void)
{
    uint32_t timeout;

    Xil_Out32(GPIO_BASE_ADDRESS+GPIO_CONTROL_OFFSET,GPIO_CONTROL_RESET);

    for (timeout=0U;timeout<GPIO_TIMEOUT_ITERATIONS;timeout++) {
        if ((Xil_In32(GPIO_BASE_ADDRESS+GPIO_STATUS_OFFSET)&
             GPIO_STATUS_RESET_ACTIVE)==0U) {
            return 0;
        }
    }

    return -1;
}

int lora_gpio_driver_dio0_status_read(void)
{
    uint32_t gpio_status;

    gpio_status=Xil_In32(GPIO_BASE_ADDRESS+GPIO_STATUS_OFFSET);

    return ((gpio_status&GPIO_STATUS_DIO0_LEVEL)!=0U) ? 1 : 0;
}

void lora_gpio_driver_clear_event(void)
{
    Xil_Out32(GPIO_BASE_ADDRESS+GPIO_EVENT_CLEAR_OFFSET,
              GPIO_EVENT_PENDING);
}
