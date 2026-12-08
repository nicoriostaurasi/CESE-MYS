/*
 * sx1278_service.h
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#ifndef SRC_SERVICES_SX1278_SERVICE_H_
#define SRC_SERVICES_SX1278_SERVICE_H_

#include <stddef.h>
#include <stdint.h>

typedef enum {
    SX1278_EVENT_NONE,
    SX1278_EVENT_TX_DONE,
    SX1278_EVENT_RX_DONE,
    SX1278_EVENT_RX_CRC_ERROR,
    SX1278_EVENT_ERROR
} sx1278_event_t;

/* Inicializa la configuracion local y ejecuta el reset fisico del SX1278. */
int sx1278_service_init(void);
int sx1278_service_reset(void);

/* Actualiza el banco local. Los registros se aplican con apply_config. */
int sx1278_service_set_config(uint8_t address, uint8_t value);
int sx1278_service_apply_config(void);

/* Inician operaciones asincronicas cuyo resultado se informa mediante DIO0. */
int sx1278_service_start_tx(const uint8_t *payload, size_t length);
int sx1278_service_start_rx(void);

/* Interpreta DIO0, limpia las IRQ y recupera el payload cuando corresponde. */
sx1278_event_t sx1278_service_process_dio0(uint8_t *rx_payload,
                                           size_t rx_capacity,
                                           size_t *rx_length);




#endif /* SRC_SERVICES_SX1278_SERVICE_H_ */
