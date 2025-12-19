/**
 * @file main21.c
 * @brief Main application for badminton training system with MPU6000 and FreeRTOS
 * @date 2025-04-30
 */

#include <errno.h>
#include "CliThread/CliThread.h"
#include "FreeRTOS.h"
#include "I2cDriver/I2cDriver.h"
#include "SerialConsole.h"
#include "asf.h"
#include "driver/include/m2m_wifi.h"
#include "main.h"
#include "stdio_serial.h"
#include "WifiHandlerThread/WifiHandler.h"

#include "ButtonTask.h"
#include "ControlTask.h"
#include "SensorTask.h"
#include "LedTask.h"
#include "BuzzerTask.h"
#include "CliThread.h"

/**** Task Handles ****/
static TaskHandle_t buttonTaskHandle = NULL;
static TaskHandle_t controlTaskHandle = NULL;
static TaskHandle_t sensorTaskHandle = NULL;
static TaskHandle_t ledTaskHandle = NULL;
static TaskHandle_t buzzerTaskHandle = NULL;
static TaskHandle_t daemonTaskHandle = NULL;
static TaskHandle_t wifiTaskHandle = NULL;      //!< Wifi task handle
static TaskHandle_t cliTaskHandle = NULL;       //!< CLI task handle


char bufferPrint[64];

/**** Function Prototypes ****/
static void StartTasks(void);
void vApplicationDaemonTaskStartupHook(void);
void vApplicationIdleHook(void);
void vApplicationStackOverflowHook(void);
void vApplicationMallocFailedHook(void);
void vApplicationTickHook(void);


int main(void)
{
    system_init();
    vTraceEnable(TRC_START);
    vTaskStartScheduler();
    return 0;
}

void vApplicationDaemonTaskStartupHook(void)
{
    InitializeSerialConsole();
    SerialConsoleWriteString("\r\n-----Badminton Training System Main-----\r\n");

    if (I2cInitializeDriver() != STATUS_OK) {
        SerialConsoleWriteString("Error initializing I2C driver!\r\n");
    } else {
        SerialConsoleWriteString("I2C driver initialized.\r\n");
    }

    StartTasks();
    vTaskSuspend(daemonTaskHandle);
}

static void StartTasks(void)
{
    snprintf(bufferPrint, sizeof(bufferPrint), "Heap before tasks: %u\r\n", xPortGetFreeHeapSize());
    SerialConsoleWriteString(bufferPrint);
	
    if (xTaskCreate(vCommandConsoleTask, "CLI_TASK", CLI_TASK_SIZE, NULL, CLI_PRIORITY, &cliTaskHandle) != pdPASS) {
	    SerialConsoleWriteString("ERR: CLI task could not be initialized!\r\n");
    }

    snprintf(bufferPrint, 64, "Heap after starting CLI: %d\r\n", xPortGetFreeHeapSize());
    SerialConsoleWriteString(bufferPrint);
    // Control Task first
    if (xTaskCreate(vControlTask, "CONTROL_TASK", 512, NULL, 4, &controlTaskHandle) != pdPASS)
        SerialConsoleWriteString("ERR: Control task init failed!\r\n");

    snprintf(bufferPrint, sizeof(bufferPrint), "Heap after Control: %u\r\n", xPortGetFreeHeapSize());
    SerialConsoleWriteString(bufferPrint);

    if (xTaskCreate(vSensorTask, "SENSOR_TASK", 256, NULL, 3, &sensorTaskHandle) != pdPASS)
        SerialConsoleWriteString("ERR: Sensor task init failed!\r\n");

    snprintf(bufferPrint, sizeof(bufferPrint), "Heap after Sensor: %u\r\n", xPortGetFreeHeapSize());
    SerialConsoleWriteString(bufferPrint);
	
	if (xTaskCreate(vWifiTask, "WIFI_TASK", WIFI_TASK_SIZE, NULL, 2, &wifiTaskHandle) != pdPASS) {
        SerialConsoleWriteString("ERR: WIFI task could not be initialized!\r\n");
    }
	
	snprintf(bufferPrint, sizeof(bufferPrint), "Heap after wifi: %u\r\n", xPortGetFreeHeapSize());
	SerialConsoleWriteString(bufferPrint);

    if (xTaskCreate(vButtonTask, "BUTTON_TASK", 256, NULL, 3, &buttonTaskHandle) != pdPASS)
        SerialConsoleWriteString("ERR: Button task init failed!\r\n");

    snprintf(bufferPrint, sizeof(bufferPrint), "Heap after Button: %u\r\n", xPortGetFreeHeapSize());
    SerialConsoleWriteString(bufferPrint);

    if (xTaskCreate(vLedTask, "LED_TASK", 128, NULL, 1, &ledTaskHandle) != pdPASS)
        SerialConsoleWriteString("ERR: LED task init failed!\r\n");

    snprintf(bufferPrint, sizeof(bufferPrint), "Heap after LED: %u\r\n", xPortGetFreeHeapSize());
    SerialConsoleWriteString(bufferPrint);

    if (xTaskCreate(vBuzzerTask, "BUZZER_TASK", 128, NULL, 1, &buzzerTaskHandle) != pdPASS)
        SerialConsoleWriteString("ERR: Buzzer task init failed!\r\n");

    snprintf(bufferPrint, sizeof(bufferPrint), "Heap after Buzzer: %u\r\n", xPortGetFreeHeapSize());
    SerialConsoleWriteString(bufferPrint);
}

/**** FreeRTOS Error Hooks ****/
void vApplicationMallocFailedHook(void)
{
    SerialConsoleWriteString("FREERTOS: malloc failed!\r\n");
    while (1);
}

void vApplicationStackOverflowHook(void)
{
    SerialConsoleWriteString("FREERTOS: stack overflow!\r\n");
    while (1);
}

#include "MCHP_ATWx.h"
void vApplicationTickHook(void)
{
    SysTick_Handler_MQTT();
}

