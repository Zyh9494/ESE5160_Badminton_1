/**
 * @file main21.c
 * @brief Main application for testing MPU6000 functionality
 * @date 2025-04-27
 */

/****
 * Includes
 ******************************************************************************/
#include <errno.h>
#include "mpu6000.h"
#include "mpu6000_task.h" // For MPU6000_Task()
#include "CliThread/CliThread.h"
#include "FreeRTOS.h"
#include "I2cDriver/I2cDriver.h"
#include "SerialConsole.h"
#include "asf.h"
#include "driver/include/m2m_wifi.h"
#include "main.h"
#include "stdio_serial.h"

/****
 * Defines and Types
 ******************************************************************************/
#define APP_TASK_ID 0 /**< @brief ID for the application task */
#define CLI_TASK_ID 1 /**< @brief ID for the command line interface task */

/****
 * Local Function Declarations
 ******************************************************************************/
void vApplicationIdleHook(void);
static void StartTasks(void);
void vApplicationDaemonTaskStartupHook(void);
void vApplicationStackOverflowHook(void);
void vApplicationMallocFailedHook(void);
void vApplicationTickHook(void);

/****
 * Variables
 ******************************************************************************/
static TaskHandle_t cliTaskHandle = NULL;
static TaskHandle_t daemonTaskHandle = NULL;
char bufferPrint[64];

/**
 * @brief Main application function.
 * Application entry point.
 * @return int
 */
int main(void) {
    system_init();
    vTraceEnable(TRC_START);
    vTaskStartScheduler();
    return 0;
}

/**
 * @brief Initialization code for all subsystems that require FreeRTOS.
 */
void vApplicationDaemonTaskStartupHook(void) {
    InitializeSerialConsole();
    SerialConsoleWriteString("\r\n\r\n-----ESE516 Main Program (MPU6000 Test)-----\r\n");

    SerialConsoleWriteString("\r\n\r\nInitialize HW...\r\n");
    if (I2cInitializeDriver() != STATUS_OK) {
        SerialConsoleWriteString("Error initializing I2C Driver!\r\n");
    } else {
        SerialConsoleWriteString("Initialized I2C Driver!\r\n");
    }

    // Initialize MPU6000
    if (mpu6000_init() == 0) {
        SerialConsoleWriteString("MPU6000 Initialized successfully!\r\n");

        uint8_t who_am_i = 0;
        if (mpu6000_read_who_am_i(&who_am_i) == 0) {
            char buf[64];
            snprintf(buf, sizeof(buf), "MPU6000 WHO_AM_I = 0x%02X (Expected 0x68)\r\n", who_am_i);
            SerialConsoleWriteString(buf);
        } else {
            SerialConsoleWriteString("Error reading MPU6000 WHO_AM_I register.\r\n");
        }
    } else {
        SerialConsoleWriteString("Error initializing MPU6000!\r\n");
    }

    // Create MPU6000 readout task
    if (xTaskCreate(MPU6000_Task, "MPU6000_TASK", 512, NULL, 2, NULL) != pdPASS) {
        SerialConsoleWriteString("ERR: MPU6000 task could not be initialized!\r\n");
    }

    StartTasks();
    vTaskSuspend(daemonTaskHandle);
}

/**
 * @brief Start CLI task (optional for testing).
 */
static void StartTasks(void) {
    snprintf(bufferPrint, sizeof(bufferPrint), "Heap before starting tasks: %d\r\n", xPortGetFreeHeapSize());
    SerialConsoleWriteString(bufferPrint);

    if (xTaskCreate(vCommandConsoleTask, "CLI_TASK", CLI_TASK_SIZE, NULL, CLI_PRIORITY, &cliTaskHandle) != pdPASS) {
        SerialConsoleWriteString("ERR: CLI task could not be initialized!\r\n");
    }

    snprintf(bufferPrint, sizeof(bufferPrint), "Heap after starting CLI: %d\r\n", xPortGetFreeHeapSize());
    SerialConsoleWriteString(bufferPrint);
}

/**
 * @brief FreeRTOS hook functions for error handling.
 */
void vApplicationMallocFailedHook(void) {
    SerialConsoleWriteString("Error on memory allocation on FREERTOS!\r\n");
    while (1);
}

void vApplicationStackOverflowHook(void) {
    SerialConsoleWriteString("Error on stack overflow on FREERTOS!\r\n");
    while (1);
}

#include "MCHP_ATWx.h"
void vApplicationTickHook(void) {
    SysTick_Handler_MQTT();
}
