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
extern int task_2_color_lit_tresh;

static int state = 0;
static int collected = 0;
static int red_reading = 0;
static int green_reading = 0;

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

int task2_get_tower_values(int type) {
	switch (type) {
	case 0:
		return red_reading;
		break;
	case 1:
		return green_reading;
		break;
	}
	return -1;
}

int task2_calc_color() {
	red_reading = tower_color(1);
	green_reading = tower_color(0);
	if (abs(red_reading - green_reading) > task_2_color_lit_tresh) {
		if (red_reading > green_reading)
			return 1;
		return 2;
	}
	return 0;
}

void task2_get_color() {
	stop_motors();
	int color = task2_calc_color();
	if (color == 1) {
		task_2_arr[collected] = 0;
		tower_led(1);
		buzzer(1);
	} else if (color == 2) {
		task_2_arr[collected] = 1;
		tower_led(2);
		buzzer(2);
	} else {
		tower_led(3);
		buzzer(3);
		move_backward_slow(600); //Avoid the arm hitting the tower
		arm(10);
		move_forward_slow(600); //Press the tower
		HAL_Delay(1000);
		color = task2_calc_color();
		if (color == 1) {
			task_2_arr[collected] = 0;
			tower_led(1);
		} else {
			task_2_arr[collected] = 1;
			tower_led(2);
		}
		move_backward_slow(600);
		arm(0);
	}
	tower_led(0);
}

void task2() {
	collected = 0;
	state = 0;
	task2_oled_init();
	while (true) {
		int sensor_reading = get_line_sensors();
		int junction = get_junction_type(sensor_reading,1);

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
			continue;
		} else if (state == 0 && (junction == 4 || junction == 6)) { // Right
			turn_right_90(1);
			if (collected == 3)
				continue;
			state = 2;
			continue;
		}

		if ((state == 1 || state == 2) && (get_front_distance() < 50)) {
//			if ((state == 1 || state == 2) && (junction == 2)) {
			front_align_object_line_follow(40, 5, 0);
			task2_get_color();
			turn_left_180(0);
			HAL_Delay(500);
			move_backward(800);
			HAL_Delay(500);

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

