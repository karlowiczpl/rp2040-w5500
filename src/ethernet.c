#include <stdint.h>
#include <string.h>

#include <pico/stdlib.h>

#include "ethernet.h"

bool ethernet_is_connected()
{
  return (get_wiznet_phy_configuration() & 1);
}

bool init_the_socket(uint8_t socket_num)
{
  set_socket_command(socket_num, SOCKET_COMMAND_OPEN);

  for(uint16_t i = 0; i < 1000; i++)
  {
    if(get_socket_status(socket_num) == SOCKET_STATUS_INIT)    return true;

    sleep_ms(1);
  }

  return false;
}

bool set_socket_to_listen(uint8_t socket_num)
{
  set_socket_command(socket_num, SOCKET_COMMAND_LISTEN);

  for(uint16_t i = 0; i < 1000; i++)
  {
    if(get_socket_status(socket_num) == SOCKET_STATUS_LISTEN)    return true;

    sleep_ms(1);
  }

  return false;
}

bool send(uint8_t socket_num)
{
  if(get_socket_status(socket_num) == SOCKET_STATUS_ESTABILISHED)
  {
    uint16_t attempts = 1000;

    set_socket_command(socket_num, SOCKET_COMMAND_SEND);

    while(attempts--)
    {
      if(get_socket_command(socket_num) == 0)
      {
        return true;
      }

      sleep_us(10);
    }
  }

  return false;
}

uint16_t read(uint8_t socket_num)
{
  // uint16_t read_pointer = get_socket_rx_read_pointer(socket_num);
  // uint16_t mask = read_pointer & 2048;
  uint16_t size = get_socket_rx_size(socket_num);
  //
  // if((mask + size) > 2048)
  // {
  //   uint16_t first_part_size = (2048 - mask);
  //   uint16_t secount_part_size = size - first_part_size;
  //
  //   uint8_t temp_buf[first_part_size + 4];
  //
  //   wiznet_spi_read_rx_buf(
  //     socket_num, 
  //     first_part_size, 
  //     (temp_buf + 3)
  //   );
  //
  //   wiznet_spi_read_rx_buf(
  //     socket_num, 
  //     secount_part_size, 
  //     ethernet_rx
  //   );
  //
  //   for(uint8_t i = 0; i < first_part_size; i++)
  //   {
  //     ethernet_rx[i] = temp_buf[i + 3];
  //   }
  // }
  // else
  // {
    wiznet_spi_read_rx_buf(
      socket_num, 
      size,
      ethernet_rx
    );

    return size;
  // }
}

void write_hello_to_tx(uint8_t socket_num)
{
  char hello_text[] = "Hello World!\n\r";
  uint8_t len = sizeof(hello_text) - 1;

  memcpy(ethernet_tx, hello_text, len);

  wiznet_spi_write_tx_buf(socket_num, len);

  send(socket_num);
}

void set_socket_to_tcp_mode(uint8_t socket_num)
{
  set_socket_mode(socket_num, SOCKET_MODE_TCP);
}

bool socket_is_wait_closed(uint8_t socket_num)
{
  return (get_socket_status(socket_num) == SOCKET_STATUS_CLOSE_WAIT);
}
