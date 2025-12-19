#include "led.h"
#include <stdint.h>

// Define the GPIO pin connected to WS2812B data line
#define WS2812B_PIN 2  // For example, using pin PA02

// Define number of LEDs in the strip
#define LED_COUNT 16

// Example of simple animation patterns
void rainbow_cycle(uint8_t wait);
void color_wipe(RGB_Color_t color, uint8_t wait);
void theater_chase(RGB_Color_t color, uint8_t wait);

// Simple delay function
void delay_ms(uint32_t ms) {
    for (volatile uint32_t i = 0; i < ms * (SYSTEM_CLOCK_FREQ / 10000); i++) {
        // Empty loop to create delay
    }
}

int main(void) {
    // Initialize system clock
    SystemInit();
    
    // Initialize WS2812B LED strip
    if (ws2812b_init(WS2812B_PIN, LED_COUNT) != 0) {
        // Initialization failed, handle error
        while (1) {}
    }
    
    // Clear all LEDs
    ws2812b_clear();
    ws2812b_update();
    
    // Main loop
    while (1) {
        // Example animations
        
        // Fill with red, green, and blue
        color_wipe(ws2812b_color(255, 0, 0), 50);  // Red
        color_wipe(ws2812b_color(0, 255, 0), 50);  // Green
        color_wipe(ws2812b_color(0, 0, 255), 50);  // Blue
        
        // Theater chase animation
        theater_chase(ws2812b_color(127, 127, 127), 50); // White
        theater_chase(ws2812b_color(127, 0, 0), 50);     // Red
        theater_chase(ws2812b_color(0, 0, 127), 50);     // Blue
        
        // Rainbow cycle animation
        rainbow_cycle(5);
    }
}

// Fill the dots one after the other with a color
void color_wipe(RGB_Color_t color, uint8_t wait) {
    for (uint16_t i = 0; i < LED_COUNT; i++) {
        ws2812b_set_led(i, color);
        ws2812b_update();
        delay_ms(wait);
    }
}

// Theater chase animation
void theater_chase(RGB_Color_t color, uint8_t wait) {
    RGB_Color_t off = ws2812b_color(0, 0, 0);
    
    for (int j = 0; j < 10; j++) {  // do 10 cycles
        for (int q = 0; q < 3; q++) {
            // Turn every third pixel on
            for (int i = 0; i < LED_COUNT; i += 3) {
                if (i + q < LED_COUNT) {
                    ws2812b_set_led(i + q, color);
                }
            }
            ws2812b_update();
            
            delay_ms(wait);
            
            // Turn every third pixel off
            for (int i = 0; i < LED_COUNT; i += 3) {
                if (i + q < LED_COUNT) {
                    ws2812b_set_led(i + q, off);
                }
            }
        }
    }
}

// Rainbow cycle animation
void rainbow_cycle(uint8_t wait) {
    uint16_t i, j;
    
    for (j = 0; j < 256; j++) {
        for (i = 0; i < LED_COUNT; i++) {
            // Calculate color based on position and cycle
            uint8_t pos = ((i * 256 / LED_COUNT) + j) & 255;
            uint8_t r, g, b;
            
            if (pos < 85) {
                r = 255 - pos * 3;
                g = 0;
                b = pos * 3;
            } else if (pos < 170) {
                pos -= 85;
                r = 0;
                g = pos * 3;
                b = 255 - pos * 3;
            } else {
                pos -= 170;
                r = pos * 3;
                g = 255 - pos * 3;
                b = 0;
            }
            
            ws2812b_set_led(i, ws2812b_color(r, g, b));
        }
        ws2812b_update();
        delay_ms(wait);
    }
}