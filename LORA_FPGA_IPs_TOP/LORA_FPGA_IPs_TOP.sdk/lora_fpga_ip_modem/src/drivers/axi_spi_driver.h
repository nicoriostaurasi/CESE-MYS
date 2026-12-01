/*
 * axi_spi_driver.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_DRIVERS_AXI_SPI_DRIVER_H_
#define SRC_DRIVERS_AXI_SPI_DRIVER_H_

#include <stddef.h>
#include <stdint.h>

/* Ejecuta una trama SPI completa mediante el IP AXI.
 *
 * tx_data contiene los bytes que se cargan en la FIFO TX antes de iniciar la
 * transferencia. El IP genera NSS, SCLK y MOSI, y almacena simultaneamente
 * los bytes capturados por MISO en su FIFO RX.
 *
 * rx_data puede ser NULL cuando la respuesta no interesa. Aun en ese caso el
 * driver vacia la FIFO RX para dejar el IP preparado para la proxima trama.
 * Devuelve cero si la transferencia finaliza correctamente y -1 ante un
 * parametro invalido, timeout o una respuesta RX incompleta. */
int axi_spi_driver_transfer(const uint8_t *tx_data,
                            uint8_t *rx_data,
                            size_t length);
#endif /* SRC_DRIVERS_AXI_SPI_DRIVER_H_ */
