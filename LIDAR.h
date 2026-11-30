#ifndef LIDAR_H
#define LIDAR_H

#include "xmc_uart.h"

#include "stdint.h"

#include "UART.h"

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

typedef struct rplidar_request_packet
{
  uint8_t start;
  uint8_t command;
  uint8_t payload_size;
  uint8_t payload[PAYLOAD_MAX_LENGTH];
  uint8_t checksum;
} RP_RQ_PKT;

typedef struct rplidar_response_descriptor
{
  uint8_t flag1;
  uint8_t flag2;
  uint32_t data; //last 2 bits are send mode
  uint8_t data_type;
} RP_RP_DESC;

typedef struct rplidar_data_packet
{
  // q[0] = S, q[1] = !S, S = start flag of new scan, when new 360 deg scan
  // quality[7:1] is strength of reflected beam
  uint8_t quality;
  // lower_angle[0] = check bit, always 1
  uint8_t lower_angle;
  uint8_t upper_angle;
  uint8_t lower_distance;
  uint8_t upper_distance;
} RP_DATA_PACKET;

// typedef struct rplidar_data_response
// {
//   uint8_t flag1;   
//   uint8_t flag2;
//   uint8_t length;
//   uint8_t 
//   uint8_t   
// } RP_MEASURE_DATA;


typedef enum{
  GOOD,
  WARNING,
  ERROR
} RPL_Health;

void RPL_Send_Request(XMC_USIC_CH_t* channel, uint8_t command);


#endif