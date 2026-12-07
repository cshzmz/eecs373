#include "pathfinding.h"

void follow_pixy() {
  switch(PC_Poll())
  {
    case PC_STATUS_READY:
    {
      PC_PH header;
      PC_OBJ_BLK block;
      uint8_t ret = PC_GetBlock(&header, &block);
      if     (ret == PC_OK)           {

        if      (block.x < 127) {
          
          increment_towards_speed_left(-80, 5);
            increment_towards_speed_right(80, 5);
            //printf("Turning right!");
        }
        else if (block.x > 187) {
            increment_towards_speed_left(80, 5);
            increment_towards_speed_right(-80, 5);
            //printf("Turning left!");
        } else {
            increment_towards_speed(80, 5);
            //printf("Going straight!");
        }
      }
      else if(ret == PC_EMPTY)
      {
        increment_towards_speed(80, 5);
      }

      break;
    }
    case PC_STATUS_IDLE:
      PC_Request_Block(REQUEST_TYPE_BLOCKS, RQ_PAYLOAD_LEN_BLOCKS, SIGMAP(SIGNATURE), 0x01);
      break;
    default:
      break;
  }
}

// returns the x location of traget and -1 if can not find objecy.
int pixy_target_x_loc() {
  // if we attempt to capture the target 10 times and can't return -1
  uint8_t count = 0;
  while(count < 10){
    switch(PC_Poll())
  {
    case PC_STATUS_READY:
    {
      PC_PH header;
      PC_OBJ_BLK block;
      uint8_t ret = PC_GetBlock(&header, &block);
      if     (ret == PC_OK)           {

        return block.x;

      }
      break;
    }
    case PC_STATUS_IDLE:
      PC_Request_Block(REQUEST_TYPE_BLOCKS, RQ_PAYLOAD_LEN_BLOCKS, SIGMAP(SIGNATURE), 0x01);
      break;
    default:
      break;
  }
  }
  return -1;
  
}