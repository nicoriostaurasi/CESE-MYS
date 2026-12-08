/*
 * axi_spi_driver.c
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#include <stddef.h>
#include <stdint.h>

#include "xil_io.h"
#include "xparameters.h"

#include "axi_spi_driver.h"

#define SPI_BASE_ADDRESS            XPAR_AXI_SPI_CONTROLLER_0_S_AXI_BASEADDR
#define SPI_CONTROL_OFFSET          0x00U
#define SPI_STATUS_OFFSET           0x04U
#define SPI_TX_DATA_OFFSET          0x08U
#define SPI_RX_DATA_OFFSET          0x0CU
#define SPI_CONTROL_START           0x01U
#define SPI_CONTROL_CLEAR_DONE      0x02U
#define SPI_STATUS_DONE             0x02U
#define SPI_STATUS_RX_EMPTY         0x04U
#define SPI_TIMEOUT_ITERATIONS      1000000U

int axi_spi_driver_transfer(const uint8_t *tx_data,
                            uint8_t *rx_data,
                            size_t length)
{
    uint32_t status=0U;
    uint32_t timeout;
    size_t index;

    if (tx_data==NULL || length==0U) {
        return -1;
    }

    /* DONE permanece latcheado en el IP. Se limpia antes de cargar una nueva
     * trama para no confundir el resultado de la transferencia anterior. */
    Xil_Out32(SPI_BASE_ADDRESS+SPI_CONTROL_OFFSET,
              SPI_CONTROL_CLEAR_DONE);

    /* Cada escritura agrega un byte a la FIFO TX. La cantidad de escrituras
     * determina la longitud que el IP transmitira al recibir START. */
    for (index=0U;index<length;index++) {
        Xil_Out32(SPI_BASE_ADDRESS+SPI_TX_DATA_OFFSET,tx_data[index]);
    }

    Xil_Out32(SPI_BASE_ADDRESS+SPI_CONTROL_OFFSET,SPI_CONTROL_START);

    /* Las tramas SPI son cortas, por eso se espera mediante polling. El
     * contador evita bloquear para siempre al gatekeeper si el IP falla. */
    timeout=SPI_TIMEOUT_ITERATIONS;

    while (timeout>0U) {
        status=Xil_In32(SPI_BASE_ADDRESS+SPI_STATUS_OFFSET);
        if ((status&SPI_STATUS_DONE)!=0U) {
            break;
        }
        timeout--;
    }

    if (timeout==0U) {
        return -1;
    }

    /* Una transferencia SPI siempre recibe tantos bytes como transmite. Se
     * consumen todos para mantener alineada la FIFO, aunque rx_data sea NULL. */
    for (index=0U;index<length;index++) {
        status=Xil_In32(SPI_BASE_ADDRESS+SPI_STATUS_OFFSET);
        if ((status&SPI_STATUS_RX_EMPTY)!=0U) {
            return -1;
        }

        status=Xil_In32(SPI_BASE_ADDRESS+SPI_RX_DATA_OFFSET);
        if (rx_data!=NULL) {
            rx_data[index]=(uint8_t)status;
        }
    }

    return 0;
}
