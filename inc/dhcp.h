#pragma once

#include <stdint.h>
#include <stdbool.h>

#define DHCP_MAGIC_COOKIE 0x63825363

/*
*     DHCP OPTIONS
*/

#define DHCP_HOSTNAME_OPTION                  12
#define DHCP_MESSAGE_TYPE_OPTION              53
#define DHCP_REQUESTED_IP_OPTION              50
#define DHCP_PARAMETER_REQUEST_LIST_OPTION    55
#define DHCP_SERVER_IDENTIFIER_OPTION         54
#define DHCP_CLIENT_ID_OPTION                 61
#define DHCP_END_OPTION                       255

/*
*     DHCP MESSAGES TYPES
*/

#define DHCP_DISCOVER         1
#define DHCP_OFFER            2
#define DHCP_REQUEST          3
#define DHCP_ACK              5
#define DHCP_NAC              6

#define htons(x) __builtin_bswap16(x)
#define htonl(x) __builtin_bswap32(x)
#define ntohs(x) __builtin_bswap16(x)
#define ntohl(x) __builtin_bswap32(x)

typedef struct __attribute__((packed))
{
  uint8_t op;             // Message OP code
  uint8_t htype;          // Hardware address type
  uint8_t hlen;           // Hardware address length
  uint8_t hops;           // Clients hop counts
  uint32_t xid;           // Transaction IP
  uint16_t secs;          // The number of secouds since the client started
  uint16_t flags;         // DHCP Flags
  uint32_t ciaddr;        // Client ip address
  uint8_t yiaddr[4];      // Your ip address
  uint8_t siaddr[4];      // Server ip address
  uint8_t giaddr[4];      // Gateway ip address
  uint8_t chaddr[16];     // Client hardware address
  char sname[64];         // Opcionaly server name
  char file[128];         // Booting file name, using when booting computers over a network
  uint32_t magic_cookie;  // Special identifying value for DHCP protocool
}DHCP_HEADER_T;

typedef struct
{
  uint8_t ip_addr[4];
  uint8_t gw_addr[4];
  uint8_t serwer_ip[4];
  uint8_t mask[4];
}DHCP_ADDR_T;
extern DHCP_ADDR_T dhcp_addr;

static uint64_t get_client_id(uint8_t* mac_address);

static void add_dhcp_option(uint8_t option_num, uint8_t size, uint8_t* data);
static bool get_dhcp_opt(uint8_t option_index);

static void process_dhcp_offer(DHCP_HEADER_T* dhcp_header, uint8_t* dhcp_rx);
static void process_dhcp_nac(DHCP_HEADER_T* dhcp_header, uint8_t* mac_addr);

void build_dhcp_discover(uint8_t* ethernet_tx, uint8_t* mac_address, uint8_t* random_xid);
void build_dhcp_request(uint8_t* ethernet_tx, uint8_t* mac_addr, uint8_t* random_xid);

void initialise_socket_dhcp(uint8_t socket_num, uint8_t* mac_address);
bool start_dhcp_negotiations(uint8_t dhcp_socket, uint8_t* mac_addr, uint32_t rand32);

uint8_t analyse_input_dhcp(uint8_t* dhcp_rx, uint16_t size, uint8_t* mac_addr);
void static_address_initialise();
