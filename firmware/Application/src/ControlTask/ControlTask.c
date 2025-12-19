#include "ControlTask.h"
#include "SensorTask.h"
#include "SerialConsole.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "mpu6000.h"
#include "LedTask.h"
#include "WifiHandlerThread/WifiHandler.h"

QueueHandle_t xQueueControlCommand;
QueueHandle_t xQueueLedCommand;
QueueHandle_t xQueueBuzzerCommand;

void vControlTask(void *pvParameters)
{
	(void)pvParameters;

	xQueueControlCommand = xQueueCreate(10, sizeof(ControlCommand_t));
	xQueueLedCommand     = xQueueCreate(10, sizeof(LedCommand_t));  // Updated type
	xQueueBuzzerCommand  = xQueueCreate(10, sizeof(uint8_t));

	if (!xQueueControlCommand || !xQueueLedCommand || !xQueueBuzzerCommand) {
		SerialConsoleWriteString("ControlTask: Failed to create queues!\r\n");
		vTaskSuspend(NULL);
	}

	SerialConsoleWriteString("ControlTask started.\r\n");

	SystemMode_t mode = TRAINING_MODE;
	bool running = false;
	int hitCount = 0;

	while (1)
	{
		ControlCommand_t cmd;
		if (xQueueReceive(xQueueControlCommand, &cmd, pdMS_TO_TICKS(20)) == pdPASS)
		{
			if (cmd == CONTROL_CHANGE_MODE)
			{
				mode = (mode == TRAINING_MODE) ? COMPETITION_MODE : TRAINING_MODE;
				SerialConsoleWriteString(mode == TRAINING_MODE ? "Mode: Training\r\n" : "Mode: Competition\r\n");

				// Flash red LED twice
				for (int i = 0; i < 2; i++) {
					LedCommand_t on = { .channel = LED_CHANNEL_RED, .on = true };
					LedCommand_t off = { .channel = LED_CHANNEL_RED, .on = false };
					xQueueSend(xQueueLedCommand, &on, 0);
					vTaskDelay(pdMS_TO_TICKS(100));
					xQueueSend(xQueueLedCommand, &off, 0);
					vTaskDelay(pdMS_TO_TICKS(200));
				}
			}
			else if (cmd == CONTROL_START_STOP)
			{
				running = !running;

				if (!running)
				{
					if (mode == TRAINING_MODE)
					{
						if (hitCount >= 100) {
							SerialConsoleWriteString("Training complete\r\n");
							} else {
							SerialConsoleWriteString("Training interrupted\r\n");
						}

						for (int i = 0; i < 2; i++) {
							LedCommand_t on = { .channel = LED_CHANNEL_RED, .on = true };
							LedCommand_t off = { .channel = LED_CHANNEL_RED, .on = false };
							xQueueSend(xQueueLedCommand, &on, 0);
							vTaskDelay(pdMS_TO_TICKS(100));
							xQueueSend(xQueueLedCommand, &off, 0);
							vTaskDelay(pdMS_TO_TICKS(200));
						}
					}
					else {
						SerialConsoleWriteString("Competition stopped.\r\n");
					}

					hitCount = 0;
				}
				else {
					SerialConsoleWriteString("Session started.\r\n");
				}
			}
		}

		if (running)
		{
			if (mpu6000_detect_hit())
			{
				hitCount++;

				LedCommand_t on = {
					.channel = (mode == TRAINING_MODE) ? LED_CHANNEL_GREEN : LED_CHANNEL_BLUE,
					.on = true
				};
				LedCommand_t off = on;
				off.on = false;

				xQueueSend(xQueueLedCommand, &on, 0);
				vTaskDelay(pdMS_TO_TICKS(100));
				xQueueSend(xQueueLedCommand, &off, 0);

				uint8_t buzz = 1;
				xQueueSend(xQueueBuzzerCommand, &buzz, 0);

				char msg[64];
				snprintf(msg, sizeof(msg), "Hit count: %d\r\n", hitCount);
				SerialConsoleWriteString(msg);
				WifiPublishHitCount(mode, hitCount);				
			}
		}

		vTaskDelay(pdMS_TO_TICKS(10));
	}
}
