/*
 * FreeRTOS V202112.00
 * Copyright (C) 2017 Amazon.com, Inc. or its affiliates.  All Rights Reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so,
 * subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
 * FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 * COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 * IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 * http://www.FreeRTOS.org
 * http://aws.amazon.com/freertos
 *
 * 1 tab == 4 spaces!
 */

/*
 * NOTE:  This file uses a third party USB CDC driver.
 */

#include "string.h"
#include "stdio.h"
#include "stm32f4xx_hal.h"

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "FreeRTOS_CLI.h"

#define cmdMAX_INPUT_SIZE        50
#define cmdQUEUE_LENGTH          25
#define cmdASCII_DEL             (0x7F)
#define cmdMAX_MUTEX_WAIT        pdMS_TO_TICKS(300)

//extern UART_HandleTypeDef huart4;
/*
 * The task that implements the command console processing.
 */
static void prvUARTCommandConsoleTask(void *argument);
/* Used to guard access to the UART in case messages are sent to the UART from
more than one task. */
static SemaphoreHandle_t xTxMutex = NULL;

void vUARTCommandConsoleStart(UART_HandleTypeDef *huart,uint16_t usStackSize, UBaseType_t uxPriority)
{
    xTxMutex = xSemaphoreCreateMutex();
    configASSERT(xTxMutex);
    xTaskCreate(prvUARTCommandConsoleTask, "CLI", usStackSize, huart, uxPriority, NULL);
}

static void prvUARTCommandConsoleTask(void *argument)
{
    //(void) pvParameters;
    signed char cRxedChar;
    uint8_t ucInputIndex = 0;
    char *pcOutputString;
    static char cInputString[cmdMAX_INPUT_SIZE], cLastInputString[cmdMAX_INPUT_SIZE];
    BaseType_t xReturned;
    UART_HandleTypeDef *huart4 = (UART_HandleTypeDef *)argument;
    pcOutputString = FreeRTOS_CLIGetOutputBuffer();

    const char *welcome = "FreeRTOS CLI Ready\r\n>";
    HAL_UART_Transmit(huart4, (uint8_t*)welcome, strlen(welcome), HAL_MAX_DELAY);

    for (;;) {
        if (HAL_UART_Receive(huart4, (uint8_t*)&cRxedChar, 1, HAL_MAX_DELAY) == HAL_OK) {
            if (xSemaphoreTake(xTxMutex, cmdMAX_MUTEX_WAIT) == pdPASS) {

                HAL_UART_Transmit(huart4, (uint8_t*)&cRxedChar, 1, HAL_MAX_DELAY);

                if (cRxedChar == '\r' || cRxedChar == '\n') {
                    HAL_UART_Transmit(huart4, (uint8_t*)"\r\n", 2, HAL_MAX_DELAY);

                    if (ucInputIndex == 0) {
                        strcpy(cInputString, cLastInputString);
                    }

                    do {
                        xReturned = FreeRTOS_CLIProcessCommand(cInputString, pcOutputString, configCOMMAND_INT_MAX_OUTPUT_SIZE);
                        HAL_UART_Transmit(huart4, (uint8_t*)pcOutputString, strlen(pcOutputString), HAL_MAX_DELAY);
                    } while (xReturned != pdFALSE);

                    strcpy(cLastInputString, cInputString);
                    ucInputIndex = 0;
                    memset(cInputString, 0, sizeof(cInputString));
                    HAL_UART_Transmit(huart4, (uint8_t*)">", 1, HAL_MAX_DELAY);
                } else if ((cRxedChar == '\b') || (cRxedChar == cmdASCII_DEL)) {
                    if (ucInputIndex > 0) {
                        ucInputIndex--;
                        cInputString[ucInputIndex] = '\0';
                    }
                } else {
                    if ((cRxedChar >= ' ') && (cRxedChar <= '~')) {
                        if (ucInputIndex < cmdMAX_INPUT_SIZE) {
                            cInputString[ucInputIndex++] = cRxedChar;
                        }
                    }
                }

                xSemaphoreGive(xTxMutex);
            }
        }
    }
}
