#pragma once

#include <stdint.h>
#include <stdbool.h>

#include "w5500.h"
#include "w5500_defs.h"

void write_hello_to_tx(uint8_t socket_num);

bool ethernet_is_connected();
bool socket_is_wait_closed(uint8_t socket_num);

/*
*     SOCKET OPERATIONS
*
*     false -> ERROR APPEARED
*     true  -> ALL IS OK!
*/

bool init_the_socket(uint8_t socket_num);
bool set_socket_to_listen(uint8_t socket_num);
bool send(uint8_t socket_num);
uint16_t read(uint8_t socket_num);

void set_socket_to_tcp_mode(uint8_t socket_num);
