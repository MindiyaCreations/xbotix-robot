#ifndef INC_FASTLED_H_
#define INC_FASTLED_H_

#define NUM_LEDS          2        // Total number of LEDs in your strip

#define WS2812_BIT_0      84        // CCR value for a logic '0'
#define WS2812_BIT_1      216       // CCR value for a logic '1'
#define RESET_CYCLES      100       // Number of 800kHz cycles for the >50us reset pulse

#define BITS_PER_LED      24
#define DMA_BUF_SIZE      (NUM_LEDS * BITS_PER_LED + RESET_CYCLES)

void tower_led(int isRed);
void debug_led(int type);
void color_sensor(int type);

void front_align_fastled_test(int val, int tol);

#endif
