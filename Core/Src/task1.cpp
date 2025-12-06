#include "main.h"
#include "task1.h"
#include "motor.h"
#include "sensor.h"
#include "fastled.h"
#include "servo.h"
#include "task_helper.h"
#include "io.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include "oled.h"
#include <cstdio>

static int task_1_f_box = 0;
static int state = 0;
static int color_box = 0;
static int print_state = -1;

void task1_oled_init() {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Task 1");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);
	ssd1306_UpdateScreen();
}

void task1_oled_state() {
	if (state == print_state)
		return;
	print_state = state;
	char msg_buffer[20];
	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20, "%d %d", state, task_1_f_box);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);
	ssd1306_UpdateScreen();
}

void task1_get_box(int debug) {
	// Get to initial position
	arm(0);
	box_lock(1);
	gripper(0);
	battery_holder(3);
	while (debug && !get_button(1))
		;

	//Get the arm to the position to adjust the battery lock
	arm(13);
	battery_holder(2);
	while (debug && !get_button(1))
		;

	//Get to the box gripping point and grip the box
	arm(10);
	move_forward(200);
	gripper(10);

	//Get the arm to the position to adjust the battery lock
	arm(13);
	battery_holder(3);
	while (debug && !get_button(1))
		;

	//Get arm to the resting position
	arm(0);
}

void task1_get_box_color(int debug) {
	//Set the box to the color sensor
	arm(11);

	//Set arm to the resting position and lock the box
	gripper(0);
	arm(0);
	box_lock(0);

	while (debug && !get_button(1))
		;

	//Get box color
	color_box = get_color_box();
	if (color_box == 1)
		tower_led(1);
	else
		tower_led(3);
	print_color_data(get_color_sensor_values(0), get_color_sensor_values(2));
	while (debug && !get_button(1))
		;
	HAL_Delay(1000);
	print_state = -1;
	tower_led(0);
}

void task1_unload_box_lock(int debug) {
	//Unlock box and get the box
	box_lock(1);
	arm(11);
	gripper(10);
	arm(0);
}

void task1_unload_box(int debug) {
	//Get the arm to the position to adjust the battery lock
	battery_holder(3);
	arm(13);
	battery_holder(2);
	arm(12);

	//Unload the box
	gripper(0);

	//Get the arm to the resting position
	arm(13);
	battery_holder(3);
	arm(0);
}

void task1() {
	task1_oled_init();
	buzzer(1);
	task_1_f_box = 0;
	state = 0;
	while (true) {
		int sensor_reading = get_line_sensors();
		int junction = get_junction_type(sensor_reading);

		if (state <= 2) {
			// Implement left rule and right rule
			if (junction == 3) {
				turn_left_90(1);
				continue;
			} else if (junction == 4) {
				turn_right_90(1);
				continue;
			}
		}

		//end of the line
		if (junction == 1 && abs(get_error()) < 300) {
			stop_motors();
			turn_left_180(0);
			continue;
		}

		if (get_front_distance() < 10) {
			task1_get_box(0);
			//box not loaded
			if (task_1_f_box == 0) {
				task1_get_box_color(0);
			}
			task_1_f_box = 1;
			state += 1;
			continue;
		}

		if (state == 2 && junction == 2 && get_ir_left() && get_ir_right()) {
			move_forward(100);
			sensor_reading = get_line_sensors();
			junction = get_junction_type(sensor_reading);
			if (junction != 1) {
				state = 3;
				continue;
			}
		}

		if (state == 3 && junction == 2) {
			if (color_box == 1) { // BLUE - Hand | RED - Stored
				turn_right_90(1);
			} else { //RED - Hand | BLUE - Stored
				turn_left_90(1);
			}
			state = 4;
		}

		if (state == 4 && junction != 0) {
			if (junction == 7) {
				task1_unload_box(0);
				move_backward(400);
				turn_left_180(0);
				state = 5;
			} else {
				state = 2;
			}
			continue;
		}

		if (state == 5 && (junction == 3 || junction == 4)) {
			move_forward(300);
			state = 6;
			continue;
		}

		if (state == 6 && junction == 7) {
			task1_unload_box_lock(0);
			task1_unload_box(0);
			move_backward(400);
			turn_left_180(0);
			state = 7;
			continue;
		}

		if (state == 7 && (junction == 3 || junction == 4)) {
			if (junction == 3) {
				turn_left_90(1);
			} else {
				turn_right_90(1);
			}
			state = 8;
			continue;
		}

		if (state == 8 && junction == 2) {
			turn_right_90(1);
			state = 9;
			continue;
		}

		if (state == 9 && junction == 3) {
			turn_left_90(1);
			break;
		}

		line_follow_move(sensor_reading, 1);
		task1_oled_state();
	}
}

