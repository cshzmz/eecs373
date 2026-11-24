#include "cybsp.h"
#include "stdint.h"

#include "stdio.h"

/*: Pixy2 Cam USIC Channel :*/
#define PC_UART_CH XMC_USIC1_CH0

/*: Sync Types :*/
#define REQUEST_SYNC            0xC1AE
#define RESPONSE_SYNC           0xC1AF

/*: (R)equest (T)ype | (S)end (T)ype :*/
#define REQUEST_TYPE_VERSION              0x0E
#define REQUEST_TYPE_RESOLUTION           0x0C
#define REQUEST_TYPE_CAM_BRIGHTNESS       0x10
#define SEND_TYPE_SERVOS                  0x12
#define SEND_TYPE_LED                     0x14
#define SEND_TYPE_LAMP                    0x16
#define REQUEST_TYPE_FPS                  0x18
#define REQUEST_TYPE_BLOCKS               0x20

/*: Receiving (P)ayload (L)ength and Type in Bytes :*/
#define PAYLOAD_LEN_VERSION    16
#define PAYLOAD_LEN_RESOLUTION 2
#define PAYLOAD_LEN_BRIGHTNESS 4
#define PAYLOAD_LEN_SERVOS     4
#define PAYLOAD_LEN_LED        4
#define PAYLOAD_LEN_LAMP       4
#define PAYLOAD_LEN_FPS        4
#define PAYLOAD_LEN_BLOCKS     14

// 
#define RQ_PAYLOAD_LEN_BLOCKS 2

/* idk wtf a sigmap is lowk, i think the color mapped? */
#define SIGMAP(x) (uint8_t)(0x1 << x)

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


// ret val map
// 0 - good payload
// 1 - checksums do not match
// 2 - PixyCam returned an empty payload & default
// 3 - packet not sync'd
uint8_t PC_GetBlock(PC_PH* header, PC_OBJ_BLK* block);

void PC_Request_Block(uint8_t type, uint8_t length, uint8_t sigmap, uint8_t max_blocks);

void PC_Parse_Raw_Header(const volatile uint8_t* arr, PC_PH* header);

void PC_Parse_Raw_Block(const volatile uint8_t* arr, PC_OBJ_BLK* block);

void print_block(PC_OBJ_BLK* block);

void print_header(PC_PH* header);

int _write(int file, char *ptr, int len);