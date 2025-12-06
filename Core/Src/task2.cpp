#include "main.h"
#include "task2.h"
#include "motor.h"
#include "sensor.h"
#include "fastled.h"
#include "servo.h"
#include "task_helper.h"
#include "io.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include <cstdio>

extern int task_2_arr[3];

static int state = 0;
static int collected = 0;
static int ambient_red = 0;
static int ambient_green = 0;
static int red_reading = 0;
static int green_reading = 0;

static float red_confidence = 0;
static float green_confidence = 0;

#define RED_TRESH 0.75
#define GREEN_TRESH 0.75

void task2_oled_init() {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Task 2");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);
	ssd1306_UpdateScreen();
}

void task2_oled_state() {
	static int print_state = -1;
	if (state == print_state)
		return;
	print_state = state;
	char msg_buffer[20];
	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20, "%d %d", state, collected);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);
	ssd1306_UpdateScreen();
}

void task2_get_ambient_color() {
	ambient_red = tower_color(1);
	ambient_green = tower_color(0);
}

void task2_calc_color_confidence() {
	red_reading = tower_color(1);
	green_reading = tower_color(0);
	red_confidence = (red_reading - ambient_red) / ambient_red;
	green_confidence = (green_reading - ambient_green) / ambient_green;
}

float get_tower_values(int type) {
	switch (type) {
	case 0:
		return red_confidence;
		break;
	case 1:
		return green_confidence;
		break;
	case 2:
		return ambient_red;
		break;
	case 3:
		return ambient_green;
		break;
	case 4:
		return red_reading;
		break;
	case 5:
		return green_reading;
		break;
	}
	return -1;
}

int get_color_confidence() {
	if (red_confidence >= RED_TRESH || green_confidence >= GREEN_TRESH) {
		if (red_confidence < green_confidence) {
			return 2;
		}
		return 1;
	}
	return 0;
}

void task2() {
	task2_oled_init();
	buzzer(2);
	collected = 0;
	state = 0;
	while (true) {
		int sensor_reading = get_line_sensors();
		int junction = get_junction_type(sensor_reading);

		if (junction == 2 && collected == 3) {
			stop_motors();
			buzzer(5);
			return;
		}

		if (state == 0 && (junction == 3 || junction == 5)) { // Left
			turn_left_90(1);
			if (collected == 3)
				continue;
			state = 1;
			task2_get_ambient_color();
			continue;
		} else if (state == 0 && (junction == 4 || junction == 6)) { // Right
			turn_right_90(1);
			if (collected == 3)
				continue;
			state = 2;
			task2_get_ambient_color();
			continue;
		}

		if ((state == 1 || state == 2) && (get_front_distance() < 10)) {
//			if ((state == 1 || state == 2) && (junction == 2)) {
			stop_motors();
			task2_calc_color_confidence();
			if (red_confidence < RED_TRESH) {
				task_2_arr[collected] = 0;
				tower_led(1);
				buzzer(1);
			} else if (green_confidence < GREEN_TRESH) {
				task_2_arr[collected] = 1;
				tower_led(0);
				buzzer(2);
			} else {
				buzzer(3);
				move_backward(500); //Avoid the arm hitting the tower
				arm(20);
				move_forward(500); //Press the tower
				HAL_Delay(1000);
				task2_calc_color_confidence();
				if (red_confidence < RED_TRESH) {
					task_2_arr[collected] = 0;
					tower_led(1);
				} else {
					task_2_arr[collected] = 1;
					tower_led(0);
				}
				move_backward(500);
				arm(0);
			}

			turn_left_180(0);

			state += 2;
			continue;
		}

		if ((state == 3 || state == 4)
				&& (__builtin_popcount(sensor_reading) < 4)) {
			if (state == 3) {
				turn_left_90(1);
			} else {
				turn_right_90(1);
			}
			state = 0;
			collected += 1;
			buzzer(4);
			continue;
		}

		line_follow_move(sensor_reading, 0);
		task2_oled_state();
	}
}

