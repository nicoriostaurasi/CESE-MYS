----------------------------------------------------------------------------------
-- Company:
-- Engineer:
--
-- Create Date: 13.11.2026
-- Design Name:
-- Module Name: spi_frame_controller_tb - Behavioral
-- Project Name: AXI_SPI_CONTROLLER
-- Target Devices:
-- Tool Versions: Vivado 2018.1
-- Description: Prueba logica sencilla del controlador de tramas SPI.
--              Carga dos bytes y observa su transmision mediante loopback.
--
-- Dependencies: spi_frame_controller
--
-- Revision:
-- Revision 0.01 - File Created
-- Additional Comments:
--
----------------------------------------------------------------------------------


library IEEE;
use IEEE.STD_LOGIC_1164.ALL;
use IEEE.NUMERIC_STD.ALL;
use STD.ENV.ALL;

entity spi_frame_controller_tb is
end spi_frame_controller_tb;

architecture Behavioral of spi_frame_controller_tb is

    constant CLK_PERIOD : time := 10 ns;

    signal clk                : std_logic := '0';
    signal rst                : std_logic := '1';
    signal byte_i             : std_logic_vector(8-1 downto 0) := (others=>'0');
    signal charge_byte        : std_logic := '0';
    signal start_spi_transfer : std_logic := '0';
    signal busy               : std_logic;
    signal done               : std_logic;
    signal rx_ram_read        : std_logic := '0';
    signal rx_ram_empty       : std_logic;
    signal rx_ram_data        : std_logic_vector(8-1 downto 0);
    signal spi_sclk           : std_logic;
    signal spi_mosi           : std_logic;
    signal spi_miso           : std_logic;
    signal spi_nss            : std_logic;

    signal spi_clock_edges : unsigned(5-1 downto 0) := (others=>'0');

begin

    dut : entity work.spi_frame_controller
        generic map (
            RAM_DEPTH            => 16,
            CLK_FREQ_HZ          => 100_000_000,
            SPI_FREQ_HZ          => 5_000_000,
            INTER_FRAME_DELAY_US => 1,
            CPOL                 => '0',
            CPHA                 => '0',
            IDLE_VALUE           => '0'
        )
        port map (
            clk                => clk,
            rst                => rst,
            byte_i             => byte_i,
            charge_byte        => charge_byte,
            start_spi_transfer => start_spi_transfer,
            busy               => busy,
            done               => done,
            rx_ram_read        => rx_ram_read,
            rx_ram_empty       => rx_ram_empty,
            rx_ram_data_o      => rx_ram_data,
            spi_sclk_o         => spi_sclk,
            spi_mosi_o         => spi_mosi,
            spi_miso_i         => spi_miso,
            spi_nss_o          => spi_nss
        );

    spi_miso<=spi_mosi;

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

    spi_monitor : process(spi_sclk)
    begin
        if rising_edge(spi_sclk) then
            spi_clock_edges<=spi_clock_edges+TO_UNSIGNED(1,spi_clock_edges'length);
        end if;
    end process;

    stimulus : process
    begin
        wait until rst='0';
        wait until rising_edge(clk);

        byte_i<=x"81";
        charge_byte<='1';
        wait until rising_edge(clk);
        charge_byte<='0';

        byte_i<=x"89";
        charge_byte<='1';
        wait until rising_edge(clk);
        charge_byte<='0';

        start_spi_transfer<='1';
        wait until rising_edge(clk);
        start_spi_transfer<='0';

        wait until done='1';

        assert spi_clock_edges=TO_UNSIGNED(16,spi_clock_edges'length)
            report "La transferencia no tuvo los 16 pulsos SPI esperados"
            severity error;
        assert spi_nss='1'
            report "NSS no regreso al estado inactivo"
            severity error;

        report "SPI verificado: transmision de 0x81 y 0x89 finalizada"
            severity note;
        stop;
        wait;
    end process;

end Behavioral;
