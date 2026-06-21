#pragma once

#include <stdint.h>

/*      SPI CONFIGURATION       */
#define SPI_ID spi0
#define SPI_BAUDRATE 20 * 1000 * 1000 // 20MHz
// #define SPI_RX_PIN 16
// #define SPI_TX_PIN 19
// #define SPI_CLK_PIN 18
// #define SPI_CS_PIN 17

#define SPI_RX_PIN 0
#define SPI_TX_PIN 3
#define SPI_CLK_PIN 2
#define SPI_CS_PIN 1

extern uint8_t* ethernet_tx;
extern uint8_t* ethernet_rx;

/*      HARDWARE        */
void wiznet_hw_init();

/*      HARDWARE ADDRESSING       */
void wiznet_set_ip(uint8_t* ip_addr);
void wiznet_set_sn(uint8_t* sn);
void wiznet_set_gw(uint8_t* gw_addr);
void wiznet_set_mac_addr(uint8_t* mac_addr);

/*      OPERATION ON REGISTERS      */

uint8_t get_common_reg8(uint16_t reg);
uint16_t get_common_reg16(uint16_t reg);
void get_common_reg48(uint16_t reg);
uint8_t get_socket_reg8(uint16_t reg, uint8_t socket_num);
uint16_t get_socket_reg16(uint16_t reg, uint8_t socket_num);

void set_common_reg8(uint16_t reg, uint8_t data);
void set_common_reg16(uint16_t reg, uint16_t data);
void set_common_reg32(uint16_t reg, uint8_t* data);
void set_common_reg48(uint16_t reg, uint8_t* data);
void set_socket_reg8(uint16_t reg, uint8_t socket_num, uint8_t data);
void set_socket_reg16(uint16_t reg, uint8_t socket_num, uint16_t data);

void wiznet_spi_write_tx_buf(uint8_t socket_num, uint16_t len);
void wiznet_spi_read_rx_buf(uint8_t socket_num, uint16_t len, uint8_t* destination);

/*      COMMON REGISTER     */

void wiznet_set_ip(uint8_t* ip_addr);
void wiznet_set_sn(uint8_t* sn);
void wiznet_set_gw(uint8_t* gw_addr);
void wiznet_set_mac_addr(uint8_t* mac_addr);

void set_wiznet_mode(uint8_t mode);
uint8_t get_wiznet_mode();

void set_wiznet_ir_low_level_timer(uint16_t intLevel);
uint16_t get_wiznet_ir_low_level_timer();
void set_wiznet_interrupt(uint8_t interrupt);
uint8_t get_wiznet_interrupt();
void set_wiznet_interrupt_mask(uint8_t interrupt_mask);
uint8_t get_wiznet_interrupt_mask();
void set_wiznet_socket_interrupt(uint8_t socket_interrupt);
uint8_t get_wiznet_socket_interrupt();
void set_wiznet_socket_interrupt_mask(uint8_t socket_interrupt_mask);
uint8_t get_wiznet_socket_interrupt_mask();

void set_wiznet_retry_time(uint8_t retry_time);
uint8_t get_wiznet_retry_time();
void set_wiznet_retry_count(uint8_t retry_count);
uint8_t get_wiznet_retry_count();

void set_wiznet_ppp_link_control_protocol_timer(uint8_t register_value);
uint8_t get_wiznet_ppp_link_control_protocol_timer();
void set_wiznet_ppp_link_control_protocol_magic_number(uint8_t magic_number);
uint8_t get_wiznet_ppp_link_control_protocol_magic_number();

void set_wiznet_phy_configuration(uint8_t phy_configuration);
uint8_t get_wiznet_phy_configuration();

/*      SOCKET REGISTER     */

uint8_t set_socket_mode(uint8_t socket_num, uint8_t socket_mode);
uint8_t get_socket_mode(uint8_t socket_num);
uint8_t set_socket_command(uint8_t socket_num, uint8_t socket_command);
uint8_t get_socket_command(uint8_t socket_num);
uint8_t set_socket_interrupt(uint8_t socket_num, uint8_t socket_interrupt);
uint8_t get_socket_interrupt(uint8_t socket_num);
uint8_t get_socket_status(uint8_t socket_num);

void set_socket_source_port(uint8_t socket_num, uint16_t source_port);
uint16_t get_socket_source_port(uint8_t socket_num);

void set_socket_rx_buf_size(uint8_t socket_num, uint8_t size);
uint8_t get_socket_rx_buf_size(uint8_t socket_num);
void set_socket_tx_buf_size(uint8_t socket_num, uint8_t size);
uint8_t get_socket_tx_buf_size(uint8_t socket_num);

uint16_t get_socket_tx_read_pointer(uint8_t socket_num);
void set_socket_tx_write_pointer(uint8_t socket_num, uint16_t write_pointer);
uint16_t get_socket_tx_write_pointer(uint8_t socket_num);

uint16_t get_socket_rx_size(uint8_t socket_num);
void set_socket_rx_read_pointer(uint8_t socket_num, uint16_t data_pointer);
uint16_t get_socket_rx_read_pointer(uint8_t socket_num);
uint16_t get_socket_rx_write_pointer(uint8_t socket_num);

void set_socket_destination_port(uint8_t socket_num, uint16_t descination_port);
uint16_t get_socket_destination_port(uint8_t socket_num);
void set_socket_destination_ip(uint8_t socket_num, uint8_t* ip);
void set_socket_destination_hardware_address(uint8_t socket_num, uint8_t* hardware_address);
