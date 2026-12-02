#ifndef MOTORS
#define MOTORS

#include "cybsp.h"
#include "cy_utils.h"

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

void follow_command(uint8_t command);

//Changes speed of vehicle, takes value from -100 to 100
void move(int16_t speed);

void set_speed_left(int16_t speed);

void set_speed_right(int16_t speed);

// Increments/Decrements towards given speed
void increment_towards_speed(int16_t speed);

void increment_towards_speed_left(int16_t speed);

void increment_towards_speed_right(int16_t speed);

#endif