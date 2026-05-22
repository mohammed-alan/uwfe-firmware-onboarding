#ifndef DAC6551_H
#define DAC6551_H

#include "stm32f4xx_hal.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    SPI_HandleTypeDef *hspi;
    GPIO_TypeDef *cs_port;
    uint16_t cs_pin;
    uint32_t vref_mv;
} dac6551_t;

void dac6551_init(dac6551_t *d);
HAL_StatusTypeDef dac6551_write_code(dac6551_t *d, uint16_t code);
HAL_StatusTypeDef dac6551_set_mv(dac6551_t *d, uint32_t mv);

#ifdef __cplusplus
}
#endif

#endif
