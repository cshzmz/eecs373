#include "XBee.h"

volatile vehicle_state_t state = IDLE;
volatile uint8_t command = 0;

void do_thing(uint8_t command)
{
  switch (command)
  {
    case('e'):
      state = MANUAL;
    break;
    case('q'):
      state = IDLE;
    break;
    case('f'):
      state = AUTOMATIC;
    break;
  }

  return;
}