#include "LedTask.h"
#include "ControlTask.h"
#include <asf.h>
#include "SerialConsole.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#define RED_PIN    PIN_PA02
#define GREEN_PIN  PIN_PA20
#define BLUE_PIN   PIN_PA21

void vLedTask(void *pvParameters)
{
	(void)pvParameters;
	struct port_config pin_conf;
	port_get_config_defaults(&pin_conf);
	pin_conf.direction = PORT_PIN_DIR_OUTPUT;

	// 初始化为输出
	port_pin_set_config(RED_PIN, &pin_conf);
	port_pin_set_config(GREEN_PIN, &pin_conf);
	port_pin_set_config(BLUE_PIN, &pin_conf);

	// 默认全灭（active-low）
	port_pin_set_output_level(RED_PIN, false);
	port_pin_set_output_level(GREEN_PIN, false);
	port_pin_set_output_level(BLUE_PIN, false);

	SerialConsoleWriteString("LedTask: RGB pins initialized.\r\n");

	LedCommand_t cmd;
	
	while (1)
	{
		if (xQueueReceive(xQueueLedCommand, &cmd, portMAX_DELAY) == pdPASS)
		{	

			bool level = cmd.on ? true : false;  // 新：active-high


			switch (cmd.channel)
			{
				case LED_CHANNEL_RED:
				port_pin_set_output_level(RED_PIN, level);
				break;
				case LED_CHANNEL_GREEN:
				port_pin_set_output_level(GREEN_PIN, level);
				break;
				case LED_CHANNEL_BLUE:
				port_pin_set_output_level(BLUE_PIN, level);
				break;
				default:
				break;
			}
		}
	}
}
