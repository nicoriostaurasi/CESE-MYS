`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company:
// Engineer:
//
// Create Date: 01.12.2026
// Design Name:
// Module Name: axi_lora_gpio_ip_tb
// Project Name: AXI_LORA_GPIO_CONTROLLER
// Target Devices:
// Tool Versions: Vivado 2018.1
// Description: Prueba basica del IP GPIO LoRa mediante AXI4-Lite.
//              Escribe el comando de reset y lee por AXI el nivel de DIO0.
//
// Dependencies: AXI_LORA_GPIO_CONTROLLER_v1_0
//
// Revision:
// Revision 0.01 - File Created
// Additional Comments: Aunque utiliza extension .v, este archivo debe ser
// compilado como SystemVerilog.
//
//////////////////////////////////////////////////////////////////////////////////

// Comando para ejecutar en la consola Tcl de Vivado:
// set_property file_type SystemVerilog [get_files axi_lora_gpio_ip_tb.v]

module axi_lora_gpio_ip_tb;

    localparam logic [3:0] CONTROL_ADDR = 4'h0;
    localparam logic [3:0] STATUS_ADDR  = 4'h4;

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

    logic [4:0]  s_axi_intr_awaddr  = 5'h00;
    logic [2:0]  s_axi_intr_awprot  = 3'b000;
    logic        s_axi_intr_awvalid = 1'b0;
    logic        s_axi_intr_awready;
    logic [31:0] s_axi_intr_wdata   = 32'h00000000;
    logic [3:0]  s_axi_intr_wstrb   = 4'b0000;
    logic        s_axi_intr_wvalid  = 1'b0;
    logic        s_axi_intr_wready;
    logic [1:0]  s_axi_intr_bresp;
    logic        s_axi_intr_bvalid;
    logic        s_axi_intr_bready  = 1'b0;
    logic [4:0]  s_axi_intr_araddr  = 5'h00;
    logic [2:0]  s_axi_intr_arprot  = 3'b000;
    logic        s_axi_intr_arvalid = 1'b0;
    logic        s_axi_intr_arready;
    logic [31:0] s_axi_intr_rdata;
    logic [1:0]  s_axi_intr_rresp;
    logic        s_axi_intr_rvalid;
    logic        s_axi_intr_rready  = 1'b0;

    logic sx1278_dio0  = 1'b0;
    logic sx1278_reset;
    logic irq;

    AXI_LORA_GPIO_CONTROLLER_v1_0 #(
        .CLK_FREQ_HZ  (100_000),
        .RESET_TIME_MS(1)
    ) dut (
        .sx1278_dio0_i      (sx1278_dio0),
        .sx1278_reset_o     (sx1278_reset),
        .s_axi_aclk         (s_axi_aclk),
        .s_axi_aresetn      (s_axi_aresetn),
        .s_axi_awaddr       (s_axi_awaddr),
        .s_axi_awprot       (s_axi_awprot),
        .s_axi_awvalid      (s_axi_awvalid),
        .s_axi_awready      (s_axi_awready),
        .s_axi_wdata        (s_axi_wdata),
        .s_axi_wstrb        (s_axi_wstrb),
        .s_axi_wvalid       (s_axi_wvalid),
        .s_axi_wready       (s_axi_wready),
        .s_axi_bresp        (s_axi_bresp),
        .s_axi_bvalid       (s_axi_bvalid),
        .s_axi_bready       (s_axi_bready),
        .s_axi_araddr       (s_axi_araddr),
        .s_axi_arprot       (s_axi_arprot),
        .s_axi_arvalid      (s_axi_arvalid),
        .s_axi_arready      (s_axi_arready),
        .s_axi_rdata        (s_axi_rdata),
        .s_axi_rresp        (s_axi_rresp),
        .s_axi_rvalid       (s_axi_rvalid),
        .s_axi_rready       (s_axi_rready),
        .s_axi_intr_aclk    (s_axi_aclk),
        .s_axi_intr_aresetn (s_axi_aresetn),
        .s_axi_intr_awaddr  (s_axi_intr_awaddr),
        .s_axi_intr_awprot  (s_axi_intr_awprot),
        .s_axi_intr_awvalid (s_axi_intr_awvalid),
        .s_axi_intr_awready (s_axi_intr_awready),
        .s_axi_intr_wdata   (s_axi_intr_wdata),
        .s_axi_intr_wstrb   (s_axi_intr_wstrb),
        .s_axi_intr_wvalid  (s_axi_intr_wvalid),
        .s_axi_intr_wready  (s_axi_intr_wready),
        .s_axi_intr_bresp   (s_axi_intr_bresp),
        .s_axi_intr_bvalid  (s_axi_intr_bvalid),
        .s_axi_intr_bready  (s_axi_intr_bready),
        .s_axi_intr_araddr  (s_axi_intr_araddr),
        .s_axi_intr_arprot  (s_axi_intr_arprot),
        .s_axi_intr_arvalid (s_axi_intr_arvalid),
        .s_axi_intr_arready (s_axi_intr_arready),
        .s_axi_intr_rdata   (s_axi_intr_rdata),
        .s_axi_intr_rresp   (s_axi_intr_rresp),
        .s_axi_intr_rvalid  (s_axi_intr_rvalid),
        .s_axi_intr_rready  (s_axi_intr_rready),
        .irq                (irq)
    );

    always #5 s_axi_aclk = ~s_axi_aclk;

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

    task automatic axi_read(
        input  logic [3:0]  address,
        output logic [31:0] data
    );
        begin
            @(negedge s_axi_aclk);
            s_axi_araddr  = address;
            s_axi_arvalid = 1'b1;
            s_axi_rready  = 1'b1;

            wait (s_axi_arready == 1'b1);
            @(posedge s_axi_aclk);

            @(negedge s_axi_aclk);
            s_axi_arvalid = 1'b0;

            wait (s_axi_rvalid == 1'b1);
            data = s_axi_rdata;
            @(posedge s_axi_aclk);

            s_axi_rready = 1'b0;
        end
    endtask

    initial begin : stimulus
        logic [31:0] read_data;

        repeat (5) @(posedge s_axi_aclk);
        @(negedge s_axi_aclk);
        s_axi_aresetn = 1'b1;
        @(posedge s_axi_aclk);

        axi_write(CONTROL_ADDR,32'h00000001);

        wait (sx1278_reset == 1'b0);
        wait (sx1278_reset == 1'b1);

        sx1278_dio0 = 1'b1;
        repeat (4) @(posedge s_axi_aclk);
        axi_read(STATUS_ADDR,read_data);

        assert (read_data[0] == 1'b1)
            else $fatal(1,"La lectura AXI no refleja DIO0 en alto");

        $display("Reset y lectura AXI de DIO0 observados correctamente");
        $finish;
    end

endmodule
