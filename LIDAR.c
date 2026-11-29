#include "LIDAR.h"

void RPL_Send_Request(XMC_USIC_CH_t* channel, uint8_t command)
{
  // RP_RQ_PKT request;
  uint8_t checksum = 0 ^ RQ_START_FLAG ^ command ^ 0x00;
  uint8_t request[4] = {RQ_START_FLAG, command, 0x00, checksum};
  UART_Write(channel, request, sizeof(request));
  return;
}
