#include "dac_cli.h"
#include "dac6551.h"
#include "FreeRTOS.h"
#include "FreeRTOS_CLI.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

extern dac6551_t g_dac;

static BaseType_t cmdDacSet_mV(char *writeBuf, size_t writeLen, const char *cmdStr)
{
    const char *param;
    BaseType_t paramLen;
    uint32_t mv;

    param = FreeRTOS_CLIGetParameter(cmdStr, 1, &paramLen);

    if (param == NULL) {
        snprintf(writeBuf, writeLen, "Usage: dac <millivolts>\r\nExample: dac 2000\r\n");
        return pdFALSE;
    }

    char valueBuf[16];

    if ((size_t)paramLen >= sizeof(valueBuf)) {
        snprintf(writeBuf, writeLen, "Value too long\r\n");
        return pdFALSE;
    }

    memcpy(valueBuf, param, paramLen);
    valueBuf[paramLen] = '\0';

    mv = (uint32_t)strtoul(valueBuf, NULL, 10);

    if (mv > g_dac.vref_mv) {
        snprintf(writeBuf, writeLen,
                 "Requested %lu mV, clamping to VREF = %lu mV\r\n",
                 (unsigned long)mv,
                 (unsigned long)g_dac.vref_mv);

        dac6551_set_mv(&g_dac, g_dac.vref_mv);
        return pdFALSE;
    }

    if (dac6551_set_mv(&g_dac, mv) == HAL_OK) {
        snprintf(writeBuf, writeLen, "DAC set to %lu mV\r\n", (unsigned long)mv);
    } else {
        snprintf(writeBuf, writeLen, "SPI error while setting DAC\r\n");
    }

    return pdFALSE;
}

static BaseType_t cmdDacRaw(char *writeBuf, size_t writeLen, const char *cmdStr)
{
    const char *param;
    BaseType_t paramLen;
    uint32_t code;

    param = FreeRTOS_CLIGetParameter(cmdStr, 1, &paramLen);

    if (param == NULL) {
        snprintf(writeBuf, writeLen, "Usage: dacRaw <0..4095>\r\nExample: dacRaw 2048\r\n");
        return pdFALSE;
    }

    char valueBuf[16];

    if ((size_t)paramLen >= sizeof(valueBuf)) {
        snprintf(writeBuf, writeLen, "Value too long\r\n");
        return pdFALSE;
    }

    memcpy(valueBuf, param, paramLen);
    valueBuf[paramLen] = '\0';

    code = (uint32_t)strtoul(valueBuf, NULL, 10);

    if (code > 4095) {
        snprintf(writeBuf, writeLen, "Raw code must be 0..4095\r\n");
        return pdFALSE;
    }

    if (dac6551_write_code(&g_dac, (uint16_t)code) == HAL_OK) {
        snprintf(writeBuf, writeLen, "DAC raw code set to %lu\r\n", (unsigned long)code);
    } else {
        snprintf(writeBuf, writeLen, "SPI error while setting raw DAC code\r\n");
    }

    return pdFALSE;
}

static const CLI_Command_Definition_t xDacSetCmd = {
    "dac",
    "\r\ndac <millivolts>:\r\n Sets DAC6551 output voltage in mV. Example: dac 2000\r\n",
    cmdDacSet_mV,
    1
};

static const CLI_Command_Definition_t xDacRawCmd = {
    "dacRaw",
    "\r\ndacRaw <code>:\r\n Sets raw DAC6551 12-bit code. Example: dacRaw 2048\r\n",
    cmdDacRaw,
    1
};

void vRegisterDacCLI(void)
{
    FreeRTOS_CLIRegisterCommand(&xDacSetCmd);
    FreeRTOS_CLIRegisterCommand(&xDacRawCmd);
}
