#include "PixyCam.h"


static uint8_t PC_Block[sizeof(PC_OBJ_BLK)];

void UART_Write(XMC_USIC_CH_t* channel, const uint8_t* buffer, const uint32_t length)
{
  for(uint32_t i = 0; i < length; ++i)
  {XMC_UART_CH_Transmit(channel, buffer[i]);}
  return;
}

void UART_Read(XMC_USIC_CH_t* channel, volatile uint8_t* buffer, const uint32_t length)
{
  for(uint32_t i = 0; i < length; ++i)
  {buffer[i] = XMC_UART_CH_GetReceivedData(channel);}
  return;
}

void PC_sync(XMC_USIC_CH_t* channel)
{
  volatile uint16_t sync = 0;
  volatile uint8_t data = 0;
  while(1)
  {
    UART_Read(channel, &data, 1);
    sync = ((uint16_t)data << 8) | (sync >> 8);
    if(sync == RESPONSE_SYNC) return;
  }
}

void PC_Request_Block(XMC_USIC_CH_t* channel, uint8_t sigmap)
{
  uint8_t packet[6];
  packet[0] = (uint8_t)(REQUEST_SYNC & 0xFF);
  packet[1] = (uint8_t)((uint16_t)(REQUEST_SYNC & 0xFF00) >> 8);
  packet[2] = (uint8_t)RT_BLOCKS;
  packet[3] = (uint8_t)0x2;
  packet[4] = sigmap;
  packet[5] = (uint8_t)1;
  UART_Write(channel, packet, sizeof(packet));
  return; 
}

// not checking checksum yet
// returns type of packet and its length
void PC_RX(XMC_USIC_CH_t* channel)
{
  uint8_t header[4];
  
  // sync RX line to expected sync bytes
  PC_sync(channel);

  // read packet header
  UART_Read(channel, header, sizeof(header));

  // read appropriate number of bytes from header length
  UART_Read(channel, PC_Block, sizeof(PC_OBJ_BLK));
  return;
}

// assumes array is of size 14
void PC_Parse_Array(const uint8_t* arr, PC_OBJ_BLK* block)
{
  block->signature =  ((uint16_t)arr[1] << 8) | arr[0];
  block->x =          ((uint16_t)arr[3] << 8) | arr[2];
  block->y =          ((uint16_t)arr[5] << 8) | arr[4];
  block->width =      ((uint16_t)arr[7] << 8) | arr[6];
  block->height =     ((uint16_t)arr[9] << 8) | arr[8];
  block->angle =      ((uint16_t)arr[11] << 8) | arr[10];
  block->index =      arr[12];
  block->age =        arr[13];
  return;
}

// needs error handling
void PC_Get_Blocks(XMC_USIC_CH_t* channel, uint8_t sigmap, PC_OBJ_BLK* block)
{
  PC_Request_Block(channel, sigmap);

  PC_RX(channel);

  PC_Parse_Array(PC_Block, block);

  return;
}