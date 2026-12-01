/*
 * sx1278_service.c
 *
 *  Created on: 11 nov. 2026
 *      Author: nicol
 */

#include <stddef.h>
#include <stdint.h>

#include "axi_spi_driver.h"
#include "lora_gpio_driver.h"
#include "lora_protocol.h"
#include "lora_types.h"
#include "sx1278_service.h"

#define SX1278_REG_FIFO                 0x00U
#define SX1278_REG_OP_MODE              0x01U
#define SX1278_REG_FRF_MSB              0x06U
#define SX1278_REG_FRF_MID              0x07U
#define SX1278_REG_FRF_LSB              0x08U
#define SX1278_REG_PA_CONFIG            0x09U
#define SX1278_REG_LNA                  0x0CU
#define SX1278_REG_FIFO_ADDR_PTR        0x0DU
#define SX1278_REG_FIFO_TX_BASE_ADDR    0x0EU
#define SX1278_REG_FIFO_RX_BASE_ADDR    0x0FU
#define SX1278_REG_FIFO_RX_CURRENT_ADDR 0x10U
#define SX1278_REG_IRQ_FLAGS            0x12U
#define SX1278_REG_RX_NB_BYTES          0x13U
#define SX1278_REG_MODEM_CONFIG_1       0x1DU
#define SX1278_REG_MODEM_CONFIG_2       0x1EU
#define SX1278_REG_PREAMBLE_MSB         0x20U
#define SX1278_REG_PREAMBLE_LSB         0x21U
#define SX1278_REG_PAYLOAD_LENGTH       0x22U
#define SX1278_REG_MODEM_CONFIG_3       0x26U
#define SX1278_REG_DIO_MAPPING_1        0x40U

#define SX1278_MODE_LORA_SLEEP          0x88U
#define SX1278_MODE_LORA_STANDBY        0x89U
#define SX1278_MODE_LORA_TX             0x8BU
#define SX1278_MODE_LORA_RX_CONTINUOUS  0x8DU

#define SX1278_IRQ_TX_DONE              0x08U
#define SX1278_IRQ_PAYLOAD_CRC_ERROR    0x20U
#define SX1278_IRQ_RX_DONE              0x40U

typedef struct {
    uint8_t frf_msb;
    uint8_t frf_mid;
    uint8_t frf_lsb;
    uint8_t bandwidth;
    uint8_t coding_rate;
    uint8_t spreading_factor;
    uint8_t preamble_msb;
    uint8_t preamble_lsb;
    uint8_t tx_power_dbm;
} sx1278_config_t;

static sx1278_config_t configuration;

static int write_register(uint8_t address, uint8_t value)
{
    uint8_t frame[2];

    frame[0]=address|0x80U;
    frame[1]=value;
    return axi_spi_driver_transfer(frame,NULL,sizeof(frame));
}

static int read_register(uint8_t address, uint8_t *value)
{
    uint8_t tx_frame[2];
    uint8_t rx_frame[2];

    if (value==NULL) {
        return -1;
    }

    tx_frame[0]=address&0x7FU;
    tx_frame[1]=0x00U;

    if (axi_spi_driver_transfer(tx_frame,rx_frame,sizeof(tx_frame))!=0) {
        return -1;
    }

    *value=rx_frame[1];
    return 0;
}

static uint8_t encode_pa_config(uint8_t tx_power_dbm)
{
    return (uint8_t)(0xF0U+(tx_power_dbm-2U));
}

int sx1278_service_init(void)
{
    configuration.frf_msb=0x6CU;
    configuration.frf_mid=0x40U;
    configuration.frf_lsb=0x00U;
    configuration.bandwidth=7U;
    configuration.coding_rate=1U;
    configuration.spreading_factor=7U;
    configuration.preamble_msb=0U;
    configuration.preamble_lsb=8U;
    configuration.tx_power_dbm=14U;

    lora_gpio_driver_clear_event();
    return lora_gpio_driver_reset();
}

int sx1278_service_reset(void)
{
    lora_gpio_driver_clear_event();
    return lora_gpio_driver_reset();
}

int sx1278_service_set_config(uint8_t address, uint8_t value)
{
    switch (address) {
        case CFG_FRF_MSB:
            configuration.frf_msb=value;
            break;
        case CFG_FRF_MID:
            configuration.frf_mid=value;
            break;
        case CFG_FRF_LSB:
            configuration.frf_lsb=value;
            break;
        case CFG_BANDWIDTH:
            if (value>9U) {
                return -1;
            }
            configuration.bandwidth=value;
            break;
        case CFG_CODING_RATE:
            if (value<1U || value>4U) {
                return -1;
            }
            configuration.coding_rate=value;
            break;
        case CFG_SPREADING_FACTOR:
            if (value<6U || value>12U) {
                return -1;
            }
            configuration.spreading_factor=value;
            break;
        case CFG_PREAMBLE_MSB:
            configuration.preamble_msb=value;
            break;
        case CFG_PREAMBLE_LSB:
            configuration.preamble_lsb=value;
            break;
        case CFG_TX_POWER_DBM:
            if (value<2U || value>17U) {
                return -1;
            }
            configuration.tx_power_dbm=value;
            break;
        default:
            return -1;
    }

    return 0;
}

int sx1278_service_apply_config(void)
{
    uint8_t modem_config_1;
    uint8_t modem_config_2;

    modem_config_1=(uint8_t)((configuration.bandwidth<<4U)|
                             (configuration.coding_rate<<1U));
    modem_config_2=(uint8_t)((configuration.spreading_factor<<4U)|0x04U);

    if (write_register(SX1278_REG_OP_MODE,SX1278_MODE_LORA_SLEEP)!=0 ||
        write_register(SX1278_REG_OP_MODE,SX1278_MODE_LORA_STANDBY)!=0 ||
        write_register(SX1278_REG_FRF_MSB,configuration.frf_msb)!=0 ||
        write_register(SX1278_REG_FRF_MID,configuration.frf_mid)!=0 ||
        write_register(SX1278_REG_FRF_LSB,configuration.frf_lsb)!=0 ||
        write_register(SX1278_REG_MODEM_CONFIG_1,modem_config_1)!=0 ||
        write_register(SX1278_REG_MODEM_CONFIG_2,modem_config_2)!=0 ||
        write_register(SX1278_REG_MODEM_CONFIG_3,0x04U)!=0 ||
        write_register(SX1278_REG_PREAMBLE_MSB,
                       configuration.preamble_msb)!=0 ||
        write_register(SX1278_REG_PREAMBLE_LSB,
                       configuration.preamble_lsb)!=0 ||
        write_register(SX1278_REG_PA_CONFIG,
                       encode_pa_config(configuration.tx_power_dbm))!=0 ||
        write_register(SX1278_REG_LNA,0x23U)!=0 ||
        write_register(SX1278_REG_FIFO_TX_BASE_ADDR,0x00U)!=0 ||
        write_register(SX1278_REG_FIFO_RX_BASE_ADDR,0x00U)!=0 ||
        write_register(SX1278_REG_IRQ_FLAGS,0xFFU)!=0) {
        return -1;
    }

    return 0;
}

int sx1278_service_start_tx(const uint8_t *payload, size_t length)
{
    uint8_t fifo_frame[LORA_MAX_PAYLOAD_LENGTH+1U];
    size_t index;

    if (payload==NULL || length==0U || length>LORA_MAX_PAYLOAD_LENGTH) {
        return -1;
    }

    lora_gpio_driver_clear_event();

    if (write_register(SX1278_REG_OP_MODE,SX1278_MODE_LORA_STANDBY)!=0 ||
        write_register(SX1278_REG_FIFO_ADDR_PTR,0x00U)!=0) {
        return -1;
    }

    fifo_frame[0]=SX1278_REG_FIFO|0x80U;
    for (index=0U;index<length;index++) {
        fifo_frame[index+1U]=payload[index];
    }

    if (axi_spi_driver_transfer(fifo_frame,NULL,length+1U)!=0 ||
        write_register(SX1278_REG_PAYLOAD_LENGTH,(uint8_t)length)!=0 ||
        write_register(SX1278_REG_IRQ_FLAGS,0xFFU)!=0 ||
        write_register(SX1278_REG_DIO_MAPPING_1,0x40U)!=0 ||
        write_register(SX1278_REG_OP_MODE,SX1278_MODE_LORA_TX)!=0) {
        return -1;
    }

    return 0;
}

int sx1278_service_start_rx(void)
{
    lora_gpio_driver_clear_event();

    /*
     * Se pasa primero por STDBY para abandonar cualquier TX anterior. Luego
     * se mapea DIO0 a RxDone y se limpian las IRQ antes de habilitar RX. De
     * esta forma DIO0 parte en cero y solamente sube al recibir un paquete
     * LoRa valido. RX_CONTINUOUS evita quedar detenido por el timeout interno
     * de RX_SINGLE mientras el gatekeeper espera el evento.
     */
    if (write_register(SX1278_REG_OP_MODE,SX1278_MODE_LORA_STANDBY)!=0 ||
        write_register(SX1278_REG_DIO_MAPPING_1,0x00U)!=0 ||
        write_register(SX1278_REG_IRQ_FLAGS,0xFFU)!=0 ||
        write_register(SX1278_REG_OP_MODE,SX1278_MODE_LORA_RX_CONTINUOUS)!=0) {
        return -1;
    }

    return 0;
}

sx1278_event_t sx1278_service_process_dio0(uint8_t *rx_payload,
                                           size_t rx_capacity,
                                           size_t *rx_length)
{
    uint8_t irq_flags;
    uint8_t packet_length;
    uint8_t fifo_address;
    uint8_t tx_frame[LORA_MAX_PAYLOAD_LENGTH+1U];
    uint8_t rx_frame[LORA_MAX_PAYLOAD_LENGTH+1U];
    size_t length;
    size_t index;
    sx1278_event_t event=SX1278_EVENT_ERROR;

    if (rx_length!=NULL) {
        *rx_length=0U;
    }

    /* DIO0 indica que existe una IRQ pendiente. La causa concreta se obtiene
     * de RegIrqFlags antes de leer o modificar el buffer del transceptor. */
    if (read_register(SX1278_REG_IRQ_FLAGS,&irq_flags)!=0) {
        /*
         * Aunque haya fallado la lectura, se intenta liberar tanto la IRQ del
         * SX1278 como el evento latcheado por el IP GPIO. Si DIO0 continua
         * alto, el polling volvera a entrar y reintentara el procesamiento.
         */
        (void)write_register(SX1278_REG_IRQ_FLAGS,0xFFU);
        lora_gpio_driver_clear_event();
        return SX1278_EVENT_ERROR;
    }

    if ((irq_flags&SX1278_IRQ_TX_DONE)!=0U) {
        event=SX1278_EVENT_TX_DONE;
    } else if ((irq_flags&SX1278_IRQ_PAYLOAD_CRC_ERROR)!=0U) {
        event=SX1278_EVENT_RX_CRC_ERROR;
    } else if ((irq_flags&SX1278_IRQ_RX_DONE)!=0U) {
        if (rx_payload==NULL || rx_length==NULL ||
            read_register(SX1278_REG_RX_NB_BYTES,&packet_length)!=0 ||
            read_register(SX1278_REG_FIFO_RX_CURRENT_ADDR,&fifo_address)!=0 ||
            write_register(SX1278_REG_FIFO_ADDR_PTR,fifo_address)!=0) {
            event=SX1278_EVENT_ERROR;
        } else {
            length=packet_length;
            if (length>rx_capacity) {
                length=rx_capacity;
            }
            if (length>LORA_MAX_PAYLOAD_LENGTH) {
                length=LORA_MAX_PAYLOAD_LENGTH;
            }

            tx_frame[0]=SX1278_REG_FIFO;
            for (index=0U;index<length;index++) {
                tx_frame[index+1U]=0x00U;
            }

            if (axi_spi_driver_transfer(tx_frame,rx_frame,length+1U)!=0) {
                event=SX1278_EVENT_ERROR;
            } else {
                for (index=0U;index<length;index++) {
                    rx_payload[index]=rx_frame[index+1U];
                }
                *rx_length=length;
                event=SX1278_EVENT_RX_DONE;
            }
        }
    }

    (void)write_register(SX1278_REG_IRQ_FLAGS,0xFFU);
    lora_gpio_driver_clear_event();
    return event;
}
