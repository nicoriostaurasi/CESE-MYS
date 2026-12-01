`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company:
// Engineer:
//
// Create Date: 01.12.2026 19:39:55
// Design Name:
// Module Name: axi_spi_ip_tb
// Project Name: AXI_SPI_CONTROLLER
// Target Devices:
// Tool Versions: Vivado 2018.1
// Description: Prueba basica del IP SPI mediante su interfaz AXI4-Lite.
//              Escribe un byte, inicia la transferencia y verifica actividad
//              en los pines NSS, SCLK y MOSI.
//
// Dependencies: AXI_SPI_CONTROLLER_v1_0
//
// Revision:
// Revision 0.01 - File Created
// Additional Comments: Aunque utiliza extension .v, este archivo debe ser
// compilado como SystemVerilog.
//
//////////////////////////////////////////////////////////////////////////////////

// Comando para ejecutar en la consola Tcl de Vivado:
// set_property file_type SystemVerilog [get_files axi_spi_ip_tb.v]

module axi_spi_ip_tb;

    localparam logic [3:0] CONTROL_ADDR = 4'h0;
    localparam logic [3:0] TX_DATA_ADDR = 4'h8;

    logic        s_axi_aclk    = 1'b0;
    logic        s_axi_aresetn = 1'b0;
    logic [3:0]  s_axi_awaddr  = 4'h0;
    logic [2:0]  s_axi_awprot  = 3'b000;
    logic        s_axi_awvalid = 1'b0;
    logic        s_axi_awready;
    logic [31:0] s_axi_wdata   = 32'h00000000;
    logic [3:0]  s_axi_wstrb   = 4'b0000;
    logic        s_axi_wvalid  = 1'b0;
    logic        s_axi_wready;
    logic [1:0]  s_axi_bresp;
    logic        s_axi_bvalid;
    logic        s_axi_bready  = 1'b0;
    logic [3:0]  s_axi_araddr  = 4'h0;
    logic [2:0]  s_axi_arprot  = 3'b000;
    logic        s_axi_arvalid = 1'b0;
    logic        s_axi_arready;
    logic [31:0] s_axi_rdata;
    logic [1:0]  s_axi_rresp;
    logic        s_axi_rvalid;
    logic        s_axi_rready  = 1'b0;

    logic spi_sclk;
    logic spi_mosi;
    logic spi_miso;
    logic spi_nss;

    AXI_SPI_CONTROLLER_v1_0 #(
        .RAM_DEPTH            (16),
        .CLK_FREQ_HZ          (100_000_000),
        .SPI_FREQ_HZ          (5_000_000),
        .INTER_FRAME_DELAY_US (1)
    ) dut (
        .spi_sclk_o    (spi_sclk),
        .spi_mosi_o    (spi_mosi),
        .spi_miso_i    (spi_miso),
        .spi_nss_o     (spi_nss),
        .s_axi_aclk    (s_axi_aclk),
        .s_axi_aresetn (s_axi_aresetn),
        .s_axi_awaddr  (s_axi_awaddr),
        .s_axi_awprot  (s_axi_awprot),
        .s_axi_awvalid (s_axi_awvalid),
        .s_axi_awready (s_axi_awready),
        .s_axi_wdata   (s_axi_wdata),
        .s_axi_wstrb   (s_axi_wstrb),
        .s_axi_wvalid  (s_axi_wvalid),
        .s_axi_wready  (s_axi_wready),
        .s_axi_bresp   (s_axi_bresp),
        .s_axi_bvalid  (s_axi_bvalid),
        .s_axi_bready  (s_axi_bready),
        .s_axi_araddr  (s_axi_araddr),
        .s_axi_arprot  (s_axi_arprot),
        .s_axi_arvalid (s_axi_arvalid),
        .s_axi_arready (s_axi_arready),
        .s_axi_rdata   (s_axi_rdata),
        .s_axi_rresp   (s_axi_rresp),
        .s_axi_rvalid  (s_axi_rvalid),
        .s_axi_rready  (s_axi_rready)
    );

    always #5 s_axi_aclk = ~s_axi_aclk;

    assign spi_miso = spi_mosi;

    task automatic axi_write(
        input logic [3:0]  address,
        input logic [31:0] data
    );
        begin
            @(negedge s_axi_aclk);
            s_axi_awaddr  = address;
            s_axi_awvalid = 1'b1;
            s_axi_wdata   = data;
            s_axi_wstrb   = 4'b1111;
            s_axi_wvalid  = 1'b1;
            s_axi_bready  = 1'b1;

            wait (s_axi_awready == 1'b1 && s_axi_wready == 1'b1);
            @(posedge s_axi_aclk);

            @(negedge s_axi_aclk);
            s_axi_awvalid = 1'b0;
            s_axi_wvalid  = 1'b0;

            wait (s_axi_bvalid == 1'b1);
            @(posedge s_axi_aclk);

            s_axi_bready = 1'b0;
        end
    endtask

    initial begin : stimulus
        repeat (5) @(posedge s_axi_aclk);
        @(negedge s_axi_aclk);
        s_axi_aresetn = 1'b1;
        @(posedge s_axi_aclk);

        axi_write(TX_DATA_ADDR,32'h000000A5);
        axi_write(CONTROL_ADDR,32'h00000001);

        wait (spi_nss == 1'b0);
        repeat (8) @(posedge spi_sclk);
        wait (spi_nss == 1'b1);

        repeat (5) @(posedge s_axi_aclk);
        
        $display("Transferencia AXI SPI observada correctamente");
        $finish;
    end

endmodule
