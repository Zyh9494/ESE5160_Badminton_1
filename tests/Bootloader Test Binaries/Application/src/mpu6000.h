#ifndef MPU6000_H_
#define MPU6000_H_

#include <stdint.h>
#include <stdbool.h>

/* MPU6000 I2C Address */
#define MPU6000_ADDR         (0x68)

/* MPU6000 Registers */
#define MPU6000_REG_WHO_AM_I        0x75
#define MPU6000_REG_ACCEL_XOUT_H    0x3B
#define MPU6000_REG_GYRO_XOUT_H     0x43

// Initialize MPU6000 (wake up)
int mpu6000_init(void);

// Read WHO_AM_I register
int mpu6000_read_who_am_i(uint8_t *who_am_i);

// Read accelerometer data
int mpu6000_read_accel(int16_t *ax, int16_t *ay, int16_t *az);

// Read gyroscope data
int mpu6000_read_gyro(int16_t *gx, int16_t *gy, int16_t *gz);

// Calibrate accelerometer (offset compensation)
void mpu6000_calibrate(void);

// Detect swing event
bool mpu6000_detect_swing(void);

// Detect hit event
bool mpu6000_detect_hit(void);

#endif /* MPU6000_H_ */
