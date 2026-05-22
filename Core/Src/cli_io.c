#include "cli_io.h"

#include "FreeRTOS.h"
#include "task.h"
#include "FreeRTOS_CLI.h"

#include "main.h"

#include <string.h>
#include <stdint.h>

extern UART_HandleTypeDef huart2;

static char rx_line[64];
static char tx_buf[128];

static const char *prompt = "\r\n> ";

static void UARTWrite(const char *s)
{
    HAL_UART_Transmit(&huart2, (uint8_t *)s, strlen(s), HAL_MAX_DELAY);
}

static BaseType_t UARTGetChar(char *ch)
{
    if (HAL_UART_Receive(&huart2, (uint8_t *)ch, 1, HAL_MAX_DELAY) == HAL_OK) {
        return pdPASS;
    }

    return pdFAIL;
}

void vCliTask(void const *argument)
{
    (void)argument;

    UARTWrite("\r\nDAC6551 CLI ready\r\n");
    UARTWrite("Commands:\r\n");
    UARTWrite("  dac <millivolts>\r\n");
    UARTWrite("  dacRaw <0..4095>\r\n");
    UARTWrite(prompt);

    for (;;) {
        size_t len = 0;
        char c;

        memset(rx_line, 0, sizeof(rx_line));

        while (len < sizeof(rx_line) - 1) {
            if (UARTGetChar(&c) == pdPASS) {
                if (c == '\r' || c == '\n') {
                    rx_line[len] = '\0';
                    break;
                } else if (c == '\b' || c == 0x7F) {
                    if (len > 0) {
                        len--;
                        UARTWrite("\b \b");
                    }
                } else {
                    rx_line[len++] = c;
                    HAL_UART_Transmit(&huart2, (uint8_t *)&c, 1, HAL_MAX_DELAY);
                }
            }
        }

        if (len > 0) {
            BaseType_t more;

            do {
                memset(tx_buf, 0, sizeof(tx_buf));
                more = FreeRTOS_CLIProcessCommand(rx_line, tx_buf, sizeof(tx_buf));
                UARTWrite("\r\n");
                UARTWrite(tx_buf);
            } while (more != pdFALSE);
        }

        UARTWrite(prompt);
    }
}
