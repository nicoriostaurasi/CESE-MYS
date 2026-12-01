----------------------------------------------------------------------------------
-- Company:
-- Engineer:
--
-- Create Date: 13.11.2026
-- Design Name:
-- Module Name: sx1278_gpio_controller_tb - Behavioral
-- Project Name: AXI_LORA_GPIO_CONTROLLER
-- Target Devices:
-- Tool Versions: Vivado 2018.1
-- Description: Prueba logica sencilla de las señales auxiliares del SX1278.
--              Comprueba sincronizacion de DIO0 y reset fisico temporizado.
--
-- Dependencies: sx1278_gpio_controller
--
-- Revision:
-- Revision 0.01 - File Created
-- Additional Comments:
--
----------------------------------------------------------------------------------


library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use STD.ENV.ALL;

entity sx1278_gpio_controller_tb is
end sx1278_gpio_controller_tb;

architecture Behavioral of sx1278_gpio_controller_tb is

    constant CLK_PERIOD : time := 10 ns;

    signal clk                      : std_logic := '0';
    signal rst                      : std_logic := '1';
    signal peripheral_reset_request : std_logic := '0';
    signal event_clear              : std_logic := '0';
    signal sx1278_dio0              : std_logic := '0';
    signal sx1278_reset             : std_logic;
    signal dio0_level               : std_logic;
    signal event_pending            : std_logic;
    signal reset_active             : std_logic;
    signal interrupt                : std_logic;

begin

    dut : entity work.sx1278_gpio_controller
        generic map (
            CLK_FREQ_HZ  => 100_000,
            RESET_TIME_MS => 1
        )
        port map (
            clk                        => clk,
            rst                        => rst,
            peripheral_reset_request_i => peripheral_reset_request,
            event_clear_i              => event_clear,
            sx1278_dio0_i              => sx1278_dio0,
            sx1278_reset_o             => sx1278_reset,
            dio0_level_o               => dio0_level,
            event_pending_o            => event_pending,
            reset_active_o             => reset_active,
            interrupt_o                => interrupt
        );

    clk_process : process
    begin
        clk<='0';
        wait for CLK_PERIOD/2;
        clk<='1';
        wait for CLK_PERIOD/2;
    end process;

    reset_process : process
    begin
        rst<='1';
        wait for 5*CLK_PERIOD;
        rst<='0';
        wait;
    end process;

    stimulus : process
    begin
        wait until rst='0';

        -- DIO0 atraviesa el sincronizador y se expone por nivel.
        sx1278_dio0<='1';
        wait for 4*CLK_PERIOD;
        assert dio0_level='1'
            report "DIO0 no fue sincronizada en nivel alto"
            severity error;
        assert event_pending='1' and interrupt='1'
            report "El evento DIO0 no fue retenido"
            severity error;

        sx1278_dio0<='0';
        event_clear<='1';
        wait until rising_edge(clk);
        event_clear<='0';

        -- Una solicitud de un ciclo produce el reset fisico activo en bajo.
        peripheral_reset_request<='1';
        wait until rising_edge(clk);
        peripheral_reset_request<='0';
        wait for 1 ns;
        assert sx1278_reset='0' and reset_active='1'
            report "El reset fisico del SX1278 no se activo"
            severity error;

        wait until sx1278_reset='1';
        assert reset_active='0'
            report "El reset temporizado no finalizo"
            severity error;

        report "GPIO verificado: DIO0 y reset temporizado correctos"
            severity note;
        stop;
        wait;
    end process;

end Behavioral;
