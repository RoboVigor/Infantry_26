#include "Driver_Deadzone.h"
#include "macro.h"

int16_t Deadzone_Apply_Int16(int16_t value, int16_t deadzone) {
    return ABS(value) > deadzone ? value : 0;
}

float Deadzone_Apply_Float(float value, float deadzone) {
    return ABS(value) > deadzone ? value : 0.0f;
}
