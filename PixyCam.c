#include "PixyCam.h"
#include "UART.h"
 
typedef enum
{
  RX_IDLE,
  RX_SYNC,
  RX_TYPE,
  RX_LENGTH,
  RX_CS_LO,
  RX_CS_HI,
  RX_PAYLOAD,
  RX_DONE
} rx_state_t;
 
static volatile rx_state_t rx_state = RX_IDLE;
static volatile uint8_t rx_result = PC_OK;
 
static PC_PH rx_header;
static uint8_t rx_payload[PC_MAX_BLOCKS * PAYLOAD_LEN_BLOCKS];
static uint16_t rx_sync_window;
static uint16_t rx_cs_calc;
static uint8_t rx_has_cs;
static uint8_t rx_count;
static uint32_t rx_start;
 
 
static void rx_finish(uint8_t result)
{
  // freezes the parser: any further bytes are drained and thrown away
  rx_result = result;
  rx_state = RX_DONE;
}
 
static void rx_header_complete(void)
{
  // the pixy sends only the header when it sees no blocks
  if(rx_header.length == 0)
  {
    rx_finish(PC_EMPTY);
  }
  else
  {
    rx_count = 0;
    rx_cs_calc = 0;
    rx_state = RX_PAYLOAD;
  }
}
 
static void rx_feed(uint8_t b)
{
  uint8_t valid;
 
  switch(rx_state)
  {
    case RX_SYNC:
      // slide a 16 bit window over the stream (first byte ends up in the low half)
      // so any garbage in front of the sync word is skipped instead of misread as a header
      rx_sync_window = (uint16_t)((rx_sync_window >> 8) | ((uint16_t)b << 8));
      if(rx_sync_window == RESPONSE_SYNC || rx_sync_window == RESPONSE_SYNC_NO_CS)
      {
        rx_has_cs = (rx_sync_window == RESPONSE_SYNC);
        rx_header.sync = rx_sync_window;
        rx_header.checksum = 0;
        rx_state = RX_TYPE;
      }
    break;
 
    case RX_TYPE:
      rx_header.type = b;
      rx_state = RX_LENGTH;
    break;
 
    case RX_LENGTH:
      rx_header.length = b;
 
      // block packets carry whole 14 byte blocks, error packets carry one int32
      if(rx_header.type == RESPONSE_TYPE_BLOCKS)
      {
        valid = ((b % PAYLOAD_LEN_BLOCKS) == 0) && (b <= sizeof(rx_payload));
      }
      else if(rx_header.type == RESPONSE_TYPE_ERROR)
      {
        valid = (b == 4);
      }
      else
      {
        valid = 0;
      }
 
      if(!valid)               {rx_finish(PC_ERR_SYNC);}
      else if(rx_has_cs)       {rx_state = RX_CS_LO;}
      else                     {rx_header_complete();}
    break;
 
    case RX_CS_LO:
      rx_header.checksum = b;
      rx_state = RX_CS_HI;
    break;
 
    case RX_CS_HI:
      rx_header.checksum |= (uint16_t)((uint16_t)b << 8);
      rx_header_complete();
    break;
 
    case RX_PAYLOAD:
      // payload checksum is the plain 16 bit sum of the payload bytes
      rx_payload[rx_count++] = b;
      rx_cs_calc = (uint16_t)(rx_cs_calc + b);
 
      if(rx_count == rx_header.length)
      {
        if(rx_has_cs && rx_cs_calc != rx_header.checksum) {rx_finish(PC_ERR_CHECKSUM);}
        else if(rx_header.type == RESPONSE_TYPE_ERROR)    {rx_finish(PC_ERR_PIXY);}
        else                                              {rx_finish(PC_OK);}
      }
    break;
 
    // IDLE and DONE: nothing is expected, so the byte is discarded
    default:
    break;
  }
}
 
static void rx_service(void)
{
  // clear the event flags BEFORE draining. a byte arriving after the clear
  // sets the flag again and re-enters the isr, so nothing can be stranded
  XMC_USIC_CH_RXFIFO_ClearEvent(PC_UART_CH,
    XMC_USIC_CH_RXFIFO_EVENT_STANDARD | XMC_USIC_CH_RXFIFO_EVENT_ALTERNATE);
 
  // always empty the whole fifo, whatever the limit is set to
  while(!XMC_USIC_CH_RXFIFO_IsEmpty(PC_UART_CH))
  {
    rx_feed((uint8_t)XMC_USIC_CH_RXFIFO_GetData(PC_UART_CH));
  }
}
 
void PC_Init(void)
{
  // cycle counter is used for the response timeout
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CYCCNT = 0;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
  XMC_USIC_CH_RXFIFO_Flush(PC_UART_CH);
  uint32_t flag = XMC_USIC_CH_RXFIFO_EVENT_STANDARD | XMC_USIC_CH_RXFIFO_EVENT_ALTERNATE;
  XMC_USIC_CH_RXFIFO_ClearEvent(PC_UART_CH, flag);
  rx_state = RX_IDLE;

}
 
void PC_RxHandler(void)
{
  // call this from USIC1_0_IRQHandler. it only moves bytes into the parser,
  // all framing decisions happen byte by byte so nothing depends on how many
  // bytes were in the fifo when the event fired
  rx_service();
}
 
void PC_Request_Block(uint8_t type, uint8_t length, uint8_t sigmap, uint8_t max_blocks)
{
  uint8_t packet[6];
  packet[0] = (uint8_t)(REQUEST_SYNC & 0xFF);
  packet[1] = (uint8_t)(REQUEST_SYNC >> 8);
  packet[2] = type;
  packet[3] = length;
  packet[4] = sigmap;
  packet[5] = max_blocks;
 
  // arm the parser and wipe the fifo before the request leaves, so leftovers
  // from an old reply can never be mixed into the new one
  uint32_t primask = __get_PRIMASK();
  __disable_irq();
  XMC_USIC_CH_RXFIFO_Flush(PC_UART_CH);
  XMC_USIC_CH_RXFIFO_ClearEvent(PC_UART_CH,
    XMC_USIC_CH_RXFIFO_EVENT_STANDARD | XMC_USIC_CH_RXFIFO_EVENT_ALTERNATE);
  rx_sync_window = 0;
  rx_start = DWT->CYCCNT;
  rx_state = RX_SYNC;
  __set_PRIMASK(primask);
 
  UART_Write(PC_UART_CH, packet, sizeof(packet));
  return;
}
 
uint8_t PC_Poll(void)
{
  uint32_t primask = __get_PRIMASK();
  __disable_irq();
 
  if(rx_state != RX_IDLE && rx_state != RX_DONE)
  {
    // with a fifo limit of 5 the last few bytes of a packet never raise an
    // event, so pick them up here. irqs are masked so the isr cannot
    // run the parser at the same time
    rx_service();
 
    // pixy never answered (wrong program, bad wiring, lost request)
    uint32_t timeout = (SystemCoreClock / 1000U) * PC_TIMEOUT_MS;
    if(rx_state != RX_DONE && (uint32_t)(DWT->CYCCNT - rx_start) > timeout)
    {
      rx_finish(PC_ERR_TIMEOUT);
    }
  }
 
  rx_state_t s = rx_state;
  __set_PRIMASK(primask);
 
  if(s == RX_IDLE) {return PC_STATUS_IDLE;}
  if(s == RX_DONE) {return PC_STATUS_READY;}
  return PC_STATUS_WAITING;
}
 
uint8_t PC_GetBlock(PC_PH* header, PC_OBJ_BLK* block)
{
  // only valid once PC_Poll() reported READY
  if(rx_state != RX_DONE){return PC_ERR_NOT_READY;}
 
  uint8_t ret = rx_result;
 
  // the parser ignores everything while DONE, so these can be read safely
  *header = rx_header;
  if(ret == PC_OK)
  {
    // pixy sorts blocks by size, so the first one is the biggest
    PC_Parse_Raw_Block(rx_payload, block);
  }
 
  // hand the parser back so the next request can be made
  rx_state = RX_IDLE;
  return ret;
}
 
// REQUIRES: array size >= 14
void PC_Parse_Raw_Block(const uint8_t* arr, PC_OBJ_BLK* block)
{
  block->signature =  ((uint16_t)arr[1] << 8) | arr[0];
  block->x =          ((uint16_t)arr[3] << 8) | arr[2];
  block->y =          ((uint16_t)arr[5] << 8) | arr[4];
  block->width =      ((uint16_t)arr[7] << 8) | arr[6];
  block->height =     ((uint16_t)arr[9] << 8) | arr[8];
  block->angle =      (int16_t)(((uint16_t)arr[11] << 8) | arr[10]);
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