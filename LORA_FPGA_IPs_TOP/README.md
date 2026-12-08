# Integración LoRa FPGA

Proyecto Vivado 2018.1 que integra el Processing System Zynq con los IP LoRa,
el controlador de LED y la aplicación FreeRTOS.

## Contenido

- `LORA_FPGA_IPs_TOP.xpr`: proyecto principal de Vivado.
- `LORA_FPGA_IPs_TOP.srcs/sources_1/bd/system/system.bd`: Block Design.
- `LORA_FPGA_IPs_TOP.srcs/constrs_2/new/lora_fpga_ips_cstrain.xdc`:
  restricciones de los pines del SX1278.
- `LORA_FPGA_IPs_TOP.sdk/lora_fpga_ip_modem/src`: aplicación FreeRTOS.
- `doc_mys`: fuente y evidencias del informe.
- `output/pdf/informe_final_mys_lora_fpga.pdf`: informe entregable.

## Dependencia de IP

El proyecto utiliza la biblioteca situada en `../LORA_FPGA_IPS/ip_repo`. Si
los bloques aparecen bloqueados o ausentes, agregar esa ruta en el repositorio
de IP del proyecto y actualizar el catálogo.

## Flujo de construcción

1. Abrir el archivo `.xpr` con Vivado 2018.1.
2. Validar `system.bd` y regenerar sus productos.
3. Generar el bitstream.
4. Exportar el hardware incluyendo el bitstream.
5. Recrear en SDK la hardware platform y el BSP FreeRTOS.
6. Importar o recrear `lora_fpga_ip_modem` con los fuentes versionados.
7. Programar la FPGA y ejecutar la aplicación sobre `ps7_cortexa9_0`.

El hardware platform, BSP, bitstream, ELF y productos de compilación no están
versionados. Esto evita incluir archivos generados y obliga a construirlos a
partir de las fuentes entregadas.

## Aplicación FreeRTOS

- `uart_command_task`: recibe y decodifica comandos UART.
- `lora_gatekeeper_task`: serializa todas las operaciones sobre el SX1278.
- `status_led_task`: presenta heartbeat, TX, RX y error en los LED.
- `services/`: protocolo UART, parser y servicio SX1278.
- `drivers/`: acceso a SPI AXI, GPIO LoRa, UART del PS y AXI GPIO de LED.

DIO0 genera la única interrupción de los IP propios. La ISR notifica al
gatekeeper, que consulta el estado del SX1278 por SPI y completa la operación
de transmisión o recepción.
