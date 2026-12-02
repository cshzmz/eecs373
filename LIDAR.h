#ifndef LIDAR_H
#define LIDAR_H

#include "xmc_uart.h"
#include "stdint.h"
#include "UART.h"

#define LIDAR_UART_CH XMC_USIC0_CH1

#define RQ_START_FLAG 0xa5

#define COMMAND 0x02

// response descriptor send mode
#define SEND_MODE_SINGLE_SINGLE 0x00
#define SEND_MODE_SINGLE_MULT   0x01


// request types
#define RQ_STOP       0x25
#define RQ_RESET      0x40
#define RQ_SCAN       0x20
#define RQ_EXP_SCAN   0x82
#define RQ_FORCE_SCAN 0x21

// info request returned this:
// 0xa55a
// 14000000
// 04

// 18
// 1d
// 01
// 07
// <- baa9edf9c7e29bcea7e39ef22a7a4304
#define RQ_INFO       0x50
#define RQ_HEALTH     0x52
#define RQ_SAMPLERATE 0x59
#define RQ_CONFIG     0x84

// scan mode configuration entries
#define NUM_SCAN_MODES  0x70
#define US_PER_SAMPLE   0x71
#define MAX_DISTANCE    0x74
#define ANS_TYPE        0x75
#define TYPICAL_MODE    0x7c
#define MODE_NAME       0x7f


#define PAYLOAD_MAX_LENGTH 256
#define MAX_RPL_DATA_PACKETS 800

typedef enum
{
  INIT,
  L_IDLE,
  TIMEOUT,
  STOP,
  SCAN,
  PROC,
  PROTSTOP
} RPL_state_t;

typedef struct rplidar_request_packet
{
  uint8_t start;
  uint8_t command;
  // uint8_t payload_size;
  // uint8_t payload[PAYLOAD_MAX_LENGTH];
  // uint8_t checksum;
} RPL_RQ_PKT;

typedef struct rplidar_response_descriptor
{
  uint8_t flag1;
  uint8_t flag2;
  uint32_t data; //last 2 bits are send mode
  uint8_t data_type;
} RPL_RP_DESC;

typedef struct rplidar_data_packet
{
  // this is for a standard scan request

  // q[0] = S, q[1] = !S, S = start flag of new scan, when new 360 deg scan
  // quality[7:1] is strength of reflected beam
  uint8_t quality;
  // lower_angle[0] = check bit, always 1
  uint8_t lower_angle;
  uint8_t upper_angle;
  uint8_t lower_distance;
  uint8_t upper_distance;
} RPL_DATA_PACKET;

typedef struct lidar_data_packet
{
  uint8_t quality;
  uint16_t distance;
  float angle;
} LIDAR_DATA_PACKET_t;

typedef enum{
  GOOD,
  WARNING,
  ERROR
} RPL_Health;

static RPL_state_t RPL_state;

static volatile uint8_t RPL_is_data_ready;
static volatile uint8_t descriptor;
static volatile uint16_t RPL_num_data_packets;
static volatile uint32_t RPL_array_index;
static volatile uint8_t RPL_raw_data[MAX_RPL_DATA_PACKETS * sizeof(RPL_DATA_PACKET)];


static volatile LIDAR_DATA_PACKET_t measurements[MAX_RPL_DATA_PACKETS];

void RPL_Send_Request(XMC_USIC_CH_t* channel, uint8_t command);

void RPL_Parse_Data();

#endif