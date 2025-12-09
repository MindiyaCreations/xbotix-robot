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

static int sensor_reading = 0;
static int junction = 0;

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

	if (collected == 0) {
		// Not grabbing this battery
		// Get the arm to normal position
		arm(0);
	} else {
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

	// Get the battery to the grab position
	arm(42);
	HAL_Delay(500);

	// Get the battery grab position
	battery_holder(11);
	HAL_Delay(500);

	// Get the battery to the lock position
	arm(43);
	HAL_Delay(500);

	// Get the battery grab position
	battery_holder(12);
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
	ssd1306_WriteString(msg_buffer, Font_11x18, White);
	ssd1306_UpdateScreen();
}

void task5_oled_state() {
	static int print_state = -1, print_sub_state = -1;
	if (state == print_state && sub_state == print_sub_state)
		return;
	print_state = state;
	print_sub_state = sub_state;
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Task 5 %d", junction);
	ssd1306_WriteString(msg_buffer, Font_11x18, White);
	ssd1306_UpdateScreen();
	ssd1306_SetCursor(2, 18);
	snprintf(msg_buffer, 20, "%d %d %d", state, sub_state, collected);
	ssd1306_WriteString(msg_buffer, Font_11x18, White);

	ssd1306_SetCursor(2, 36);
	switch (state) {
	case 0:
		snprintf(msg_buffer, 20, "WAIT JUN 1");
		break;
	case 1:
		switch (sub_state) {
		case 0:
			snprintf(msg_buffer, 20, "L JUN 2");
			break;
		case 1:
			snprintf(msg_buffer, 20, "L RIGHT");
			break;
		case 2:
			snprintf(msg_buffer, 20, "L LEFT");
			break;
		case 3:
			snprintf(msg_buffer, 20, "L EXIT");
			break;
		case 4:
			snprintf(msg_buffer, 20, "L EXIT");
			break;
		case 5:
			snprintf(msg_buffer, 20, "L EXITED");
			break;
		case 6:
			snprintf(msg_buffer, 20, "L EXITED");
			break;
		case 7:
			snprintf(msg_buffer, 20, "WAIT JUN 3");
			break;
		}
		break;
	case 2:
		switch (sub_state) {
		case 0:
			snprintf(msg_buffer, 20, "R JUN 2");
			break;
		case 1:
			snprintf(msg_buffer, 20, "R RIGHT");
			break;
		case 2:
			snprintf(msg_buffer, 20, "R LEFT");
			break;
		case 3:
			snprintf(msg_buffer, 20, "R EXIT");
			break;
		case 4:
			snprintf(msg_buffer, 20, "R EXIT");
			break;
		case 5:
			snprintf(msg_buffer, 20, "R EXITED");
			break;
		case 6:
			snprintf(msg_buffer, 20, "R EXITED");
			break;
		case 7:
			snprintf(msg_buffer, 20, "WAIT JUN 3");
			break;
		}
		break;
		case 3:
			snprintf(msg_buffer, 20, "BAT PLACE");
			break;
		case 4:
			snprintf(msg_buffer, 20, "RET TO T");
			break;
		case 5:
			snprintf(msg_buffer, 20, "GO JUN 1");
			break;
		case 6:
			snprintf(msg_buffer, 20, "GO JUN 0");
			break;
		case 7:
			snprintf(msg_buffer, 20, "GO END SQ");
			break;
	}
	ssd1306_WriteString(msg_buffer, Font_11x18, White);
	ssd1306_UpdateScreen();
}

void task5_grab_battery(int isModeLeft) {
	sub_state = 0;
	while (true) {
		sensor_reading = get_line_sensors();
		junction = get_junction_type(sensor_reading);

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
				task5_oled_state();
				turn_right_90(1);
			} else {
				sub_state = 2;
				task5_oled_state();
				turn_left_90(1);
			}
			continue;
		}

		if ((sub_state == 1 || sub_state == 2)
				&& (get_front_distance() <= 90)) {
			front_align_object(90, 5, 1);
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
			task5_oled_state();
			continue;
		}

		if ((sub_state == 3 || sub_state == 4) && junction == 2) {
			if (isModeLeft) {
				turn_right_90(1);
			} else {
				turn_left_90(1);
			}
			sub_state += 2;
			task5_oled_state();
			continue;
		}

		if ((sub_state == 5 || sub_state == 6) && junction == 2)
			break;

		line_follow_move(sensor_reading, 0);
	}
	stop_motors();
	sub_state = 7;
}

void task5() {
	task5_oled_init();
	buzzer(5);
	while (true) {
		sensor_reading = get_line_sensors();
		junction = get_junction_type(sensor_reading);

		if (junction == 3) {
			turn_left_90(1);
			continue;
		} else if (junction == 4) {
			turn_right_90(1);
			continue;
		}

		if (state == 0 && junction == 2) {
			if (get_button(4)) {
				state = 1;
				task5_oled_state();
				turn_left_90(1);
				task5_grab_battery(1);
			} else {
				state = 2;
				task5_oled_state();
				turn_right_90(1);
				task5_grab_battery(0);
			}

			if (collected == 0) {
				move_forward(100);
				if (get_button(4)) {
					task5_grab_battery(0);
					state = 2;
					task5_oled_state();
				} else {
					task5_grab_battery(1);
					state = 1;
					task5_oled_state();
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
			task5_oled_state();
			continue;
		}

		if ((state == 3) && (get_front_distance() <= 20)) {
			front_align_object(20, 5, 1);
			stop_motors();
			task5_release_battery(0);
			move_backward(200);
			turn_left_180(0);
			state = 4;
			task5_oled_state();
			continue;
		}

		if (state == 4 && junction == 2) {
			if (collected == 1) {
				turn_left_90(1);
			} else {
				turn_right_90(1);
			}
			state = 5;
			task5_oled_state();
			continue;
		}

		if (state == 5 && junction == 2) {
			move_forward(100);
			state = 6;
			task5_oled_state();
			continue;
		}

		if (state == 6 && junction == 2) {
			turn_right_90(1);
			state = 7;
			task5_oled_state();
			continue;
		}

		if (state == 7 && junction == 2) {
			move_forward(600);
			break;
		}

		line_follow_move(sensor_reading, 1);
		task5_oled_state();
	}
	stop_motors();
}

