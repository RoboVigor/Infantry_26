#ifndef __DRIVER_DEADZONE_H
#define __DRIVER_DEADZONE_H

#include "stm32f4xx_conf.h"

int16_t Deadzone_Apply_Int16(int16_t value, int16_t deadzone);
float Deadzone_Apply_Float(float value, float deadzone);

#endif
