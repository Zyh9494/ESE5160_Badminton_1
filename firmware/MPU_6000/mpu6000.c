#include "mpu6000.h"
#include "i2c_master.h"
#include <util/delay.h>

// Read a single byte from a register
static uint8_t mpu_read_register(uint8_t reg) {
    i2c_start(MPU6000_I2C_ADDR << 1);
    i2c_write(reg);
    i2c_start((MPU6000_I2C_ADDR << 1) | 0x01);
    uint8_t val = i2c_read_nack();
    i2c_stop();
    return val;
}

// Write a single byte to a register
static void mpu_write_register(uint8_t reg, uint8_t value) {
    i2c_start(MPU6000_I2C_ADDR << 1);
    i2c_write(reg);
    i2c_write(value);
    i2c_stop();
}

// Initialize the MPU-6000
void mpu6000_init(void) {
    i2c_init(); // Initialize I2C master
    _delay_ms(100); // Wait for sensor power-up
    mpu_write_register(MPU6000_REG_PWR_MGMT_1, 0x00); // Wake up MPU-6000
    _delay_ms(10);
}

// Read WHO_AM_I register to verify device presence
uint8_t mpu6000_who_am_i(void) {
    return mpu_read_register(MPU6000_REG_WHO_AM_I);
}

// Read two bytes from consecutive registers and combine into a signed 16-bit value
static int16_t mpu_read_word(uint8_t reg_high) {
    i2c_start(MPU6000_I2C_ADDR << 1);
    i2c_write(reg_high);
    i2c_start((MPU6000_I2C_ADDR << 1) | 0x01);
    uint8_t high = i2c_read_ack();
    uint8_t low = i2c_read_nack();
    i2c_stop();
    return (int16_t)((high << 8) | low);
}

// Read 3-axis accelerometer data
void mpu6000_read_accel(int16_t *ax, int16_t *ay, int16_t *az) {
    *ax = mpu_read_word(MPU6000_REG_ACCEL_XOUT_H);
    *ay = mpu_read_word(MPU6000_REG_ACCEL_XOUT_H + 2);
    *az = mpu_read_word(MPU6000_REG_ACCEL_XOUT_H + 4);
}

// Read 3-axis gyroscope data
void mpu6000_read_gyro(int16_t *gx, int16_t *gy, int16_t *gz) {
    *gx = mpu_read_word(MPU6000_REG_GYRO_XOUT_H);
    *gy = mpu_read_word(MPU6000_REG_GYRO_XOUT_H + 2);
    *gz = mpu_read_word(MPU6000_REG_GYRO_XOUT_H + 4);
}
