# LoRa FPGA sobre Zynq

Trabajo práctico final de **Microarquitecturas y Softcores**. El proyecto
integra un transceptor LoRa SX1278 con una Zybo basada en Zynq-7000. La lógica
programable incorpora periféricos AXI propios para SPI y GPIO, mientras que el
Processing System ejecuta una aplicación FreeRTOS.

## Arquitectura

- `AXI_SPI_CONTROLLER`: maestro SPI con interfaz AXI4-Lite.
- `AXI_LORA_GPIO_CONTROLLER`: control de RESET, lectura de DIO0 y generación
  de interrupción hacia el PS.
- `AXI GPIO`: señalización de estado mediante los LED de la placa.
- Aplicación FreeRTOS con tarea UART, gatekeeper del SX1278 y tarea de LED.
- UART del Processing System para recibir comandos desde una PC.

El gatekeeper es el único propietario lógico del SPI. Las solicitudes de la
tarea UART llegan mediante una cola de FreeRTOS y DIO0 se procesa mediante la
interrupción generada por el IP GPIO.

## Estructura relevante

| Ruta | Contenido |
| --- | --- |
| `LORA_FPGA_IPS/ip_repo/` | Fuentes, metadatos y simulaciones de los IP propios. |
| `LORA_FPGA_IPs_TOP/` | Proyecto de integración para Vivado. |
| `LORA_FPGA_IPs_TOP/LORA_FPGA_IPs_TOP.sdk/lora_fpga_ip_modem/src/` | Aplicación FreeRTOS. |
| `LORA_FPGA_IPs_TOP/doc_mys/` | Fuente LaTeX e imágenes del informe. |
| `LORA_FPGA_IPs_TOP/output/pdf/` | PDF final del informe. |
| `LORA_FPGA/scripts/` | Herramientas Python para ejercitar la interfaz UART. |

Los directorios de caché, productos de síntesis, implementación, bitstream,
hardware platform y BSP no se versionan porque se regeneran con las
herramientas de Xilinx.

## Requisitos

- Vivado y Xilinx SDK **2018.1**.
- Placa **Zybo**, parte `xc7z010clg400-1`.
- Módulo LoRa basado en **SX1278**.
- Python 3 y `pyserial` para la herramienta UART.

Se recomienda utilizar la misma versión de Vivado. Una versión diferente
puede solicitar actualizar los IP o el Block Design.

## Regeneración del hardware

1. Clonar el repositorio y abrir
   `LORA_FPGA_IPs_TOP/LORA_FPGA_IPs_TOP.xpr` con Vivado 2018.1.
2. Si Vivado no encuentra los IP, agregar `LORA_FPGA_IPS/ip_repo` en
   **Project Settings > IP > Repository** y actualizar el catálogo.
3. Abrir y validar el Block Design `system`.
4. Regenerar los output products y el HDL wrapper si Vivado lo solicita.
5. Ejecutar síntesis, implementación y **Generate Bitstream**.
6. Exportar el hardware incluyendo el bitstream y lanzar Xilinx SDK.

## Regeneración del software

Los fuentes de la aplicación se encuentran en el workspace SDK versionado,
pero la hardware platform y el BSP deben recrearse a partir del hardware
exportado:

1. Crear/importar la hardware platform exportada por Vivado.
2. Crear un BSP FreeRTOS para el Cortex-A9 y regenerar sus fuentes.
3. Crear o importar la aplicación `lora_fpga_ip_modem`.
4. Incorporar el contenido de `lora_fpga_ip_modem/src` y compilar.
5. Programar la FPGA antes de ejecutar el ELF.

## Simulaciones

Cada IP contiene sus pruebas en el directorio `sim/`. Se pueden agregar como
**Simulation Sources** desde el proyecto de edición del IP:

- `spi_frame_controller_tb.vhd`: prueba del núcleo SPI.
- `axi_spi_ip_tb.v`: escrituras AXI y actividad de los pines SPI.
- `sx1278_gpio_controller_tb.vhd`: prueba del controlador GPIO.
- `axi_lora_gpio_ip_tb.v`: accesos AXI, DIO0 e interrupción.

Los archivos `.v` de los testbenches AXI utilizan construcciones de
SystemVerilog; en Vivado se debe configurar su tipo como **SystemVerilog**.

## Conexiones externas

| Señal SX1278 | Conector Zybo | Pin FPGA |
| --- | --- | --- |
| SCLK | JE1 | V12 |
| MOSI | JE2 | W16 |
| MISO | JE3 | J15 |
| NSS | JE4 | H15 |
| DIO0 | JD9 | V17 |
| RESET | JD7 | U14 |

Las asignaciones completas están en
`LORA_FPGA_IPs_TOP/LORA_FPGA_IPs_TOP.srcs/constrs_2/new/lora_fpga_ips_cstrain.xdc`.

## Entregables

- [Informe final](LORA_FPGA_IPs_TOP/output/pdf/informe_final_mys_lora_fpga.pdf)
- Código HDL y testbenches de los IP propios.
- Proyecto de integración Vivado y restricciones XDC.
- Código C de la aplicación FreeRTOS.

La presentación se mantiene como documento de entrega separado.

## Estado

El diseño fue verificado mediante simulaciones de los IP y pruebas sobre
hardware de configuración, transmisión y recepción LoRa. También se
capturaron las transacciones SPI y la señal DIO0 con un analizador lógico.
