#include "XBee.h"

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