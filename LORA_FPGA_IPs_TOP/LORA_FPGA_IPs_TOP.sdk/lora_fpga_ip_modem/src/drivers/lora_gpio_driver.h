/*
 * lora_gpio_driver.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_DRIVERS_LORA_GPIO_DRIVER_H_
#define SRC_DRIVERS_LORA_GPIO_DRIVER_H_

/* Solicita al IP AXI un pulso de reset temporizado para el SX1278. */
int lora_gpio_driver_reset(void);

/* Limpia el evento retenido internamente por el IP GPIO. */
void lora_gpio_driver_clear_event(void);

/* Devuelve el nivel sincronizado de DIO0: cero bajo, uno alto. */
int lora_gpio_driver_dio0_status_read(void);

#endif /* SRC_DRIVERS_LORA_GPIO_DRIVER_H_ */
