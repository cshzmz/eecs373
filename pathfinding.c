#include "pathfinding.h"

const int16_t FORWARD_SPEED = 80;

// 315 / 4 = 78.75
const int16_t MAX_SPEED_THRESHOLD = 79;

static int missed_target_count = 0;

void follow_pixy() {
  int x = pixy_target_x_loc();

  // Speed is linearly dependent on x
  int16_t speed_left = 0;
  int16_t speed_right = 0;
  if (0 <= x && x <= 157) {
    speed_left = ((100+FORWARD_SPEED)*(x-MAX_SPEED_THRESHOLD))/(157-MAX_SPEED_THRESHOLD) - 100;
    speed_right = (-(100-FORWARD_SPEED)*(x-MAX_SPEED_THRESHOLD))/(157-MAX_SPEED_THRESHOLD) + 100;
    speed_left = (speed_left < -100) ? -100 : speed_left;
    speed_right = (speed_right > 100) ? 100 : speed_right;
    increment_towards_speed_left(speed_left, 5);
    increment_towards_speed_right(speed_right, 5);
  }
  else if (158 <= x && x <= 315)
  {
    speed_left = ((100-FORWARD_SPEED)*(x-158))/(157-MAX_SPEED_THRESHOLD) + FORWARD_SPEED;
    speed_right = (-(100+FORWARD_SPEED)*(x-158))/(157-MAX_SPEED_THRESHOLD) + FORWARD_SPEED;
    speed_left = (speed_left > 100) ? 100 : speed_left;
    speed_right = (speed_right < -100) ? -100 : speed_right;
    increment_towards_speed_left(speed_left, 5);
    increment_towards_speed_right(speed_right, 5);
  }
  else if (x == -1)
  {
    ++missed_target_count;
    if (missed_target_count > 10000)
    {
      increment_towards_speed_left(-80, 5);
      increment_towards_speed_right(80, 5);
      int pixy_x = pixy_target_x_loc();
      while(pixy_x == -1)
      {
        uint8_t pixy_x_uint8 = (uint8_t)pixy_x;
        uint8_t* msg = &pixy_x_uint8;
        UART_Write(XBEE_UART_CH, msg, 1);
        for(int i = 0; i<2000; i++){
        increment_towards_speed_left(-80, 5);
        increment_towards_speed_right(80, 5);
        }
        
        XMC_Delay(200);
        for(int i = 0; i<20; i++){
          pixy_x = pixy_target_x_loc();
          increment_towards_speed_left(0, 5);
        increment_towards_speed_right(0, 5);
        }
        for(int i = 0; i < 20;i++){
          pixy_x = pixy_target_x_loc();
          if (pixy_x != -1)
          {
            break;
          }
        }
        if (state != AUTOMATIC)
        {
          break;
        }
        
      }
    }
  }

}

// returns the x location of traget and -1 if can not find objecy.
int pixy_target_x_loc()
{
  // if we attempt to capture the target 10 times and can't return -1
  uint8_t count = 0;
  while(count < 20)
  {
    switch(PC_Poll())
    {
      case PC_STATUS_READY:
        PC_PH header;
        PC_OBJ_BLK block;
        uint8_t ret = PC_GetBlock(&header, &block);
        if(ret == PC_OK)
        {
          // char* message = "found block\n";
          // UART_Write(XBEE_UART_CH, (uint8_t*)message, strlen(message));
          missed_target_count = 0;
          return block.x;
        }
        break;
      case PC_STATUS_IDLE:
        PC_Request_Block(REQUEST_TYPE_BLOCKS, RQ_PAYLOAD_LEN_BLOCKS, SIGMAP(SIGNATURE), 0x01);
        break;
      default:
        break;
    }
    ++count;
  }
  return -1;
}