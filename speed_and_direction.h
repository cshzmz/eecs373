#ifndef SPEED_AND_DIRECTION
#define SPEED_AND_DIRECTION

#include "cybsp.h"
#include "cy_utils.h"

#include <stdlib.h>
#include <stdint.h>

//Changes speed of vehicle, takes value from -100 to 100
void set_speed_left(int16_t speed);

void set_speed_right(int16_t speed);

#endif