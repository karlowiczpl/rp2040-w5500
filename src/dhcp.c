#include <stdint.h>
#include <string.h>

#include <pico/stdlib.h>

#include "w5500.h"
#include "w5500_defs.h"
#include "ethernet.h"
#include "dhcp.h"
#include "nvs.h"

static uint8_t *opt;
static uint16_t opt_index;

uint8_t dhcp_socket = 255;
uint8_t dhcp_try = 0;
uint32_t random_xid;

DHCP_ADDR_T dhcp_addr;
const char hostname[] = "GryfSmart PWM Module";

static uint64_t get_client_id(uint8_t* mac_address)
{
  uint64_t client_id;
  uint8_t* client_id_array = (uint8_t*)&client_id;

  client_id_array[0] = 0x01;
  memcpy(&client_id_array[1], mac_address, 6);

  return client_id;
}

static uint16_t get_dhcp_option(uint8_t* dhcp_rx, uint8_t option, uint16_t max_size)
{
  uint16_t counter = sizeof(DHCP_HEADER_T);

  while(counter < max_size)
  {
    if(dhcp_rx[counter] == option)    return counter;
    
    counter += ((dhcp_rx[counter + 1]) + 2);
  }

  return 0;
}

static void add_dhcp_option(uint8_t option_num, uint8_t size, uint8_t* data)
{
  opt[opt_index++] = option_num;
  opt[opt_index++] = size;

  for(uint8_t i = 0; i < size; i++)
  {
    opt[opt_index++] = data[i];
  }
}

void build_dhcp_discover(
  uint8_t* ethernet_tx,
  uint8_t* mac_addr,
  uint8_t* random_xid
)
{
  memset(ethernet_tx, 0, 310);

  DHCP_HEADER_T* dhcp_header = (DHCP_HEADER_T*)ethernet_tx;
  uint64_t client_id = get_client_id(mac_addr);

  dhcp_header->op = 0x01;
  dhcp_header->htype = 0x01;
  dhcp_header->hlen = 0x06;
  dhcp_header->flags = htons(0x8000);
  dhcp_header->magic_cookie = htonl(0x63825363);

  memcpy(&dhcp_header->xid, random_xid, 4);
  memcpy(dhcp_header->chaddr, mac_addr, 6);

  opt = ethernet_tx + sizeof(DHCP_HEADER_T);
  opt_index = 0;

  uint8_t requested_ip[4] = {192, 168, 40, 72};

  add_dhcp_option(DHCP_MESSAGE_TYPE_OPTION, 1, (uint8_t[]){DHCP_DISCOVER});
  add_dhcp_option(DHCP_CLIENT_ID_OPTION, 7, (uint8_t*)&client_id);
  add_dhcp_option(DHCP_HOSTNAME_OPTION, sizeof(hostname), (uint8_t*)hostname);
  add_dhcp_option(DHCP_PARAMETER_REQUEST_LIST_OPTION, 3, (uint8_t[]){1, 3, 6});
  add_dhcp_option(DHCP_REQUESTED_IP_OPTION, 4, requested_ip);

  opt[opt_index++] = DHCP_END_OPTION;
}

void build_dhcp_request(
  uint8_t* ethernet_tx,
  uint8_t* mac_addr,
  uint8_t* random_xid
)
{
  memset(ethernet_tx, 0, 310);
  
  DHCP_HEADER_T* dhcp_header = (DHCP_HEADER_T*)ethernet_tx;
  uint64_t client_id = get_client_id(mac_addr);

  dhcp_header->op = 0x01;
  dhcp_header->htype = 0x01;
  dhcp_header->hlen = 0x06;
  dhcp_header->flags = htons(0x8000);
  dhcp_header->magic_cookie = htonl(0x63825363);

  memcpy(&dhcp_header->xid, random_xid, 4);
  memcpy(dhcp_header->chaddr, mac_addr, 6);

  opt = ethernet_tx + sizeof(DHCP_HEADER_T);
  opt_index = 0;

  add_dhcp_option(DHCP_MESSAGE_TYPE_OPTION, 1, (uint8_t[]){DHCP_REQUEST});
  add_dhcp_option(DHCP_CLIENT_ID_OPTION, 7, (uint8_t*)&client_id);
  add_dhcp_option(DHCP_REQUESTED_IP_OPTION, 4, dhcp_addr.ip_addr);
  add_dhcp_option(DHCP_SERVER_IDENTIFIER_OPTION, 4, dhcp_addr.serwer_ip);

  opt[opt_index++] = DHCP_END_OPTION;
}

void initialise_socket_dhcp(uint8_t socket_num, uint8_t* mac_address)
{
  uint8_t ip[] = {0, 0, 0, 0};
  uint8_t descination_hardware_address[6] = {255, 255, 255, 255, 255, 255};

  wiznet_set_ip(ip);
  wiznet_set_mac_addr(mac_address);

  set_socket_mode(socket_num, SOCKET_MODE_UDP);
  set_socket_source_port(socket_num, 68);
  set_socket_destination_port(socket_num, 67);
  set_socket_destination_ip(socket_num, descination_hardware_address);
  set_socket_destination_hardware_address(socket_num, descination_hardware_address);

  init_the_socket_udp(socket_num);
}

static void process_dhcp_offer(DHCP_HEADER_T* dhcp_header, uint8_t* dhcp_rx)
{
  memcpy(dhcp_addr.ip_addr, dhcp_header->yiaddr, 4);
  memcpy(dhcp_addr.serwer_ip, dhcp_header->siaddr, 4);

  uint16_t i = get_dhcp_option(dhcp_rx, 1, 300);
  if(i)   memcpy(dhcp_addr.mask, &dhcp_rx[i + 2], 4);

  i = get_dhcp_option(dhcp_rx, 3, 300);
  if(i)   memcpy(dhcp_addr.gw_addr, &dhcp_rx[i + 2], 4);
}

static void process_dhcp_nac(DHCP_HEADER_T* dhcp_header, uint8_t* mac_addr)
{
  if(dhcp_header->xid == random_xid)
  {
    start_dhcp_negotiations(dhcp_socket, mac_addr, random_xid);
  }
}

uint8_t analyse_input_dhcp(uint8_t* dhcp_rx, uint16_t size, uint8_t* mac_addr)
{
  if(size < 236)    return false;

  DHCP_HEADER_T* dhcp_header = (DHCP_HEADER_T*)dhcp_rx;

  uint16_t index = get_dhcp_option(dhcp_rx, DHCP_MESSAGE_TYPE_OPTION, size);
  uint8_t message_type = dhcp_rx[index + 2]; 

  switch (message_type) 
  {
    case DHCP_OFFER:    
      if(dhcp_header->xid == random_xid)
      {
        process_dhcp_offer(dhcp_header, dhcp_rx);
        build_dhcp_request(ethernet_tx, mac_addr, (uint8_t*)&random_xid);

        wiznet_spi_write_tx_buf(dhcp_socket, 300);
        send(dhcp_socket);

        return true;
      }
    break;

    case DHCP_NAC:     process_dhcp_nac(dhcp_header, mac_addr);
    break;

    case DHCP_ACK:
      if(dhcp_header->xid == random_xid)
      {
        wiznet_set_ip(dhcp_addr.ip_addr);
        wiznet_set_sn(dhcp_addr.mask);
        wiznet_set_gw(dhcp_addr.gw_addr);
      }
    break;
  }

  return false;
}

static bool dhcp_discovery(uint8_t socket, uint8_t* mac_addr, uint32_t rand32)
{
  for(uint8_t i = 0; i < 3; i++)
  {
    build_dhcp_discover(ethernet_tx, mac_addr, (uint8_t*)&rand32);

    wiznet_spi_write_tx_buf(dhcp_socket, 300);
    send(dhcp_socket);

    uint16_t attempts = 4000;
    while(attempts--)
    {
      uint16_t size = read_udp(socket);
      if(size && analyse_input_dhcp(ethernet_rx, size, mac_addr))
      {
        return true;
      }

      sleep_ms(1);
    }
  }

  return false;
}

void static_address_initialise()
{
  wiznet_set_ip(nvs_storage.ip_addr);
  wiznet_set_gw(nvs_storage.gw_addr);
  wiznet_set_sn(nvs_storage.mask);
}

bool start_dhcp_negotiations(uint8_t socket, uint8_t* mac_addr, uint32_t rand32)
{
  random_xid = rand32;
  dhcp_socket = socket;

  if(!dhcp_discovery(socket, mac_addr, rand32))
  {
    static_address_initialise();
  }
}
