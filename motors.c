#include "motors.h"


XMC_CCU4_SLICE_t* const HBRIDGE_ENA_TIMER_SLICE = CCU40_CC40;
XMC_CCU4_SLICE_t* const HBRIDGE_ENB_TIMER_SLICE = CCU40_CC41;

XMC_CCU4_MODULE_t *const HBRIDGE_ENA_TIMER_MODULE = CCU40;
XMC_CCU4_MODULE_t *const HBRIDGE_ENB_TIMER_MODULE = CCU40;

const uint32_t HBRIDGE_ENA_SHADOW_TRANSFER_MASK = XMC_CCU4_SHADOW_TRANSFER_SLICE_0;
const uint32_t HBRIDGE_ENB_SHADOW_TRANSFER_MASK = XMC_CCU4_SHADOW_TRANSFER_SLICE_1;

XMC_GPIO_PORT_t *const HBRIDGE_IN1_PORT = XMC_GPIO_PORT3;
XMC_GPIO_PORT_t *const HBRIDGE_IN2_PORT = XMC_GPIO_PORT0;
XMC_GPIO_PORT_t *const HBRIDGE_IN3_PORT = XMC_GPIO_PORT3;
XMC_GPIO_PORT_t *const HBRIDGE_IN4_PORT = XMC_GPIO_PORT3;

const uint8_t HBRIDGE_IN1_PIN = 11;
const uint8_t HBRIDGE_IN2_PIN = 12;
const uint8_t HBRIDGE_IN3_PIN = 13;
const uint8_t HBRIDGE_IN4_PIN = 12;


void move(int16_t speed)
{
  set_speed_left(speed);
  set_speed_right(speed);
}

void follow_command(uint8_t command)
{
  switch(command)
  {
    case('a'): // turn left
      set_speed_left(-40);
      set_speed_right(80);
      break;
    case('s'): // go backward
      move(-50);
    break;
    case('w'): // go forward
      move(50);
    break;
    case('d'): // turn right
      set_speed_left(80);
      set_speed_right(-40);
    break;
    default: // default to idle
      move(0);
    break;
  }
  return;
}

void set_speed_left(int16_t speed) {

    uint16_t new_compare_reg_value = abs(((speed * 7199) / 100));

    XMC_CCU4_SLICE_SetTimerCompareMatch(HBRIDGE_ENA_TIMER_SLICE, new_compare_reg_value);
    XMC_CCU4_EnableShadowTransfer(HBRIDGE_ENA_TIMER_MODULE, HBRIDGE_ENA_SHADOW_TRANSFER_MASK);

    if (speed >= 0) {
        XMC_GPIO_SetOutputHigh(HBRIDGE_IN3_PORT, HBRIDGE_IN3_PIN);
        XMC_GPIO_SetOutputLow(HBRIDGE_IN4_PORT, HBRIDGE_IN4_PIN);
    } else {
        XMC_GPIO_SetOutputLow(HBRIDGE_IN3_PORT, HBRIDGE_IN3_PIN);
        XMC_GPIO_SetOutputHigh(HBRIDGE_IN4_PORT, HBRIDGE_IN4_PIN);
    }

}

void set_speed_right(int16_t speed) {
    uint16_t new_compare_reg_value = abs(((speed * 7199) / 100));

    XMC_CCU4_SLICE_SetTimerCompareMatch(HBRIDGE_ENB_TIMER_SLICE, new_compare_reg_value);
    XMC_CCU4_EnableShadowTransfer(HBRIDGE_ENB_TIMER_MODULE, HBRIDGE_ENB_SHADOW_TRANSFER_MASK);

    if (speed >= 0) {
        XMC_GPIO_SetOutputHigh(HBRIDGE_IN1_PORT, HBRIDGE_IN1_PIN);
        XMC_GPIO_SetOutputLow(HBRIDGE_IN2_PORT, HBRIDGE_IN2_PIN);
    } else {
        XMC_GPIO_SetOutputLow(HBRIDGE_IN1_PORT, HBRIDGE_IN1_PIN);
        XMC_GPIO_SetOutputHigh(HBRIDGE_IN2_PORT, HBRIDGE_IN2_PIN);
    }
}