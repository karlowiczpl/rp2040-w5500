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

bool init_the_socket_udp(uint8_t socket_num)
{
  set_socket_command(socket_num, SOCKET_COMMAND_OPEN);

  for(uint16_t i = 0; i < 1000; i++)
  {
    if(get_socket_status(socket_num) == SOCKET_STATUS_UDP)    return true;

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
  uint8_t socket_status = get_socket_status(socket_num);
  if(socket_status == SOCKET_STATUS_ESTABILISHED || socket_status == SOCKET_STATUS_UDP)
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
  uint16_t size = get_socket_rx_size(socket_num);

  wiznet_spi_read_rx_buf(
    socket_num, 
    size,
    ethernet_rx
  );

  return size;
}

#ifdef SUPPORT_UDP

UDP_HEADER_T udp_header;

uint16_t read_udp(uint8_t socket_num)
{
  uint16_t size = read(socket_num);
  if(size < 8) return 0;

  memcpy(&udp_header, ethernet_rx, 8);

  uint16_t payload_len = size - 8;

  memmove(ethernet_rx, ethernet_rx + 8, payload_len);

  return payload_len;
}

#endif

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
