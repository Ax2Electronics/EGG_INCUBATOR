#ifndef SHT40_H
#define SHT40_H

#include "stm32f4xx_hal.h"

/* I2C adresa senzora je 0x44, HAL očekuje već pomerenu (shiftovanu) adresu */
#define SHT40_I2C_ADDR      (0x44 << 1)

/* SHT40 komande */
#define SHT40_CMD_MEASURE_HIGH   0xFD  /* merenje visoke preciznosti */
#define SHT40_CMD_MEASURE_MED    0xF6  /* merenje srednje preciznosti */
#define SHT40_CMD_MEASURE_LOW    0xE0  /* merenje niske preciznosti */
#define SHT40_CMD_SOFT_RESET     0x94
#define SHT40_CMD_READ_SERIAL    0x89

typedef struct {
    float temperature;   /* °C */
    float humidity;      /* %RH */
} SHT40_Data;

HAL_StatusTypeDef SHT40_ReadData(I2C_HandleTypeDef *hi2c, SHT40_Data *data);
HAL_StatusTypeDef SHT40_SoftReset(I2C_HandleTypeDef *hi2c);

#endif /* SHT40_H */
