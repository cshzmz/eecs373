#ifndef XBEE_H
#define XBEE_H

#include "stdint.h"
#include <stdio.h>

#define XBEE_UART_CH  XMC_USIC1_CH0


typedef enum
{
  IDLE,
  AUTOMATIC,
  MANUAL
} vehicle_state_t;

extern volatile vehicle_state_t state;
extern volatile uint8_t command;


void do_thing(uint8_t command);

#endif