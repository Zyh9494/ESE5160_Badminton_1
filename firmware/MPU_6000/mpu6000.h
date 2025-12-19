#ifndef MPU6000_H
#define MPU6000_H

#include <stdint.h>

// I2C address when AD0 pin is low
#define MPU6000_I2C_ADDR  0x68

// Register addresses
#define MPU6000_REG_PWR_MGMT_1   0x6B
#define MPU6000_REG_WHO_AM_I     0x75
#define MPU6000_REG_ACCEL_XOUT_H 0x3B
#define MPU6000_REG_GYRO_XOUT_H  0x43

// Public API
void mpu6000_init(void);
uint8_t mpu6000_who_am_i(void);
void mpu6000_read_accel(int16_t *ax, int16_t *ay, int16_t *az);
void mpu6000_read_gyro(int16_t *gx, int16_t *gy, int16_t *gz);

#endif
