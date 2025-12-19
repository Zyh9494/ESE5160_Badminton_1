#include "mpu6000.h"
#include "I2cDriver/I2cDriver.h"
#include "FreeRTOS.h"
#include "task.h"
#include "math.h"

#define I2C_TIMEOUT pdMS_TO_TICKS(100)
#define HIT_WINDOW_MS 500 // 500ms window after swing to allow hit detection

// Calibration offsets
static int16_t accel_x_offset = 0;
static int16_t accel_y_offset = 0;
static int16_t accel_z_offset = 0;

// Swing detection flag
static bool swing_detected = false;
// Time when swing was detected
static TickType_t swing_detected_time = 0;

int mpu6000_init(void) {
	I2C_Data packet;
	uint8_t reg_data[2];

	reg_data[0] = 0x6B; // Register address
	reg_data[1] = 0x00; // Data to write (wake up)

	packet.address = MPU6000_ADDR;
	packet.msgOut = reg_data;
	packet.lenOut = 2;
	packet.msgIn = NULL;
	packet.lenIn = 0;

	return I2cWriteDataWait(&packet, I2C_TIMEOUT);
}

int mpu6000_read_who_am_i(uint8_t *who_am_i) {
	I2C_Data packet;
	uint8_t reg = MPU6000_REG_WHO_AM_I;

	packet.address = MPU6000_ADDR;
	packet.msgOut = &reg;
	packet.lenOut = 1;
	packet.msgIn = who_am_i;
	packet.lenIn = 1;

	return I2cReadDataWait(&packet, I2C_TIMEOUT, I2C_TIMEOUT);
}

static int mpu6000_read_axes(uint8_t start_reg, int16_t *x, int16_t *y, int16_t *z) {
	uint8_t buf[6];
	I2C_Data packet;

	packet.address = MPU6000_ADDR;
	packet.msgOut = &start_reg;
	packet.lenOut = 1;
	packet.msgIn = buf;
	packet.lenIn = 6;

	if (I2cReadDataWait(&packet, I2C_TIMEOUT, I2C_TIMEOUT) != 0)
	return -1;

	*x = (int16_t)((buf[0] << 8) | buf[1]);
	*y = (int16_t)((buf[2] << 8) | buf[3]);
	*z = (int16_t)((buf[4] << 8) | buf[5]);
	return 0;
}

int mpu6000_read_accel(int16_t *ax, int16_t *ay, int16_t *az) {
	return mpu6000_read_axes(MPU6000_REG_ACCEL_XOUT_H, ax, ay, az);
}

int mpu6000_read_gyro(int16_t *gx, int16_t *gy, int16_t *gz) {
	return mpu6000_read_axes(MPU6000_REG_GYRO_XOUT_H, gx, gy, gz);
}

// Calibration: take average of 100 samples
void mpu6000_calibrate(void) {
	int32_t sum_x = 0, sum_y = 0, sum_z = 0;
	int16_t ax, ay, az;

	for (int i = 0; i < 100; i++) {
		if (mpu6000_read_accel(&ax, &ay, &az) == 0) {
			sum_x += ax;
			sum_y += ay;
			sum_z += az;
		}
		vTaskDelay(pdMS_TO_TICKS(10));
	}

	accel_x_offset = sum_x / 100;
	accel_y_offset = sum_y / 100;
	accel_z_offset = sum_z / 100;
}

// Detect swing using delta gyro values
bool mpu6000_detect_swing(void) {
	int16_t gx, gy, gz;
	static int16_t prev_gx = 0, prev_gy = 0, prev_gz = 0;

	if (mpu6000_read_gyro(&gx, &gy, &gz) != 0) {
		return false;
	}

	int16_t delta_gx = gx - prev_gx;
	int16_t delta_gy = gy - prev_gy;
	int16_t delta_gz = gz - prev_gz;

	float gyro_magnitude = sqrtf(delta_gx * delta_gx + delta_gy * delta_gy + delta_gz * delta_gz);

	prev_gx = gx;
	prev_gy = gy;
	prev_gz = gz;

	if (gyro_magnitude > 20000.0f) { // Adjust threshold for detecting swing
		swing_detected = true;
		swing_detected_time = xTaskGetTickCount(); // Record swing detection time
		return true;
	}

	return false;
}

// Detect hit only if swing has been detected recently
bool mpu6000_detect_hit(void) {
	if (!swing_detected) {
		return false;
	}

	// Check if still within the HIT_WINDOW
	TickType_t now = xTaskGetTickCount();
	if ((now - swing_detected_time) > pdMS_TO_TICKS(HIT_WINDOW_MS)) {
		swing_detected = false; // Invalidate swing if too much time has passed
		return false;
	}

	int16_t ax, ay, az;
	if (mpu6000_read_accel(&ax, &ay, &az) != 0) {
		return false;
	}

	ax -= accel_x_offset;
	ay -= accel_y_offset;
	az -= accel_z_offset;

	float magnitude = sqrtf(ax * ax + ay * ay + az * az);

	if (magnitude > 35000.0f) { // Threshold for hit
		swing_detected = false; // Reset after a successful hit
		return true;
	}

	return false;
}
