#include "temp.h"

extern I2C_HandleTypeDef hi2c3;

#define TEMP_I2C_ADDR    (0x48 << 1)   /* = 0x90 */
#define TC74_REG_TEMP    0x00U
#define TEMP_TIMEOUT     10U

HAL_StatusTypeDef Temp_Read(uint8_t *val)
{
    uint8_t reg = TC74_REG_TEMP;
    HAL_StatusTypeDef status;

    status = HAL_I2C_Master_Transmit(&hi2c3, TEMP_I2C_ADDR, &reg, 1U, TEMP_TIMEOUT);
    if (status != HAL_OK) return status;

    return HAL_I2C_Master_Receive(&hi2c3, TEMP_I2C_ADDR, val, 1U, TEMP_TIMEOUT);
}