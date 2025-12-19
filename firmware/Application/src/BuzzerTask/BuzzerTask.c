#include "BuzzerTask.h"
#include "ControlTask.h"  
#include "pwm_buzzer.h"
#include "SerialConsole.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

void vBuzzerTask(void *pvParameters)
{
    (void)pvParameters;

    PWM_Buzzer_Init();
    PWM_Buzzer_Stop();

    SerialConsoleWriteString("BuzzerTask: Initialized and Buzzer stopped.\r\n");

    uint8_t state;
    while (1)
    {
        if (xQueueReceive(xQueueBuzzerCommand, &state, portMAX_DELAY) == pdPASS)
        {
            if (state)
            {
               // SerialConsoleWriteString("BuzzerTask: Beep start.\r\n");
                PWM_Buzzer_Start();
                vTaskDelay(pdMS_TO_TICKS(200));
                PWM_Buzzer_Stop();
                //SerialConsoleWriteString("BuzzerTask: Beep stop.\r\n");
            }
        }
    }
}
