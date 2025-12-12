#include "main.h"
#include "fastled.h"
#include "io.h"
#include "motor.h"
#include <algorithm>

uint16_t pwm_data_buffer[DMA_BUF_SIZE];
uint8_t led_color_data[NUM_LEDS][3]; // Holds G, R, B values for each LED

int okay_to_update = 1;

extern TIM_HandleTypeDef htim15;

void led_update(void) {
	while (!okay_to_update) {
	}
	uint32_t current_bit = RESET_CYCLES / 2;

	for (int i = 0; i < DMA_BUF_SIZE; i++)
		pwm_data_buffer[i] = 0;

	for (int i = 0; i < NUM_LEDS; i++) {
		// WS2812 expects G, then R, then B (24 bits)
		int r = led_color_data[i][1] & 0xFF;
		int g = led_color_data[i][0] & 0xFF;
		int b = led_color_data[i][2] & 0xFF;
		uint32_t color = (g << 16) | // Green
				(r << 8) | // Red
				(b);        // Blue

		for (int j = 23; j >= 0; j--) {
			// Check if the current color bit is 1 or 0
			if ((color >> j) & 0x01) {
				pwm_data_buffer[current_bit++] = WS2812_BIT_1;
			} else {
				pwm_data_buffer[current_bit++] = WS2812_BIT_0;
			}
		}
	}

	HAL_TIM_PWM_Start_DMA(&htim15,
	TIM_CHANNEL_1, (uint32_t*) pwm_data_buffer,
	DMA_BUF_SIZE);
	okay_to_update = 0;
}

void HAL_TIM_PWM_PulseFinishedCallback(TIM_HandleTypeDef *htim) {
	HAL_TIM_PWM_Stop_DMA(&htim15, TIM_CHANNEL_1);
	okay_to_update = 1;
}

void tower_led(int type) {
	led_color_data[1][0] = 0; //G
	led_color_data[1][1] = 0; //R
	led_color_data[1][2] = 0; //B
	switch (type) {
	case 1: //RED
		led_color_data[1][0] = 0; //G
		led_color_data[1][1] = 255; //R
		led_color_data[1][2] = 0; //B
		break;
	case 2: //GREEN
		led_color_data[1][0] = 255; //G
		led_color_data[1][1] = 0; //R
		led_color_data[1][2] = 0; //B
		break;
	case 3: //BLUE
		led_color_data[1][0] = 0; //G
		led_color_data[1][1] = 0; //R
		led_color_data[1][2] = 255; //B
		break;
	case 4: //DEBUG :
		led_color_data[1][0] = 0; //G
		led_color_data[1][1] = 255; //R
		led_color_data[1][2] = 255; //B
		break;
	case 5: //DEBUG
		led_color_data[1][0] = 255; //G
		led_color_data[1][1] = 255; //R
		led_color_data[1][2] = 0; //B
		break;

	}

	led_update();
}

void debug_led(int type) {
	switch (type) {
	// JUNCTION INDICATORS
	/*
	 0 - No junction
	 1 - End of the line
	 2 - Cross junction
	 3 - Left turn (90 degrees)
	 4 - Right turn (90 degrees)
	 5 - T junction Left (90 degrees)
	 6 - T junction Right (90 degrees)
	 7 - T junction Straight
	 8 - Y junction
	 9 - Box placement junction
	 */
	case 16: //DEBUG: NO JUNCTION : Color - BLACK | Tower - BLACK
		led_color_data[0][0] = 0; //G
		led_color_data[0][1] = 0; //R
		led_color_data[0][2] = 0; //B

		led_color_data[1][0] = 0; //G
		led_color_data[1][1] = 0; //R
		led_color_data[1][2] = 0; //B
		break;
	case 17: //DEBUG: END OF LINE : Color - BLACK | Tower - RED
		led_color_data[0][0] = 0; //G
		led_color_data[0][1] = 0; //R
		led_color_data[0][2] = 0; //B

		led_color_data[1][0] = 0; //G
		led_color_data[1][1] = 255; //R
		led_color_data[1][2] = 0; //B
		break;
	case 18: //DEBUG: CROSS JUNCTION : Color - BLACK | Tower - GREEN
		led_color_data[0][0] = 0; //G
		led_color_data[0][1] = 0; //R
		led_color_data[0][2] = 0; //B

		led_color_data[1][0] = 255; //G
		led_color_data[1][1] = 0; //R
		led_color_data[1][2] = 0; //B
		break;
	case 19: //DEBUG: LEFT TURN : Color - BLACK | Tower - BLUE
		led_color_data[0][0] = 0; //G
		led_color_data[0][1] = 0; //R
		led_color_data[0][2] = 0; //B

		led_color_data[1][0] = 0; //G
		led_color_data[1][1] = 0; //R
		led_color_data[1][2] = 255; //B
		break;
	case 20: //DEBUG: RIGHT TURN : Color - RED | Tower - BLACK
		led_color_data[0][0] = 0; //G
		led_color_data[0][1] = 255; //R
		led_color_data[0][2] = 0; //B

		led_color_data[1][0] = 0; //G
		led_color_data[1][1] = 0; //R
		led_color_data[1][2] = 0; //B
		break;
	case 21: //DEBUG: T JUNCTION LEFT : Color - RED | Tower - RED
		led_color_data[0][0] = 0; //G
		led_color_data[0][1] = 255; //R
		led_color_data[0][2] = 0; //B

		led_color_data[1][0] = 0; //G
		led_color_data[1][1] = 255; //R
		led_color_data[1][2] = 0; //B
		break;
	case 22: //DEBUG: T JUNCTION RIGHT : Color - RED | Tower - GREEN
		led_color_data[0][0] = 0; //G
		led_color_data[0][1] = 255; //R
		led_color_data[0][2] = 0; //B

		led_color_data[1][0] = 255; //G
		led_color_data[1][1] = 0; //R
		led_color_data[1][2] = 0; //B
		break;
	case 23: //DEBUG: T JUNCTION STRAIGHT : Color - RED | Tower - BLUE
		led_color_data[0][0] = 0; //G
		led_color_data[0][1] = 255; //R
		led_color_data[0][2] = 0; //B

		led_color_data[1][0] = 0; //G
		led_color_data[1][1] = 0; //R
		led_color_data[1][2] = 255; //B
		break;
	case 24: //DEBUG: Y JUNCTION : Color - GREEN | Tower - BLACK
		led_color_data[0][0] = 255; //G
		led_color_data[0][1] = 0; //R
		led_color_data[0][2] = 0; //B

		led_color_data[1][0] = 0; //G
		led_color_data[1][1] = 0; //R
		led_color_data[1][2] = 0; //B
		break;
	case 25: //DEBUG:BOX PLACEMENT AREA : Color - GREEN | Tower - RED
		led_color_data[0][0] = 255; //G
		led_color_data[0][1] = 0; //R
		led_color_data[0][2] = 0; //B

		led_color_data[1][0] = 0; //G
		led_color_data[1][1] = 255; //R
		led_color_data[1][2] = 0; //B
		break;
	}
	led_update();
//	if(type != 16){
//		stop_motors();
//		HAL_Delay(100);
//	}
}

void color_sensor(int type) {
	led_color_data[0][0] = 0; //G
	led_color_data[0][1] = 0; //R
	led_color_data[0][2] = 0; //B
	switch (type) {
	case 1: //BOX RED
		led_color_data[0][0] = 0; //G
		led_color_data[0][1] = 128; //R
		led_color_data[0][2] = 0; //B
		break;
	case 2: //BOX BLUE
		led_color_data[0][0] = 0; //G
		led_color_data[0][1] = 0; //R
		led_color_data[0][2] = 255; //B
		break;
	case 3: //BALL RED
		led_color_data[0][0] = 0; //G
		led_color_data[0][1] = 128; //R
		led_color_data[0][2] = 0; //B
		break;
	case 4: //BALL GREEN
		led_color_data[0][0] = 255; //G
		led_color_data[0][1] = 0; //R
		led_color_data[0][2] = 0; //B
		break;
	}
	led_update();
}

void front_align_fastled_test(int val, int tol) {
	led_color_data[1][0] = 0; //G
	led_color_data[1][1] = 0; //R
	led_color_data[1][2] = 0; //B
	if (val < -tol) {
		led_color_data[1][1] = std::min(-val * 20, 255);
	} else if (val > tol) {
		led_color_data[1][2] = std::min(val * 20, 255);
	} else {
		led_color_data[1][0] = 255;
	}
	led_update();
}
