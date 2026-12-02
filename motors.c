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

static int16_t current_speed_left = 0;
static int16_t current_speed_right = 0;


void move(int16_t speed)
{
  set_speed_left(speed);
  set_speed_right(speed);
}

void increment_towards_speed(int16_t speed) {
    printf("Current speeds: %d, %d\n", current_speed_left, current_speed_right);
    increment_towards_speed_left(speed);
    increment_towards_speed_right(speed);
}


void increment_towards_speed_left(int16_t speed) {
    if (current_speed_left < speed) {
        set_speed_left(++current_speed_left);
    }
    else if (current_speed_left > speed) {
        set_speed_left(--current_speed_left);
    }
}

void increment_towards_speed_right(int16_t speed) {
    if (current_speed_right < speed) {
        set_speed_right(++current_speed_right);
    } else if (current_speed_right > speed) {
        set_speed_right(--current_speed_right);
    }
}

void set_speed_left(int16_t speed) {

    current_speed_left = speed;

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

    current_speed_right = speed;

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