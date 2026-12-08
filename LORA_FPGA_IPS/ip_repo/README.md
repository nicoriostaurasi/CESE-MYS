# Biblioteca de IP LoRa

Este directorio contiene los dos IP AXI desarrollados para el trabajo
práctico. Es la ruta que debe incorporarse al catálogo de IP de Vivado.

## IP incluidos

### AXI_SPI_CONTROLLER_1.0

Controlador maestro SPI accesible mediante AXI4-Lite. El software escribe los
bytes de una trama, inicia la transferencia y consulta su estado y los datos
recibidos. Las salidas externas son `spi_sclk_o`, `spi_mosi_o` y `spi_nss_o`;
la entrada es `spi_miso_i`.

Pruebas:

- `sim/spi_frame_controller_tb.vhd`
- `sim/axi_spi_ip_tb.v`

### AXI_LORA_GPIO_CONTROLLER_1.0

Interfaz específica para las señales auxiliares del SX1278. Controla RESET,
lee el nivel de DIO0 y expone una interrupción AXI hacia el Processing System.

Pruebas:

- `sim/sx1278_gpio_controller_tb.vhd`
- `sim/axi_lora_gpio_ip_tb.v`

## Uso en Vivado

1. Abrir **Project Settings > IP > Repository**.
2. Agregar este directorio `ip_repo`.
3. Ejecutar **Refresh IP Catalog**.
4. Instanciar los IP desde el catálogo o abrirlos con **Edit in IP Packager**.

Los archivos `component.xml`, `xgui/` y `drivers/` forman parte del paquete y
deben conservarse. Los directorios `edit_*`, cachés, resultados de simulación
y proyectos temporales son generados por Vivado y no forman parte de la
biblioteca entregable.

Los testbenches AXI con extensión `.v` deben configurarse en Vivado con tipo
de archivo **SystemVerilog**.
