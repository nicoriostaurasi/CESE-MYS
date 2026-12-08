#ifndef SRC_DRIVERS_STATUS_LED_DRIVER_H_
#define SRC_DRIVERS_STATUS_LED_DRIVER_H_

#include <stdint.h>

int status_led_driver_init(void);
void status_led_driver_write(uint32_t led_mask);

#endif /* SRC_DRIVERS_STATUS_LED_DRIVER_H_ */
