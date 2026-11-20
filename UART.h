#include "cybsp.h"

#define TX_BUF_INDIC_FLAG      XMC_UART_CH_STATUS_FLAG_TRANSMIT_BUFFER_INDICATION
#define RECEIVE_INDIC_FLAG     XMC_UART_CH_STATUS_FLAG_RECEIVE_INDICATION
#define ALT_RECEIVE_INDIC_FLAG XMC_UART_CH_STATUS_FLAG_ALTERNATIVE_RECEIVE_INDICATION


void UART_Read(XMC_USIC_CH_t* channel, volatile uint8_t* buffer, const uint32_t length);

void UART_Write(XMC_USIC_CH_t* channel, const uint8_t* buffer, const uint32_t length);