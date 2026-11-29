#include "cybsp.h"
#include "xmc_uart.h"

#include "PixyCam.h"


#define UART_RX_INDN_F XMC_UART_CH_STATUS_FLAG_RECEIVE_INDICATION
#define UART_ALT_RX_IND_F XMC_UART_CH_STATUS_FLAG_ALTERNATIVE_RECEIVE_INDICATION


void UART_Read(XMC_USIC_CH_t* channel, volatile uint8_t* buffer, const uint32_t length);

void UART_Write(XMC_USIC_CH_t* channel, const uint8_t* buffer, const uint32_t length);

void UART_Print_Header(XMC_USIC_CH_t* channel, PC_PH* header);

void UART_Print_Block(XMC_USIC_CH_t* channel, PC_OBJ_BLK* block);