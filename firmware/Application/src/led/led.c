#include "led.h"

// Simple cycle-based delay (not precise, for WS2812 this can work with tuning)

// Initialize PB02 as output
void led_init(void)
{
	PORT->Group[1].DIRSET.reg = (1 << (LED_DATA_PIN & 0x1F));   // Set PB02 as output
	PORT->Group[1].OUTCLR.reg = (1 << (LED_DATA_PIN & 0x1F));   // Set low initially
}

// Send 1 bit to WS2812 LED
static void send_bit(uint8_t bit)
{
	if (bit) {
		PORT->Group[1].OUTSET.reg = (1 << (LED_DATA_PIN & 0x1F)); // High
		delay_cycles(15); // ~0.7us
		PORT->Group[1].OUTCLR.reg = (1 << (LED_DATA_PIN & 0x1F)); // Low
		delay_cycles(6);  // ~0.35us
		} else {
		PORT->Group[1].OUTSET.reg = (1 << (LED_DATA_PIN & 0x1F)); // High
		delay_cycles(6);  // ~0.35us
		PORT->Group[1].OUTCLR.reg = (1 << (LED_DATA_PIN & 0x1F)); // Low
		delay_cycles(15); // ~0.7us
	}
}

// Send 8 bits (1 byte)
static void send_byte(uint8_t byte)
{
	for (int i = 7; i >= 0; i--) {
		send_bit((byte >> i) & 0x01);
	}
}

// Send full 24-bit GRB color to LED
void led_set_color(uint8_t red, uint8_t green, uint8_t blue)
{
	send_byte(green);  // WS2812 expects GRB order
	send_byte(red);
	send_byte(blue);
}

// Public API to turn off the LED
void led_turn_off(void)
{
	led_set_color(0, 0, 0);
}
