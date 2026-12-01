/*
 * ps_uart_driver.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_DRIVERS_PS_UART_DRIVER_H_
#define SRC_DRIVERS_PS_UART_DRIVER_H_

#include <stddef.h>
#include <stdint.h>

/* Lectura no bloqueante: 1 byte recibido, 0 sin datos y -1 error. */
int ps_uart_driver_read_byte(uint8_t *byte);

/* Transmite un buffer completo mediante la UART del Processing System. */
void ps_uart_driver_write(const uint8_t *data, size_t length);

#endif /* SRC_DRIVERS_PS_UART_DRIVER_H_ */
