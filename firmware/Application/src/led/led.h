#ifndef LED_H_
#define LED_H_

#include <asf.h>

#define LED_DATA_PIN PIN_PB02  // Confirm this is your actual LED data pin

// Initialize the LED GPIO pin
void led_init(void);

// Set LED color using RGB format (0-255)
void led_set_color(uint8_t red, uint8_t green, uint8_t blue);

// Turn off the LED
void led_turn_off(void);

#endif /* LED_H_ */
