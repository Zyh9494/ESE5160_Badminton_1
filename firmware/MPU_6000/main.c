#include <avr/io.h>
#include <util/delay.h>
#include <stdio.h>
#include "uart.h"
#include "mpu6000.h"

int main(void) {
    uart_init();
    mpu6000_init();

    uint8_t id = mpu6000_who_am_i();
    printf("WHO_AM_I: 0x%02X\r\n", id); // Expect 0x68

    int16_t ax, ay, az, gx, gy, gz;

    while (1) {
        mpu6000_read_accel(&ax, &ay, &az);
        mpu6000_read_gyro(&gx, &gy, &gz);
        printf("ACC: %d %d %d | GYRO: %d %d %d\r\n", ax, ay, az, gx, gy, gz);
        _delay_ms(500);
    }
}
