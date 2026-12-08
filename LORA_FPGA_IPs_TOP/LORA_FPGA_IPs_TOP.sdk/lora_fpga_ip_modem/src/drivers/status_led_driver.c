#include <stdint.h>

#include "xil_io.h"
#include "xparameters.h"

#include "status_led_driver.h"

#define LED_GPIO_BASE_ADDRESS  XPAR_AXI_GPIO_0_BASEADDR
#define LED_GPIO_DATA_OFFSET   0x00U
#define LED_GPIO_TRI_OFFSET    0x04U
#define LED_GPIO_OUTPUT_MASK   0x0FU

int status_led_driver_init(void)
{
    /* Los cuatro bits del canal 1 son salidas hacia los LEDs de la Zybo. */
    Xil_Out32(LED_GPIO_BASE_ADDRESS+LED_GPIO_TRI_OFFSET,0x00000000U);
    Xil_Out32(LED_GPIO_BASE_ADDRESS+LED_GPIO_DATA_OFFSET,0x00000000U);

    return 0;
}

void status_led_driver_write(uint32_t led_mask)
{
    Xil_Out32(LED_GPIO_BASE_ADDRESS+LED_GPIO_DATA_OFFSET,
              led_mask&LED_GPIO_OUTPUT_MASK);
}
