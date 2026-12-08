#include <stdint.h>

#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#include "app_config.h"
#include "app_resources.h"
#include "status_led_driver.h"
#include "status_led_events.h"

#define STATUS_LED_HEARTBEAT  (1U << 0)
#define STATUS_LED_RX         (1U << 1)
#define STATUS_LED_TX         (1U << 2)
#define STATUS_LED_ERROR      (1U << 3)

void status_led_task(void *parameters)
{
    status_led_event_t event;
    uint32_t heartbeat_cycles=0U;
    uint32_t rx_pulse_cycles=0U;
    uint32_t tx_pulse_cycles=0U;
    uint32_t led_mask=0U;

    (void)parameters;

    if (status_led_driver_init()!=0) {
        vTaskDelete(NULL);
        return;
    }

    while (1) {
        /* Se consumen todos los eventos pendientes antes de actualizar las
         * salidas. De esta forma una rafaga TX/RX no retrasa el periodo de la
         * tarea ni provoca escrituras intermedias innecesarias. */
        while (xQueueReceive(status_led_event_queue,&event,0U)==pdPASS) {
            switch (event) {
                case STATUS_LED_EVENT_TX_DONE:
                    led_mask|=STATUS_LED_TX;
                    tx_pulse_cycles=APP_LED_EVENT_PULSE_CYCLES;
                    break;

                case STATUS_LED_EVENT_RX_DONE:
                    led_mask|=STATUS_LED_RX;
                    rx_pulse_cycles=APP_LED_EVENT_PULSE_CYCLES;
                    break;

                case STATUS_LED_EVENT_ERROR:
                    led_mask|=STATUS_LED_ERROR;
                    break;

                default:
                    break;
            }
        }

        heartbeat_cycles++;
        if (heartbeat_cycles>=APP_LED_HEARTBEAT_CYCLES) {
            led_mask^=STATUS_LED_HEARTBEAT;
            heartbeat_cycles=0U;
        }

        if (rx_pulse_cycles>0U) {
            rx_pulse_cycles--;
            if (rx_pulse_cycles==0U) {
                led_mask&=~STATUS_LED_RX;
            }
        }

        if (tx_pulse_cycles>0U) {
            tx_pulse_cycles--;
            if (tx_pulse_cycles==0U) {
                led_mask&=~STATUS_LED_TX;
            }
        }

        status_led_driver_write(led_mask);
        vTaskDelay(APP_LED_TASK_UPDATE_PERIOD);
    }
}
