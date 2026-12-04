#include "stdint.h"

#define XBEE_UART_CH  XMC_USIC1_CH0


typedef enum
{
  IDLE,
  AUTOMATIC,
  MANUAL
} vehicle_state_t;

static vehicle_state_t state = AUTOMATIC;
//static uint8_t command;


void do_thing(uint8_t command);