#include "LIDAR.h"

void RPL_Send_Request(XMC_USIC_CH_t* channel, uint8_t command)
{
  // RP_RQ_PKT request;
  uint8_t checksum = 0 ^ RQ_START_FLAG ^ command ^ 0x00;
  uint8_t request[4] = {RQ_START_FLAG, command, 0x00, checksum};
  RPL_is_data_ready = 0;
  descriptor = 1;                         // flag to save descriptor specifically
  RPL_num_data_packets = 0;               // initially 0 data packets in array
  RPL_array_index = sizeof(RPL_RP_DESC);  // start at size of response desc, padding

  RPL_state = SCAN;

  UART_Write(channel, request, sizeof(request));
  return;
}

void RPL_Parse_Data()
{
  // descriptor part

  // data part
  for(uint16_t i = 0; i < 100; ++i)
  {
    uint16_t index = i*sizeof(RPL_DATA_PACKET) + sizeof(RPL_RP_DESC);
    measurements[i].quality  = RPL_raw_data[index];
    measurements[i].angle    = (360.0f/65535.0f)*(float)((uint16_t)RPL_raw_data[index + 2] << 8 | RPL_raw_data[index + 1]);
    measurements[i].distance = (uint16_t)RPL_raw_data[index + 4] | RPL_raw_data[3];
  }
}