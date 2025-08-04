#ifndef __UART_COMMAND_CONSOLE_H__
#define __UART_COMMAND_CONSOLE_H__

#include "stdint.h"
#include "FreeRTOS.h"

void vUARTCommandConsoleStart(UART_HandleTypeDef *huart,uint16_t usStackSize, UBaseType_t uxPriority);

#endif //__UART_COMMAND_CONSOLE_H__
