#include <stdint.h>

#include "w5500.h"
#include "w5500_defs.h"

void wiznet_set_ip(uint8_t* ip_addr)
{
  set_common_reg32(
    _SIPR, 
    ip_addr
  );
}

void wiznet_set_sn(uint8_t* sn)
{
  set_common_reg32(
    _SUBR, 
    sn
  );
}

void wiznet_set_gw(uint8_t* gw_addr)
{
  set_common_reg32(
    _GAR, 
    gw_addr
  );
}

void wiznet_set_mac_addr(uint8_t* mac_addr)
{
  set_common_reg48(
    _SHAR, 
    mac_addr
  );
}

void set_wiznet_mode(uint8_t mode)
{
  set_common_reg8(
    _MR,
    mode
  );
}

uint8_t get_wiznet_mode()
{
  return get_common_reg8(
    _MR
  );
}

void set_wiznet_ir_low_level_timer(uint16_t intLevel)
{
  set_common_reg16(
    _INTLEVEL, 
    intLevel
  );
}

uint16_t get_wiznet_ir_low_level_timer()
{
  return get_common_reg16(
    _INTLEVEL
  );
}

void set_wiznet_interrupt(uint8_t interrupt)
{
  set_common_reg8(
    _IR, 
    interrupt
  );
}

uint8_t get_wiznet_interrupt()
{
  return get_common_reg8(
    _IR
  );
}

void set_wiznet_interrupt_mask(uint8_t interrupt_mask)
{
  set_common_reg8(
    _IMR, 
    interrupt_mask
  );
}

uint8_t get_wiznet_interrupt_mask()
{
  return get_common_reg8(
    _IMR
  );
}

void set_wiznet_socket_interrupt(uint8_t socket_interrupt)
{
  set_common_reg8(
    _SIR, 
    socket_interrupt
  );
}

uint8_t get_wiznet_socket_interrupt()
{
  return get_common_reg8(
    _SIR
  );
}

void set_wiznet_socket_interrupt_mask(uint8_t socket_interrupt_mask)
{
  set_common_reg8(
    _SIMR, 
    socket_interrupt_mask
  );
}

uint8_t get_wiznet_socket_interrupt_mask()
{
  return get_common_reg8(
    _SIMR
  );
}

void set_wiznet_retry_time(uint8_t retry_time)
{
  set_common_reg8(
    _RTR, 
    retry_time
  );
}

uint8_t get_wiznet_retry_time()
{
  return get_common_reg8(
    _RTR
  );
}

void set_wiznet_retry_count(uint8_t retry_count)
{
  set_common_reg8(
    _RCR, 
    retry_count
  );
}

uint8_t get_wiznet_retry_count()
{
  return get_common_reg8(
    _RCR
  );
}

void set_wiznet_ppp_link_control_protocol_timer(uint8_t register_value)
{
  set_common_reg8(
    _PTIMER, 
    register_value
  );
}

uint8_t get_wiznet_ppp_link_control_protocol_timer()
{
  return get_common_reg8(
    _PTIMER
  );
}

void set_wiznet_ppp_link_control_protocol_magic_number(uint8_t magic_number)
{
  set_common_reg8(
    _PMAGIC, 
    magic_number
  );
}

uint8_t get_wiznet_ppp_link_control_protocol_magic_number()
{
  return get_common_reg8(
    _PMAGIC
  );
}

void set_wiznet_phy_configuration(uint8_t phy_configuration)
{
  set_common_reg8(
    _PHYCFGR,
    phy_configuration
  );
}

uint8_t get_wiznet_phy_configuration()
{
  return get_common_reg8(
    _PHYCFGR
  );
}

uint8_t set_socket_mode(uint8_t socket_num, uint8_t socket_mode)
{
  set_socket_reg8(
    _Sn_MR,
    socket_num,
    socket_mode
  );
}

uint8_t get_socket_mode(uint8_t socket_num)
{
  return get_socket_reg8(
    _Sn_MR,
    socket_num
  );
}

uint8_t set_socket_command(uint8_t socket_num, uint8_t socket_command)
{
  set_socket_reg8(
    _Sn_CR,
    socket_num,
    socket_command
  );
}

uint8_t get_socket_command(uint8_t socket_num)
{
  return get_socket_reg8(
    _Sn_CR,
    socket_num
  );
}

uint8_t set_socket_interrupt(uint8_t socket_num, uint8_t socket_interrupt)
{
  set_socket_reg8(
    _Sn_IR,
    socket_num,
    socket_interrupt
  );
}

uint8_t get_socket_interrupt(uint8_t socket_num)
{
  return get_socket_reg8(
    _Sn_IR,
    socket_num
  );
}

uint8_t get_socket_status(uint8_t socket_num)
{
  return get_socket_reg8(
    _Sn_SR,
    socket_num
  );
}

void set_socket_source_port(uint8_t socket_num, uint16_t source_port)
{
  set_socket_reg16(
    _Sn_PORT,
    socket_num,
    source_port 
  );
}

uint16_t get_socket_source_port(uint8_t socket_num)
{
  return get_socket_reg16(
    _Sn_PORT,
    socket_num
  );
}

void set_socket_rx_buf_size(uint8_t socket_num, uint8_t size)
{
  set_socket_reg8(
    _Sn_RXBUF_SIZE,
    socket_num,
    size
  );
}

uint8_t get_socket_rx_buf_size(uint8_t socket_num)
{
  return get_socket_reg8(
    _Sn_RXBUF_SIZE,
    socket_num
  );
}

void set_socket_tx_buf_size(uint8_t socket_num, uint8_t size)
{
  set_socket_reg8(
    _Sn_TXBUF_SIZE,
    socket_num,
    size
  );
}

uint8_t get_socket_tx_buf_size(uint8_t socket_num)
{
  return get_socket_reg8(
    _Sn_TXBUF_SIZE,
    socket_num
  );
}

uint16_t get_socket_tx_read_pointer(uint8_t socket_num)
{
  return get_socket_reg16(
    _Sn_TX_RD, 
    socket_num
  );
}

void set_socket_tx_write_pointer(uint8_t socket_num, uint16_t write_pointer)
{
  set_socket_reg16(
    _Sn_TX_WR,
    socket_num, 
    write_pointer
  );
}

uint16_t get_socket_tx_write_pointer(uint8_t socket_num)
{
  return get_socket_reg16(
    _Sn_TX_WR, 
    socket_num
  );
}

uint16_t get_socket_rx_size(uint8_t socket_num)
{
  uint16_t first_size, secound_size;
  do
  {
    first_size = get_socket_reg16(
      _Sn_RX_RSR, 
      socket_num
    );
    secound_size = get_socket_reg16(
      _Sn_RX_RSR, 
      socket_num
    );
  }
  while(first_size != secound_size);

  return first_size;
}

void set_socket_rx_read_pointer(uint8_t socket_num, uint16_t data_pointer)
{
  set_socket_reg16(
    _Sn_RX_RD, 
    socket_num, 
    data_pointer
  );
}

uint16_t get_socket_rx_read_pointer(uint8_t socket_num)
{
  return get_socket_reg16(
    _Sn_RX_RD, 
    socket_num
  );
}

uint16_t get_socket_rx_write_pointer(uint8_t socket_num)
{
  return get_socket_reg16(
    _Sn_RX_WR, 
    socket_num
  );
}

void set_socket_destination_port(uint8_t socket_num, uint16_t descination_port)
{
  set_socket_reg16(
    _Sn_DPORT, 
    socket_num, 
    descination_port
  );
}

uint16_t get_socket_destination_port(uint8_t socket_num)
{
  return get_socket_reg16(
    _Sn_DPORT, 
    socket_num
  );
}

void set_socket_destination_ip(uint8_t socket_num, uint8_t* ip)
{
  for(uint8_t i = 0; i < 4; i++)
  {
    set_socket_reg8(
      _Sn_DIPR + i, 
      socket_num, 
      ip[i]
    );
  }
}

void set_socket_destination_hardware_address(uint8_t socket_num, uint8_t* hardware_address)
{
  for(uint8_t i = 0; i < 6; i++)
  {
    set_socket_reg8(
      _Sn_DHAR + i,
      socket_num,
      hardware_address[i]
    );
  }
}
