#include "dac6551.h"

static void cs_low(dac6551_t *d)
{
    HAL_GPIO_WritePin(d->cs_port, d->cs_pin, GPIO_PIN_RESET);
}

static void cs_high(dac6551_t *d)
{
    HAL_GPIO_WritePin(d->cs_port, d->cs_pin, GPIO_PIN_SET);
}

void dac6551_init(dac6551_t *d)
{
    cs_high(d);                 // DAC inactive
    dac6551_set_mv(d, 0);       // start at 0 mV
}

HAL_StatusTypeDef dac6551_write_code(dac6551_t *d, uint16_t code)
{
    if (code > 4095) {
        code = 4095;
    }

    /*
       DAC6551 frame is 24 bits:
       bits 23:18 = don't care, send 0
       bits 17:16 = power-down bits, 00 = normal
       bits 15:0  = DAC data

       12-bit DAC code is left-aligned inside the 16-bit data field.
    */
    uint32_t frame = ((uint32_t)code << 4);

    uint8_t tx[3];
    tx[0] = (frame >> 16) & 0xFF;
    tx[1] = (frame >> 8) & 0xFF;
    tx[2] = frame & 0xFF;

    cs_low(d);
    HAL_StatusTypeDef status = HAL_SPI_Transmit(d->hspi, tx, 3, HAL_MAX_DELAY);
    cs_high(d);

    return status;
}

HAL_StatusTypeDef dac6551_set_mv(dac6551_t *d, uint32_t mv)
{
    if (d->vref_mv == 0) {
        return HAL_ERROR;
    }

    if (mv > d->vref_mv) {
        mv = d->vref_mv;
    }

    uint32_t code = (mv * 4095UL) / d->vref_mv;

    return dac6551_write_code(d, (uint16_t)code);
}
