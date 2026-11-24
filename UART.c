#include "UART.h"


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