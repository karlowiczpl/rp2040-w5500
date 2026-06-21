#include <stdio.h>
#include <string.h>

#include "pico/stdlib.h"

#include "w5500.h"
#include "w5500_defs.h"

#include "ethernet.h"

#define LED_PIN 15

bool programing = false;
uint32_t lines_count = 0;

int main()
{
  stdio_init_all();

  gpio_init(LED_PIN);
  gpio_set_dir(LED_PIN, GPIO_OUT);
  gpio_put(LED_PIN, 0);

  wiznet_hw_init();

  sleep_ms(2000);

  uint8_t ip_addr[] = {192, 168, 40, 97};
  uint8_t mask[] = {255, 255, 255, 0};
  uint8_t gw_addr[] = {192, 168, 40, 1};
  uint8_t mac_addr[] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xAB};

  wiznet_set_ip(ip_addr);
  wiznet_set_gw(gw_addr);
  wiznet_set_sn(mask);
  wiznet_set_mac_addr(mac_addr);

  set_socket_mode(0, SOCKET_MODE_TCP);
  set_socket_source_port(0, 4210);

  init_the_socket(0);
  if(set_socket_to_listen(0))   printf("SOCKET USTAWIONY W TRYB SLUCHANIA\n\r");

  while(1)
  {
    uint16_t read_size = read(0);

    if(read_size)
    {
      for(uint8_t i = 0; i < read_size; i++)
      {
        printf("%c", ethernet_rx[i]);
      }

      printf("RX_BUF_SIZE: %d, READ_POINTER: %d, WRITE_POINTER: %d\n",
             get_socket_rx_size(0),
             get_socket_rx_read_pointer(0),
             get_socket_rx_write_pointer(0)
      );

      memcpy(ethernet_tx, ethernet_rx, read_size);

      wiznet_spi_write_tx_buf(0, read_size);
      send(0);
    }

    if(socket_is_wait_closed(0))
    {
      init_the_socket(0);
      if(set_socket_to_listen(0))   printf("SOCKET USTAWIONY W TRYB SLUCHANIA\n\r");
    }
  }
}
