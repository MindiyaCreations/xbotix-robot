#include "main.h"
#include "task3.h"
#include "motor.h"
#include "motor_speeds.h"
#include "sensor.h"
#include "fastled.h"
#include "servo.h"
#include <algorithm>
#include "io.h"
#include "oled.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include <cstdio>

using namespace std;

extern int task_3_green_cnt;
extern int task_3_ball_order[5]; // 0 - Green | 1 - Red

#define open_distance 20

static int state = 0;
static int collected = 0;
static int print_state = -1;

static int prev_error = 0;
static float Kp = 0.1;
static float Kd = 0;
static int error = 0;

inline float constrain(float s, float a, float b) {
	return max(min(s, b), a);
}

void task3_get_ball(int debug) {
	// Get to initial position
	box_lock(1);
	arm(0);
	gripper(0);
	while (debug && !get_button(1))
		;

	// Get the arm to the picking position
	arm(30);
	// Get the ball
	gripper(20);

	// Get the arm to the color sensing position
	arm(31);
	box_lock(0);
	while (debug && !get_button(1))
		;

	// Get the ball color
	task_3_ball_order[collected] = get_color_ball();
	if (task_3_ball_order[collected] == 1)
		tower_led(1);
	else
		tower_led(2);
	collected += 1;
	print_color_data(get_color_sensor_values(0), get_color_sensor_values(1));

	while (debug && !get_button(1))
		;
	HAL_Delay(1000);
	print_state = -1;
	tower_led(0);
}

void task3_release_ball(int debug) {
	// Remove the color sensor
	box_lock(1);

	// Get the arm to the initial position
	gripper(0);
	arm(0);
}

void task3_oled_init() {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Task 3");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);
	ssd1306_UpdateScreen();
}

void task3_oled_state() {
	if (state == print_state)
		return;
	print_state = state;
	char msg_buffer[20];
	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20, "%d", state);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);
	ssd1306_UpdateScreen();
}

void change_wall(int isKp, float dir) {
	switch (isKp) {
	case 0:
		Kp += dir;
		break;
	case 1:
		Kd += dir;
		break;
	}
}

float get_Kp_wall() {
	return Kp;
}

float get_Kd_wall() {
	return Kd;
}

int get_error_wall(){
	return error;
}

void wall_follow_move(int left, int right) {
	if (left < open_distance)
		error += left - 7.5;

	if (right < open_distance)
		error -= right - 7.5;

	error = (error * Kp) + ((error - prev_error) * Kd);
	prev_error = error;

	int L = constrain(MOTOR_L_NORMAL + error, MOTOR_L_MIN, MOTOR_L_MAX);
	int R = constrain(MOTOR_R_NORMAL - error, MOTOR_R_MIN, MOTOR_R_MAX);

	run(L, R);
}

void task3() {
	task3_oled_init();
	buzzer(3);
	while (true) {
		int left = get_left_distance();
		int right = get_right_distance();
		int front = get_front_distance();

		if (state == 0 && front < 10) {
			turn_right_90(0);
			state = 1;
			continue;
		}

		if (state == 1) {
			if (right > open_distance) {
				turn_right_90(1);
				state = 2;
				continue;
			} else if (left > open_distance) {
				turn_left_90(1);
				state = 3;
				continue;
			}
		}

		if ((state == 2 || state == 3) && front < 10) {
			stop_motors();
			gripper(0);
			arm(30);
			gripper(20);
			if (collected == 4) {
				arm(32);
			} else {
				arm(31);
				gripper(0);
				arm(0);
			}
			int color_readings = get_color_ball();
			if (color_readings == 1) { //Red
				task_3_ball_order[collected] = 1;
				tower_led(1);
			} else { //Green
				task_3_ball_order[collected] = 0;
				task_3_green_cnt += 1;
				tower_led(0);
			}

			move_backward(200); //Avoid hitting the ball holder when taking a u turn
			turn_left_180(0);
			state += 2;
			continue;
		}

		if ((state == 4 || state == 5)
				&& (right > open_distance && left > open_distance)) {
			if (state == 4) {
				turn_right_90(1);
			} else {
				turn_left_90(1);
			}
			state = 0;
			collected += 1;
			continue;
		}

		if (collected == 5) {
			if (state == 0 && front < 10) {
				turn_right_90(0);
				state = 1;
				continue;
			}
			if (state == 1) {
				int sensor_reading = get_line_sensors();
				int junction = get_junction_type(sensor_reading);
				if (junction != 2)
					break;
			}
		}

		wall_follow_move(left, right);
		task3_oled_state();
	}
	stop_motors();
}

