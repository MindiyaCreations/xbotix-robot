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

		//end of the line
		if (junction == 1 && abs(get_error()) < 300) {
			stop_motors();
			turn_left_180(0);
		}

		if (get_front_distance() < 10) {
			arm(0);
			box_lock(1);
			gripper(0);
			arm(10);
			gripper(10);

			//box not loaded
			if (task_1_f_box == 0) {
				arm(11);
				gripper(0);
				arm(0);
				box_lock(0);
				color_box = get_color_box();
				if (color_box == 1) {
					tower_led(1);
					task_1_f_box = 1;
				} else {
					tower_led(3);
					task_1_f_box = 2;
				}
				print_color_data(get_color_sensor_values(0),
						get_color_sensor_values(2));
			} else {

			}

		}

		line_follow_move(sensor_reading, 0);
		task1_oled_state();
	}
}

