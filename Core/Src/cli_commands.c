/*
 * cli_commands.c
 *
 *  Created on: Aug 4, 2025
 *      Author: fatih.elibol
 */

#include "FreeRTOS.h"
#include "FreeRTOS_CLI.h"
#include "string.h"
#include "stdio.h"
#include "cli_commands.h"
#include "main.h"

static BaseType_t prvHelloCommand(char *pcWriteBuffer, size_t xWriteBufferLen, const char *pcCommandString){

    snprintf(pcWriteBuffer, xWriteBufferLen, "Hello from CLI!\r\n");
    return pdFALSE;
}

// LED ON
static BaseType_t prvLEDOnCommand(char *pcWriteBuffer, size_t xWriteBufferLen, const char *pcCommandString) {
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_SET);
    snprintf(pcWriteBuffer, xWriteBufferLen, "LED turned ON\r\n");
    return pdFALSE;
}

// LED OFF
static BaseType_t prvLEDOffCommand(char *pcWriteBuffer, size_t xWriteBufferLen, const char *pcCommandString) {
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_12, GPIO_PIN_RESET);
    snprintf(pcWriteBuffer, xWriteBufferLen, "LED turned OFF\r\n");
    return pdFALSE;
}

static BaseType_t prvLEDStatusCommand(char *pcWriteBuffer, size_t xWriteBufferLen, const char *pcCommandString) {
    GPIO_PinState state = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_12);
    snprintf(pcWriteBuffer, xWriteBufferLen, "LED is %s\r\n", state == GPIO_PIN_SET ? "ON" : "OFF");
    return pdFALSE;
}

// Kayıt
void vRegisterCLICommands(void) {
    static const CLI_Command_Definition_t xHelloCommand =
    {
        "hello",
        "hello: Prints Hello\r\n",
        prvHelloCommand,
        0
    };

	static const CLI_Command_Definition_t xLEDOn = {
        "led_on",
        "led_on: Turns the LED on\r\n",
        prvLEDOnCommand,
        0
    };
    static const CLI_Command_Definition_t xLEDOff = {
        "led_off",
        "led_off: Turns the LED off\r\n",
        prvLEDOffCommand,
        0
    };
    static const CLI_Command_Definition_t xLEDStatus = {
        "led_status",
        "led_status: Reports LED state\r\n",
        prvLEDStatusCommand,
        0
    };

    FreeRTOS_CLIRegisterCommand(&xHelloCommand);
    FreeRTOS_CLIRegisterCommand(&xLEDOn);
    FreeRTOS_CLIRegisterCommand(&xLEDOff);
    FreeRTOS_CLIRegisterCommand(&xLEDStatus);
}
