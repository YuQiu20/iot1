#ifndef TEMP_H
#define TEMP_H

#include "stm32f4xx_hal.h"

HAL_StatusTypeDef Temp_Read(uint8_t *val);

#endif /* TEMP_H */