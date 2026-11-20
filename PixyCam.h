#include "cybsp.h"
#include "stdint.h"
#include "stdio.h"


/*: Sync Types :*/
#define REQUEST_SYNC            0xC1AE
#define RESPONSE_SYNC           0xC1AF

#define PC_MAX_BLOCK_REQUEST    255
#define PC_BLOCK_SIZE           14
#define PC_MAX_BLOCK_PER_REQ    (PC_MAX_BLOCK_REQUEST / PC_BLOCK_SIZE)

/*: (R)equest (T)ype | (S)end (T)ype :*/
#define RT_VERSION              0x0E
#define RT_RESOLUTION           0x0C
#define RT_CAM_BRIGHTNESS       0x10
#define ST_SERVOS               0x12
#define ST_LED                  0x14
#define ST_LAMP                 0x16
#define RT_FPS                  0x18
#define RT_BLOCKS               0x20


// these structs lowkey just for my reference -carlos
typedef struct pixy_cam_packet_header
{
  uint16_t sync;
  uint8_t type;
  uint8_t length;
  uint16_t checksum;  // checksum only for receiving packets
} PC_PH;

typedef struct pixy_cam_object_block
{
  uint16_t signature;
  uint16_t x;
  uint16_t y;
  uint16_t width;
  uint16_t height;
  uint16_t angle;
  uint8_t  index;
  uint8_t  age;
}PC_OBJ_BLK;

typedef struct pixy_cam_request_block
{
  uint16_t sync;
  uint8_t type;
  uint8_t length;
  uint8_t sigmap;
  uint8_t max_blocks;
} PC_RQ_BLK;


void PC_Get_Blocks(XMC_USIC_CH_t* channel, uint8_t sigmap, PC_OBJ_BLK* block);

void PC_Request_Block(XMC_USIC_CH_t* channel, uint8_t sigmap);

void PC_sync(XMC_USIC_CH_t* channel);

void PC_RX(XMC_USIC_CH_t* channel);

void PC_Parse_Array(const uint8_t* arr, PC_OBJ_BLK* block);