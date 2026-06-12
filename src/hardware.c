#include <pico/stdlib.h>

#include <hardware/spi.h>

#include "w5500.h"
#include "w5500_defs.h"

uint8_t rx_configuration_buf[5];
uint8_t tx_configuration_buf[5];

uint8_t spi_tx[2048];
uint8_t spi_rx[2048];

uint8_t* ethernet_tx = &(spi_tx[3]);
uint8_t* ethernet_rx = &(spi_rx[3]);

static uint8_t wiznet_spi_write8(uint16_t address, uint8_t control_phase, uint8_t data);
static uint16_t wiznet_spi_write16(uint16_t address, uint8_t control_phase, uint16_t data);
static void wiznet_spi_write(uint16_t address, uint8_t control_phase, uint8_t* data, uint8_t length);

void wiznet_hw_init()
{
  gpio_init(SPI_CS_PIN);
  gpio_set_dir(SPI_CS_PIN, GPIO_OUT);
  gpio_put(SPI_CS_PIN, 1);

  spi_init(SPI_ID, SPI_BAUDRATE);
  spi_set_format(SPI_ID, 8, SPI_CPOL_0, SPI_CPHA_0, SPI_MSB_FIRST);
  gpio_set_function(SPI_RX_PIN, GPIO_FUNC_SPI);
  gpio_set_function(SPI_TX_PIN, GPIO_FUNC_SPI);
  gpio_set_function(SPI_CLK_PIN, GPIO_FUNC_SPI);
}

uint8_t get_common_reg8(uint16_t reg)
{
  return wiznet_spi_write8(
    reg,
    WIZNET_READ_COMMON_REGISTER,
    0xFF
  );
}

uint16_t get_common_reg16(uint16_t reg)
{
  return wiznet_spi_write16(
    reg,
    WIZNET_READ_COMMON_REGISTER,
    0xFFFF
  );
}

void set_common_reg8(uint16_t reg, uint8_t data)
{
  wiznet_spi_write8(
    reg, 
    WIZNET_WRITE_COMMON_REGISTER, 
    data
  );
}

void set_common_reg16(uint16_t reg, uint16_t data)
{
  wiznet_spi_write16(
    reg, 
    WIZNET_WRITE_COMMON_REGISTER, 
    data
  );
}

void set_common_reg32(uint16_t reg, uint8_t* data) 
{
  wiznet_spi_write(
    reg, 
    WIZNET_WRITE_COMMON_REGISTER, 
    data, 
    4
  );
}

void set_common_reg48(uint16_t reg, uint8_t* data) 
{
  wiznet_spi_write(
    reg, 
    WIZNET_WRITE_COMMON_REGISTER, 
    data, 
    6
  );
}

void set_socket_reg8(uint16_t reg, uint8_t socket_num, uint8_t data)
{
  wiznet_spi_write8(
    reg, 
    SOCK_REG_WRITE(socket_num), 
    data
  );
}

void set_socket_reg16(uint16_t reg, uint8_t socket_num, uint16_t data)
{
  wiznet_spi_write16(
    reg, 
    SOCK_REG_WRITE(socket_num), 
    data
  );
}

uint8_t get_socket_reg8(uint16_t reg, uint8_t socket_num)
{
  return wiznet_spi_write8(
    reg, 
    SOCK_REG_READ(socket_num), 
    0xFF
  );
}

uint16_t get_socket_reg16(uint16_t reg, uint8_t socket_num)
{
  return wiznet_spi_write16(
    reg, 
    SOCK_REG_READ(socket_num), 
    0xFFFF
  );
}

void wiznet_spi_write_tx_buf(uint8_t socket_num, uint16_t len)
{
  uint16_t tx_write_ptr = get_socket_tx_write_pointer(socket_num);

  spi_tx[0] = (tx_write_ptr >> 8) & 0xFF;
  spi_tx[1] = tx_write_ptr & 0xFF;
  spi_tx[2] = SOCK_TX_WRITE(socket_num);

  gpio_put(SPI_CS_PIN, 0);
  spi_write_read_blocking(SPI_ID, spi_tx, spi_rx, 3 + len);
  gpio_put(SPI_CS_PIN, 1);

  set_socket_tx_write_pointer(socket_num, tx_write_ptr + len);
}

void wiznet_spi_read_rx_buf(uint8_t socket_num, uint16_t len, uint8_t* destination)
{
  uint16_t read_pointer = get_socket_rx_read_pointer(socket_num);

  spi_tx[0] = (read_pointer >> 8) & 0xFF;
  spi_tx[1] = read_pointer & 0xFF;
  spi_tx[2] = SOCK_RX_READ(socket_num);
  
  gpio_put(SPI_CS_PIN, 0);
  spi_write_read_blocking(SPI_ID, spi_tx, (destination - 3), 3 + len);
  gpio_put(SPI_CS_PIN, 1);

  set_socket_rx_read_pointer(socket_num, (read_pointer + len));
  set_socket_command(socket_num, SOCKET_COMMAND_RECV);
}

static uint8_t wiznet_spi_write8(uint16_t address, uint8_t control_phase, uint8_t data)
{
  tx_configuration_buf[0] = (address >> 8) & 0xFF;
  tx_configuration_buf[1] = address & 0xFF;
  tx_configuration_buf[2] = control_phase;
  tx_configuration_buf[3] = data;
  
  gpio_put(SPI_CS_PIN, 0);
  spi_write_read_blocking(SPI_ID, tx_configuration_buf, rx_configuration_buf, 4);
  gpio_put(SPI_CS_PIN, 1);

  return rx_configuration_buf[3];
}

static uint16_t wiznet_spi_write16(uint16_t address, uint8_t control_phase, uint16_t data)
{
  tx_configuration_buf[0] = (address >> 8) & 0xFF;
  tx_configuration_buf[1] = address & 0xFF;
  tx_configuration_buf[2] = control_phase;
  tx_configuration_buf[3] = (data >> 8) & 0xFF;
  tx_configuration_buf[4] = data & 0xFF;
  
  gpio_put(SPI_CS_PIN, 0);
  spi_write_read_blocking(SPI_ID, tx_configuration_buf, rx_configuration_buf, 5);
  gpio_put(SPI_CS_PIN, 1);

  return ((uint16_t)rx_configuration_buf[3] << 8) | rx_configuration_buf[4];
}

static void wiznet_spi_write(uint16_t address, uint8_t control_phase, uint8_t* data, uint8_t length)
{
  spi_tx[0] = (address >> 8) & 0xFF;
  spi_tx[1] = address & 0xFF;
  spi_tx[2] = control_phase;
  for(uint8_t i = 0; i < length; i++)
  {
    spi_tx[3 + i] = data[i];
  }
  
  gpio_put(SPI_CS_PIN, 0);
  spi_write_read_blocking(SPI_ID, spi_tx, spi_rx, 3 + length);
  gpio_put(SPI_CS_PIN, 1);
}
