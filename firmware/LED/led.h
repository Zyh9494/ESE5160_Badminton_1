#ifndef LED_H
#define LED_H

#include <stdint.h>

// Color structure for RGB values
typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} RGB_Color_t;

/**
 * @brief Initialize the WS2812B LED strip
 * 
 * @param pin_number GPIO pin number connected to the WS2812B data line
 * @param led_count Number of LEDs in the strip
 * @return int 0 if successful, non-zero otherwise
 */
int ws2812b_init(uint32_t pin_number, uint16_t led_count);

/**
 * @brief Set the color of a specific LED
 * 
 * @param led_index Index of the LED (0 to led_count-1)
 * @param color RGB color to set
 * @return int 0 if successful, non-zero otherwise
 */
int ws2812b_set_led(uint16_t led_index, RGB_Color_t color);

/**
 * @brief Set all LEDs to the same color
 * 
 * @param color RGB color to set
 * @return int 0 if successful, non-zero otherwise
 */
int ws2812b_set_all_leds(RGB_Color_t color);

/**
 * @brief Update the LED strip with current color values
 * 
 * @return int 0 if successful, non-zero otherwise
 */
int ws2812b_update(void);

/**
 * @brief Create a color from RGB values
 * 
 * @param r Red component (0-255)
 * @param g Green component (0-255)
 * @param b Blue component (0-255)
 * @return RGB_Color_t The resulting color structure
 */
RGB_Color_t ws2812b_color(uint8_t r, uint8_t g, uint8_t b);

/**
 * @brief Clear all LEDs (set to off/black)
 * 
 * @return int 0 if successful, non-zero otherwise
 */
int ws2812b_clear(void);

#endif /* WS2812B_H */