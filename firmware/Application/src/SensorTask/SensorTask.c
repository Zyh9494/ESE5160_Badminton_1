#include "SensorTask.h"
#include "mpu6000.h"
#include "mpu6000_task.h"
#include "SerialConsole.h"
#include "FreeRTOS.h"
#include "task.h"

void vSensorTask(void *pvParameters)
{
	(void)pvParameters;

	for (;;)
	{
		int16_t ax, ay, az;
		int16_t gx, gy, gz;

		if (mpu6000_read_accel(&ax, &ay, &az) == 0 &&
		mpu6000_read_gyro(&gx, &gy, &gz) == 0)
		{
			/*char buf[128];
			snprintf(buf, sizeof(buf),
			"ACC [mg]: X=%d, Y=%d, Z=%d | GYRO [mdps]: X=%d, Y=%d, Z=%d\r\n",
			ax, ay, az, gx, gy, gz);
			SerialConsoleWriteString(buf);
			*/
		}

		if (mpu6000_detect_swing()) {
			SerialConsoleWriteString("Swing Detected!\r\n");
		}

		if (mpu6000_detect_hit()) {
			SerialConsoleWriteString("Hit Detected!\r\n");
		}

		vTaskDelay(pdMS_TO_TICKS(100));
	}
}
