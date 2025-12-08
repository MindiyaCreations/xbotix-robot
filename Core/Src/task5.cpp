#include "main.h"
#include "task5.h"
#include "motor.h"
#include "sensor.h"
#include "fastled.h"
#include "servo.h"
#include "task_helper.h"
#include "io.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include <cstdio>

static int state = 0;
static int sub_state = 0;
static int collected = 0;

void task5_check_battery(int debug) {
	// Get the arm to normal position
	arm(0);
	gripper(0);

	//Check the battery polarity
	gripper(40);
	arm(40);
	collected = get_opto_isolator();
	tower_led(collected);

	while (debug && !get_button(1))
		;

	if(collected == 0){
		// Not grabbing this battery
		// Get the arm to normal position
		arm(0);
	}else{
		// Grabbing this battery
		arm(41);
	}
	gripper(0);
	battery_holder(0);
	tower_led(0);
}

void task5_get_battery(int debug) {
	//move forward to align the battery
	move_forward(800);

	// Get the arm to the battery lock open position
	arm(41);
	battery_holder(10);


	// Get the battery to the locked position
	arm(42);

	// Get the battery lock position
	battery_holder(11);
}

void task5_release_battery(int debug) {
	// Release battery
	battery_holder(10);

	// Get the arm to the reset position
	arm(0);
	battery_holder(0);
}

void task5_oled_init() {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Task 5");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);
	ssd1306_UpdateScreen();
}

void task5_oled_state() {
	static int print_state = -1;
	if (state == print_state)
		return;
	print_state = state;
	char msg_buffer[20];
	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20, "%d", state);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);
	ssd1306_UpdateScreen();
}

void task5_grab_battery(int isModeLeft) {
	sub_state = 0;
	while (true) {
		int sensor_reading = get_line_sensors();
		int junction = get_junction_type(sensor_reading);

		if (junction == 3) {
			turn_left_90(1);
			continue;
		} else if (junction == 4) {
			turn_right_90(1);
			continue;
		}

		if (sub_state == 0 && junction == 2) {
			if (isModeLeft) {
				sub_state = 1;
				turn_right_90(1);
			} else {
				sub_state = 2;
				turn_left_90(1);
			}
			continue;
		}

		if ((sub_state == 1 || sub_state == 2) && (get_front_distance() < 10)) {
			stop_motors();
			task5_check_battery(0);
			if (collected == 0 && state == 0) {
				// Get the arm to the reset position
				gripper(0);
				arm(0);
			} else {
				if (collected == 0) {
					collected = 1;
					buzzer(3);
				}
				task5_get_battery(0);
			}
			move_backward(200);
			turn_left_180(0);
			sub_state += 2;
			continue;
		}

		if ((sub_state == 3 || sub_state == 4) && junction == 2) {
			if (isModeLeft) {
				turn_right_90(1);
			} else {
				turn_left_90(1);
			}
			sub_state += 2;
			continue;
		}

		if ((sub_state == 5 || sub_state == 6) && junction == 2)
			break;

		line_follow_move(sensor_reading, 0);
	}
	stop_motors();
}

void task5() {
	task5_oled_init();
	buzzer(5);
	while (true) {
		int sensor_reading = get_line_sensors();
		int junction = get_junction_type(sensor_reading);

		if (junction == 3) {
			turn_left_90(1);
			continue;
		} else if (junction == 4) {
			turn_right_90(1);
			continue;
		}

		if (state == 0 && junction == 2) {
			if (get_button(4)) {
				turn_left_90(1);
				task5_grab_battery(1);
				state = 1;
			} else {
				turn_right_90(1);
				task5_grab_battery(0);
				state = 2;
			}

			if (collected == 0) {
				move_forward(100);
				if (get_button(4)) {
					task5_grab_battery(0);
					state = 2;
				} else {
					task5_grab_battery(1);
					state = 1;
				}
			}

			if (state == 1) {
				turn_left_90(1);
			} else {
				turn_right_90(1);
			}
			continue;
		}

		if ((state == 1 || state == 2) && junction == 2) {
			if (collected == 1) {
				turn_left_90(1);
			} else {
				turn_right_90(1);
			}
			state = 3;
			continue;
		}

		if ((state == 3) && (get_front_distance() < 10)) {
			stop_motors();
			task5_release_battery(0);
			move_backward(200);
			turn_left_180(0);
			state = 4;
			continue;
		}

		if (state == 4 && junction == 2) {
			if (collected == 1) {
				turn_left_90(1);
			} else {
				turn_right_90(1);
			}
			state = 5;
			continue;
		}

		if (state == 5 && junction == 2) {
			move_forward(100);
			state = 6;
			continue;
		}

		if (state == 6 && junction == 2) {
			turn_right_90(1);
			state = 7;
			continue;
		}

		if (state == 7 && junction == 2) {
			move_forward(600);
			break;
		}

		line_follow_move(sensor_reading, 0);
		task5_oled_state();
	}
	stop_motors();
}

