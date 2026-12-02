#include "stdint.h"

typedef enum
{
  IDLE,
  AUTOMATIC,
  MANUAL
} vehicle_state_t;

vehicle_state_t state = IDLE;
uint8_t command;


void do_thing(uint8_t command);