#include "sht40.h"

/* CRC-8 provera prema Sensirion dokumentaciji: poly 0x31, init 0xFF */
static uint8_t SHT40_CRC8(const uint8_t *data, uint8_t len)
{
    uint8_t crc = 0xFF;

    for (uint8_t i = 0; i < len; i++)
    {
        crc ^= data[i];
        for (uint8_t b = 0; b < 8; b++)
        {
            if (crc & 0x80)
                crc = (uint8_t)((crc << 1) ^ 0x31);
            else
                crc <<= 1;
        }
    }
    return crc;
}

HAL_StatusTypeDef SHT40_SoftReset(I2C_HandleTypeDef *hi2c)
{
    uint8_t cmd = SHT40_CMD_SOFT_RESET;
    HAL_StatusTypeDef status;

    status = HAL_I2C_Master_Transmit(hi2c, SHT40_I2C_ADDR, &cmd, 1, HAL_MAX_DELAY);
    HAL_Delay(2); /* senzoru treba do 1ms da se resetuje */

    return status;
}

HAL_StatusTypeDef SHT40_ReadData(I2C_HandleTypeDef *hi2c, SHT40_Data *data)
{
    uint8_t cmd = SHT40_CMD_MEASURE_HIGH;
    uint8_t rx[6];
    HAL_StatusTypeDef status;

    /* Pošalji komandu za merenje */
    status = HAL_I2C_Master_Transmit(hi2c, SHT40_I2C_ADDR, &cmd, 1, HAL_MAX_DELAY);
    if (status != HAL_OK)
    {
        return status;
    }

    /* Merenje visoke preciznosti traje max 8.3ms, čekamo malo duže */
    HAL_Delay(10);

    /* Pročitaj 6 bajtova: T_MSB, T_LSB, T_CRC, RH_MSB, RH_LSB, RH_CRC */
    status = HAL_I2C_Master_Receive(hi2c, SHT40_I2C_ADDR, rx, 6, HAL_MAX_DELAY);
    if (status != HAL_OK)
    {
        return status;
    }

    /* Provera CRC-a za temperaturu i vlažnost */
    if (SHT40_CRC8(&rx[0], 2) != rx[2])
    {
        return HAL_ERROR;
    }
    if (SHT40_CRC8(&rx[3], 2) != rx[5])
    {
        return HAL_ERROR;
    }

    uint16_t raw_t  = (uint16_t)((rx[0] << 8) | rx[1]);
    uint16_t raw_rh = (uint16_t)((rx[3] << 8) | rx[4]);

    /* Formule iz Sensirion datasheet-a */
    data->temperature = -45.0f + 175.0f * ((float)raw_t / 65535.0f);
    data->humidity    =  -6.0f + 125.0f * ((float)raw_rh / 65535.0f);

    if (data->humidity > 100.0f) data->humidity = 100.0f;
    if (data->humidity < 0.0f)   data->humidity = 0.0f;

    return HAL_OK;
}
