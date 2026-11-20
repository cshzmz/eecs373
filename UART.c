#include "UART.h"


void UART_Read(XMC_USIC_CH_t* channel, volatile uint8_t* buffer, const uint32_t length)
{
  for(uint32_t i = 0; i < length; ++i)
  {
    // check shift register
    uint32_t RX_Flag = XMC_UART_CH_GetReceivedData(channel);
    
    // if receive flag is 0, wait
    while(!(RX_Flag & XMC_UART_CH_STATUS_FLAG_RECEIVE_INDICATION))
    {RX_Flag = XMC_UART_CH_GetReceivedData(channel);}
    
    // when receive flag is 1, get data
    buffer[i] = XMC_UART_CH_GetReceivedData(channel);
    
    // clear receive flag
    XMC_UART_CH_ClearStatusFlag(channel, XMC_UART_CH_STATUS_FLAG_RECEIVE_INDICATION);
  }
  return;
}

void UART_Write(XMC_USIC_CH_t* channel, const uint8_t* buffer, const uint32_t length)
{
  for(uint32_t i = 0; i < length; ++i)
  {XMC_UART_CH_Transmit(channel, buffer[i]);}
  return;
}