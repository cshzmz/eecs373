#include "UART.h"
#include "string.h"


void UART_Read(XMC_USIC_CH_t* channel, volatile uint8_t* buffer, const uint32_t length)
{
  for(uint32_t i = 0; i < length; ++i)
  {
    uint32_t ready = UART_RX_INDN_F | UART_ALT_RX_IND_F;


    // wait while flags do not match
    while(!(XMC_UART_CH_GetStatusFlag(channel)&ready)){}
    
    // when flags match, get data
    buffer[i] = XMC_UART_CH_GetReceivedData(channel);

    // clear receive flag
    XMC_UART_CH_ClearStatusFlag(channel, ready);
  }
  return;
}

void UART_Write(XMC_USIC_CH_t* channel, const uint8_t* buffer, const uint32_t length)
{
  for(uint32_t i = 0; i < length; ++i)
  {XMC_UART_CH_Transmit(channel, buffer[i]);}
  return;
}

void UART_Print_Header(XMC_USIC_CH_t* channel, PC_PH* header)
{


}

// work in progress
void UART_Print_Block(XMC_USIC_CH_t* channel, PC_OBJ_BLK* block)
{
  char* b   = "block:\n";
  char* sig     = "  signature: \n";
  char* x       = "  x:         \n";
  char* y       = "  y:         \n";
  char* width   = "  width:     \n";
  char* height  = "  height:\n";
  char* angle   = "  angle:\n";
  char* index   = "  index:\n";
  char* age     = "  age:\n";

  UART_Write(channel, (uint8_t*)b,      strlen(b));
  UART_Write(channel, (uint8_t*)sig,    strlen(sig));
  UART_Write(channel, (uint8_t*)x,      strlen(x));
  UART_Write(channel, (uint8_t*)y,      strlen(y));
  UART_Write(channel, (uint8_t*)width,  strlen(width));
  UART_Write(channel, (uint8_t*)height, strlen(height));
  UART_Write(channel, (uint8_t*)angle,  strlen(angle));
  UART_Write(channel, (uint8_t*)index,  strlen(index));
  UART_Write(channel, (uint8_t*)age,    strlen(age));
  return;
}