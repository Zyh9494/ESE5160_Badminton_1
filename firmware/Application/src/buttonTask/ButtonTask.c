/**
 * @file ButtonTask.c
 * @brief Task to handle button events and send them to ControlTask
 */

#include "ButtonTask.h"
#include "ControlTask.h"
#include "port.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "SerialConsole.h"

#define BUTTON_STABLE_COUNT 3

volatile bool modeButtonState = false;       // MQTT?????false?
volatile bool startStopButtonState = false;  // MQTT?????false?
volatile bool modeButtonChanged = false;
volatile bool startStopButtonChanged = false;

void vButtonTask(void *pvParameters)
{
    (void)pvParameters;

    // Configure PB03 and PB23 as input with internal pull-up
    PORT->Group[1].DIRCLR.reg = (1 << 3) | (1 << 2); // ÊäÈë
    PORT->Group[1].PINCFG[3].reg |= PORT_PINCFG_INEN | PORT_PINCFG_PULLEN;
    PORT->Group[1].PINCFG[2].reg |= PORT_PINCFG_INEN | PORT_PINCFG_PULLEN;
    PORT->Group[1].OUTSET.reg |= (1 << 3) | (1 << 2); // ÉÏÀ­

    bool prevButton1State = true;
    bool prevButton2State = true;
    int debounce1 = 0;
    int debounce2 = 0;

    SerialConsoleWriteString("ButtonTask: Configured PB03 and PB02 as input with pull-up.\r\n");

    while (1)
    {
        bool currButton1State = port_pin_get_input_level(PIN_PB03); // Mode change
        bool currButton2State = port_pin_get_input_level(PIN_PB02); // Start/stop

        // Button 1
		// Button 1: Mode Toggle
		if (!currButton1State) {
			if (debounce1 < BUTTON_STABLE_COUNT) debounce1++;
			} else {
			debounce1 = 0;
		}

		if (debounce1 == BUTTON_STABLE_COUNT && prevButton1State) {
			modeButtonState = !modeButtonState;             // ????
			modeButtonChanged = true;                       // ??MQTT??
			ControlCommand_t cmd = CONTROL_CHANGE_MODE;     // ??????
			xQueueSend(xQueueControlCommand, &cmd, 0);
			prevButton1State = false;
		}
		if (currButton1State) prevButton1State = true;
        
       // Button 2: Start/Stop Toggle
       if (!currButton2State) {
	       if (debounce2 < BUTTON_STABLE_COUNT) debounce2++;
	       } else {
	       debounce2 = 0;
       }

       if (debounce2 == BUTTON_STABLE_COUNT && prevButton2State) {
	       startStopButtonState = !startStopButtonState;
	       startStopButtonChanged = true;
	       ControlCommand_t cmd = CONTROL_START_STOP;
	       xQueueSend(xQueueControlCommand, &cmd, 0);
	       prevButton2State = false;
       }
       if (currButton2State) prevButton2State = true;


        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
