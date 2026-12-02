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

        if      (block.x < 147) {
            increment_towards_speed_left(30);
            increment_towards_speed_right(60);
            printf("Turning right!");
        }
        else if (block.x > 167) {
            increment_towards_speed_left(60);
            increment_towards_speed_right(30);
            printf("Turning left!");
        } else {
            increment_towards_speed(60);
            printf("Going straight!");
        }

      }
      break;
    }
    case PC_STATUS_IDLE:
      PC_Request_Block(REQUEST_TYPE_BLOCKS, RQ_PAYLOAD_LEN_BLOCKS, SIGMAP(0), 0x01);
      break;
    default:
      break;
  }
}