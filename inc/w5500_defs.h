#pragma once

/*
*     HARDWARE ADDRESS
*/

#define WIZNET_READ_COMMON_REGISTER     0x00
#define WIZNET_WRITE_COMMON_REGISTER    0x04

#define SOCK_REG_BSB(socket) ((1 + (4 * socket)) << 3)
#define SOCK_REG_READ(socket)  (0x00 | SOCK_REG_BSB(socket))
#define SOCK_REG_WRITE(socket) (0x04 | SOCK_REG_BSB(socket))

#define SOCK_RX_READ(socket) ((0x03 + (4 * socket)) << 3)

#define SOCK_TX_WRITE(socket) ((0x02 + (4 * socket)) << 3) | 0x04

/*
*     IP ADDRESSING
*/

#define _MR        0x0000    //MODE REGISTER
#define _GAR       0x0001    //GATEWAY ADDRESS
#define _SUBR      0x0005    //SUBNET MASK ADDRESS
#define _SHAR      0x0009    //SOURCE HARDWARE ADDRESS
#define _SIPR      0x000F    //SOURCE IP ADDRESS

/*
*       COMMON REGISTER ADDRESSING
*/

#define _INTLEVEL   0x0013   //INTERRUPT LOW LEVEL TIMER
#define _IR         0x0015   //INTERRUPT
#define _IMR        0x0016   //INTERRUPT MASK
#define _SIR        0x0017   //SOCKET INTERRUPT
#define _SIMR       0x0018   //SOCKET INTERRUPT MASK
#define _RTR        0x0019   //RETRY TIME
#define _RCR        0x001B   //RETRY COUNT
#define _PTIMER     0x001C   //PPP LINK CONTROL PROTOCOL REQUEST TIMER REGISTER
#define _PMAGIC     0x001D   //PPP LINK CONTROL PROTOCOL REQUEST MAGIC NUMBER
#define _PHYCFGR    0x002E   //PHY CONFIGURATION


/*
*       SOCKET REGISTERS ADDRESSING
*/

#define _Sn_MR      0x0000    // SOCKET N MODE
#define _Sn_CR      0x0001    // SOCKET N COMMAND
#define _Sn_IR      0x0002    // SOCKET N INTERRUPT
#define _Sn_SR      0x0003    // SOCKET N STATUS

#define _Sn_PORT    0x0004    // SOCKET N SOURCE PORT
#define _Sn_DHAR   0x0006    // SOCKET N DESTINATION HARDWARE ADDRESS
#define _Sn_DIPR   0x000C    // SOCKET N DESTINATION IP ADDRESS
#define _Sn_DPORT  0x0010     // SOCKET N DESTINATION PORT
#define _Sn_MSSR   0x0012     // SOCKET N MAXIMUM SEGMENT SIZE
#define _Sn_TOS     0x0015    // SOCKET N IP TOS
#define _Sn_TTL     0x0016    // SOCKET N IP TTL
#define _Sn_RXBUF_SIZE 0x001E // SOCKET N RECEIVE BUFFER SIZE
#define _Sn_TXBUF_SIZE 0x001F
#define _Sn_TX_FSR 0x0020     // SOCKET N TX FREE SIZE
#define _Sn_TX_RD  0x0022     // SOCKET N TX READ POINTER
#define _Sn_TX_WR  0x0024     // SOCKET N TX WRITE POINTER
#define _Sn_RX_RSR 0x0026     // SOCKET N RX RECEIVED SIZE
#define _Sn_RX_RD  0x0028     // SOCKET N RX READ POINTER
#define _Sn_RX_WR  0x002A     // SOCKET N RX WRITE POINTER
#define _Sn_IMR     0x002C    // SOCKET N INTERRUPT MASK
#define _Sn_FRAG   0x002D     // SOCKET N FRAGMENT OFFSET IN IP HEADER
#define _Sn_KPALVTR 0x002F    // SOCKET N KEEP ALIVE TIMER

/*      
*    SOCKET MODES      
*/

#define SOCKET_MODE_CLOSE   0x00
#define SOCKET_MODE_TCP     0x01
#define SOCKET_MODE_UDP     0x02
#define SOCKET_MODE_MACRAW  0x04

#define SOCKET_MODE_MULTICASTING_MASK (1 << 7)
#define SOCKET_MODE_BROADCAST_MASK    (1 << 6)
#define SOCKET_MODE_NO_DELAY_MASK     (1 << 5)
#define SOCKET_MODE_UNICAST_MASK      (1 << 4)

/*
*     SOCKET STATUS
*/

#define SOCKET_STATUS_CLOSED          0x01
#define SOCKET_STATUS_INIT            0x13
#define SOCKET_STATUS_LISTEN          0x14
#define SOCKET_STATUS_ESTABILISHED    0x17
#define SOCKET_STATUS_CLOSE_WAIT      0x1C
#define SOCKET_STATUS_UDP             0x22
#define SOCKET_STATUS_MACRAW          0x42
#define SOCKET_STATUS_SYNSET          0x15
#define SOCKET_STATUS_SYNRECV         0x16
#define SOCKET_STATUS_FIN_WAIT        0x18
#define SOCKET_STATUS_CLOSING         0x1A
#define SOCKET_STATUS_TIME_WAIT       0x1B
#define SOCKET_STATUS_LAST_ACK        0x1D

/*
*     SOCKET COMMAND
*/

#define SOCKET_COMMAND_OPEN           0x01
#define SOCKET_COMMAND_LISTEN         0x02
#define SOCKET_COMMAND_CONNECT        0x04
#define SOCKET_COMMAND_DISCON         0x08
#define SOCKET_COMMAND_CLOSE          0x10
#define SOCKET_COMMAND_SEND           0x20
#define SOCKET_COMMAND_SEND_MAC       0x21
#define SOCKET_COMMAND_SEND_KEEP      0x22
#define SOCKET_COMMAND_RECV           0x40
