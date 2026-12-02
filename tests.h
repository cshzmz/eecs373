#include "stdint.h"
#include "stdbool.h"

#include "PixyCam.h"
#include "XBee.h"
#include "motors.h"
#include "LIDAR.h"

void test_lidar()
{
  if(RPL_state == L_IDLE)
  {
    RPL_Send_Request(LIDAR_UART_CH, RQ_SCAN);
  }
  else if(RPL_state == SCAN){}



  if(!RPL_is_data_ready)
  {
    // wait
  }
  else if(RPL_is_data_ready){
    RPL_Parse_Data();
  }
  return;
}

void test_motors(void)
{

  bool counting_up = true;
  int16_t new_speed = 0;
  set_speed_left(0);
  set_speed_right(0);

  for (;;)
  {

    if (counting_up) {
      ++new_speed;
      if (new_speed == 100)
      {
        counting_up = false;
      }
    } else {
      --new_speed;
      if (new_speed == -100) {
          counting_up = true;
      }
    }
    set_speed_left(new_speed);
    set_speed_right(new_speed);

    printf("Speed:%d\n", new_speed);
    XMC_Delay(30);
  }
}

void test_xbee()
{
  for(int i = 0; i < 128; ++i)
  {
    XMC_UART_CH_Transmit(XMC_UART1_CH1, (uint16_t)i);
    // XMC_Delay(1000);
  }
  return;
}

void test_pixy_cam(void)
{
  switch(PC_Poll())
  {
    case PC_STATUS_READY:
    {
      PC_PH header;
      PC_OBJ_BLK block;
      uint8_t ret = PC_GetBlock(&header, &block);
      if     (ret == PC_OK)           {print_header(&header); print_block(&block);}
      else if(ret == PC_ERR_CHECKSUM) {printf("checksums not matching\n");}
      else if(ret == PC_EMPTY)        {printf("empty block\n");}
      else if(ret == PC_ERR_SYNC)     {printf("not in sync\n");}
      else if(ret == PC_ERR_TIMEOUT)  {printf("no response\n");}
      else if(ret == PC_ERR_PIXY)     {printf("pixy error (busy?)\n");}
      break;
    }
    case PC_STATUS_IDLE:
      PC_Request_Block(REQUEST_TYPE_BLOCKS, RQ_PAYLOAD_LEN_BLOCKS, SIGMAP(0), 0x01);
      break;
    default:
      break;
  }
}