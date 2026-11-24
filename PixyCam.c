#include "PixyCam.h"
#include "UART.h"




// handles the time difference between the first 6
// and the rest of the bytes
uint8_t PC_GetBlock(PC_PH* header, PC_OBJ_BLK* block)
{
  //START OF ATOMIC SECTION
  __disable_irq();

  
  uint16_t PL_CHECKSUM = 0;
  uint8_t i = 0;
  uint8_t ret = 2;
  volatile uint8_t raw_block[14];
  volatile uint8_t raw_header[6];

  while(i < sizeof(PC_PH))
    {raw_header[i] = XMC_USIC_CH_RXFIFO_GetData(PC_UART_CH); ++i;}
  i = 0;
  PC_Parse_Raw_Header(raw_header, header);

  // sync error
  // if(header->sync != RESPONSE_SYNC)
  // {
  //   __enable_irq();
  //   return 3;

  // } 


  // if function is called before payload arrives, wait
  switch (header->length)
  {
    // payload with length 0
    case(0):
      ret = 2; 
    break;

    // block payload
    case(PAYLOAD_LEN_BLOCKS):
      // wait for payload if called early
      while(XMC_USIC_CH_RXFIFO_GetLevel(PC_UART_CH) < PAYLOAD_LEN_BLOCKS){}
      while(!XMC_USIC_CH_RXFIFO_IsEmpty(PC_UART_CH))
      {
        raw_block[i] = XMC_USIC_CH_RXFIFO_GetData(PC_UART_CH);
        PL_CHECKSUM += raw_block[i];
        ++i;
      }
      PC_Parse_Raw_Block(raw_block, block);
      ret = 0;
    break;
    
    default:
      ret = 3; 
    break;
  }

  // house keeping
  // XMC_USIC_CH_RXFIFO_Flush(PC_UART_CH);


  __enable_irq();
  // END OF ATOMIC SECTION

  // return error 1 if checksums do not match
  uint8_t sums_match = PL_CHECKSUM == header->checksum; 
  if(!sums_match){ret = 1;}

  return ret;
}

void PC_Request_Block(uint8_t type, uint8_t length, uint8_t sigmap, uint8_t max_blocks)
{
  uint8_t packet[6];
  packet[0] = (uint8_t)(REQUEST_SYNC & 0xFF);
  packet[1] = (uint8_t)((uint16_t)(REQUEST_SYNC & 0xFF00) >> 8);
  packet[2] = type;
  packet[3] = length;
  packet[4] = sigmap;
  packet[5] = max_blocks;
  UART_Write(PC_UART_CH, packet, sizeof(packet));
  return; 
}

// REQUIRES: array size = 6
void PC_Parse_Raw_Header(const volatile uint8_t* arr, PC_PH* header)
{
  header->sync = ((uint16_t)arr[1] << 8) | arr[0];
  header->type = arr[2];
  header->length = arr[3];
  header->checksum = ((uint16_t)arr[5] << 8) | arr[4];
}

// REQUIRES: array size = 6
void PC_Parse_Raw_Block(const volatile uint8_t* arr, PC_OBJ_BLK* block)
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

void print_block(PC_OBJ_BLK* block)
{
  printf("block:\n");
  printf("  signature:  %d\n",    (int)block->signature);
  printf("  x:          %d\n",    (int)block->x);
  printf("  y:          %d\n",    (int)block->y);
  printf("  width:      %d\n",    (int)block->width);
  printf("  height:     %d\n",    (int)block->height);
  printf("  angle:      %d\n",    (int)block->angle);
  printf("  index:      %d\n",    (int)block->index);
  printf("  age:        %d\n\n",  (int)block->age);
  return;
}

void print_header(PC_PH* header)
{
  printf("header:\n");
  printf("  sync:       %x\n",    (int)header->sync);
  printf("  type:       %d\n",    (int)header->type);
  printf("  length:     %d\n",    (int)header->length);
  printf("  checksum:   %d\n",    (int)header->checksum);
  return;
}

int _write(int file, char *ptr, int len)
{
  (void)file;
  for (int i = 0; i < len; i++){
    if (ptr[i] == '\n'){
      XMC_UART_CH_Transmit(CYBSP_DEBUG_UART_HW, '\r');
    }
    XMC_UART_CH_Transmit(CYBSP_DEBUG_UART_HW, ptr[i]);
  }
  return len;
}