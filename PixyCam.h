#ifndef PIXYCAM_H
#define PIXYCAM_H
 
#include <stdint.h>
#include <stdio.h>
#include "cybsp.h"
#include "xmc_uart.h"
 
#define PC_UART_CH              XMC_USIC2_CH0
#define PC_IRQ_NUM              USIC2_0_IRQn
 
#define REQUEST_SYNC            0xC1AE
#define RESPONSE_SYNC_NO_CS     0xC1AE
#define RESPONSE_SYNC           0xC1AF
 
#define REQUEST_TYPE_BLOCKS     0x20
#define RESPONSE_TYPE_BLOCKS    0x21
#define RESPONSE_TYPE_ERROR     0x03
 
#define PAYLOAD_LEN_BLOCKS      14
#define RQ_PAYLOAD_LEN_BLOCKS   2
 
#define PC_MAX_BLOCKS           1
#define PC_TIMEOUT_MS           100
 
/* bit 0 = sig1 ... bit 6 = sig7, bit 7 = color codes */
#define SIGMAP(x)               ((uint8_t)(0x1U << (x)))
#define SIGMAP_ALL              0xFF
#define SIGNATURE               6 //n-1


/* PC_GetBlock return codes */
#define PC_OK                   0
#define PC_ERR_CHECKSUM         1
#define PC_EMPTY                2
#define PC_ERR_SYNC             3
#define PC_ERR_TIMEOUT          4
#define PC_ERR_PIXY             5
#define PC_ERR_NOT_READY        6
 
/* PC_Poll return codes */
#define PC_STATUS_IDLE          0
#define PC_STATUS_WAITING       1
#define PC_STATUS_READY         2
 
typedef struct pixy_cam_packet_header
{
  uint16_t sync;
  uint8_t type;
  uint8_t length;
  uint16_t checksum;
} PC_PH;

typedef struct pixy_cam_object_block
{
  uint16_t signature;
  uint16_t x;
  uint16_t y;
  uint16_t width;
  uint16_t height;
  int16_t  angle;
  uint8_t  index;
  uint8_t  age;
} PC_OBJ_BLK;

void PC_Init(void);

//clears FIFO buffer & RX flag, sets up watchdog, and sends request to PC
void PC_Request_Block(uint8_t type, uint8_t length, uint8_t sigmap, uint8_t max_blocks);

uint8_t PC_Poll(void);

//clears event flag, a empties FIFO buffer, 
void PC_RxHandler(void);

uint8_t PC_GetBlock(PC_PH* header, PC_OBJ_BLK* block);

void PC_Parse_Raw_Block(const uint8_t* arr, PC_OBJ_BLK* block);
 
void print_block(PC_OBJ_BLK* block);

void print_header(PC_PH* header);
 
int _write(int file, char *ptr, int len);
 
#endif