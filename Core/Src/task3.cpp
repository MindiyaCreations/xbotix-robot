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
#include "gyro.h"
#include "task_helper.h"
#include <cstdio>
#include <math.h>

using namespace std;

extern int task_3_green_cnt;
extern int task_3_ball_order[5]; // 0 - Green | 1 - Red

#define open_distance 130
#define open_lane 180

static int state = 0;
static int collected = 0;
static int print_state = -1;

#define LEFT_SENSOR_OFFSET  0
#define RIGHT_SENSOR_OFFSET 0

#define MAX_ANGLE_CORRECTION 30.0f

extern float Gz;
static float Kp = 11;
static float Kp_angle = 0;
static float Kd = 0;
static int error = 0;
static int motor_l = 0, motor_r = 0;

inline float constrain(float s, float a, float b) {
	return max(min(s, b), a);
}

void task3_get_ball(int debug) {
	// Get to initial position
	box_lock(0);
	arm(0);
	gripper(0);
	while (debug && !get_button(1))
		;

	// Get the arm to the picking position
	arm(30);
	gripper(30);

	// Move forward
	move_forward_slow(200);

	// Get the ball
	gripper(31);

	// Get the arm to the color sensing position
	arm(31);
	HAL_Delay(500);
	box_lock(20);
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
	box_lock(0);

	// Open the gripper
	gripper(32);
	HAL_Delay(500);

	// Get the arm to the initial position
	gripper(0);
	arm(0);
}

void task3_oled_init() {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Task 3");
	ssd1306_WriteString(msg_buffer, Font_11x18, White);
	ssd1306_UpdateScreen();
}

void task3_oled_state() {
//	static int print_state = -1;
//	if (state == print_state)
//		return;
//	print_state = state;
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Task 3 %d");
	ssd1306_WriteString(msg_buffer, Font_11x18, White);
	ssd1306_UpdateScreen();
	ssd1306_SetCursor(2, 18);
	snprintf(msg_buffer, 20, "%d %d", state, collected);
	ssd1306_WriteString(msg_buffer, Font_11x18, White);

	ssd1306_SetCursor(2, 36);
	switch (state) {
	case 0:
		snprintf(msg_buffer, 20, "GO LANE");
		break;
	case 1:
		snprintf(msg_buffer, 20, "IN LANE");
		break;
	case 2:
		snprintf(msg_buffer, 20, "R FIND");
		break;
	case 3:
		snprintf(msg_buffer, 20, "L FIND");
		break;
	case 4:
		snprintf(msg_buffer, 20, "R END");
		break;
	case 5:
		snprintf(msg_buffer, 20, "L END");
		break;
	case 6:
		snprintf(msg_buffer, 20, "FIND END");
		break;
	case 7:
		snprintf(msg_buffer, 20, "END LANE");
		break;
	}
	ssd1306_WriteString(msg_buffer, Font_11x18, White);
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
	case 2:
		Kp_angle += dir;
		break;
	}
}

float get_Kp_wall() {
	return Kp;
}

float get_Kp_angle_wall() {
	return Kp_angle;
}

float get_Kd_wall() {
	return Kd;
}

int get_error_wall() {
	return error;
}

int get_l_wall_following() {
	return motor_l;
}

int get_r_wall_following() {
	return motor_r;
}

void wall_follow_move(int left, int right) {
//	gyro_read();
//	float current_angle = get_rotation(0);

	float current_angle = 0;
	float distance_error = 0;
	float angle_correction = 0;

	float angle_rad = current_angle * (3.14159f / 180.0f);

	float left_perp = (left + LEFT_SENSOR_OFFSET) * cosf(angle_rad);
	float right_perp = (right + RIGHT_SENSOR_OFFSET) * cosf(angle_rad);

	if (left_perp < open_distance && right_perp >= open_distance
			&& (state != 2 && state != 3)) {
		distance_error = (left_perp - 65);
		tower_led(1);
	} else if (right_perp < open_distance && left_perp >= open_distance
			&& (state != 2 && state != 3)) {
		distance_error = -(right_perp - 65);
		tower_led(3);
	} else if (left_perp < open_distance && right_perp < open_distance) {
		distance_error = (left_perp - right_perp);
		tower_led(2);
	} else {
		distance_error = 0;
		tower_led(0);
	}

//    if (fabsf(current_angle) > MAX_ANGLE_CORRECTION) {
//        distance_error = 0;
//        angle_correction = current_angle * Kp_angle;
//    }

	float rotation_dampener = Gz * Kd;

	error = (distance_error * Kp) - rotation_dampener - angle_correction;

	motor_l = constrain(MOTOR_L_NORMAL - error, MOTOR_L_MIN, MOTOR_L_MAX);
	motor_r = constrain(MOTOR_R_NORMAL + error, MOTOR_R_MIN, MOTOR_R_MAX);

	run(motor_l, motor_r);
}

void task3() {
	task3_oled_init();
	buzzer(3);
	int left = get_left_distance(), right = get_right_distance();
	float alpha = 0.7;
	while (true) {
		left = (alpha * get_left_distance()) + ((1 - alpha) * left);
		right = (alpha * get_right_distance()) + ((1 - alpha) * right);
		int front = get_front_distance();
		task3_oled_state();

		if (state == 0 && (right > open_lane || left > open_lane)) {
			if (right > open_lane) {
				turn_right_90_wall(1);
			}
			if (left > open_lane) {
				turn_left_90_wall(1);
			}
			state = 1;
			task3_oled_state();
			continue;
		}

		if (state == 1) {
			if (right > open_lane) {
				turn_right_90_wall(1);
				state = 2;
				task3_oled_state();
				continue;
			}
			if (left > open_lane) {
				turn_left_90_wall(1);
				state = 3;
				task3_oled_state();
				continue;
			}
		}

		if ((state == 2 || state == 3) && front < 80) {
			front_align_object(80, 5, 1);
			stop_motors();
			task3_get_ball(0);
			if (collected < 5) {
				task3_release_ball(0);
			}

			move_backward(200); //Avoid hitting the ball holder when taking a u turn
			turn_left_180(0);
			state += 2;
			task3_oled_state();
			continue;
		}

		if ((state == 4 || state == 5)
				&& (right > open_lane && left > open_lane)) {
			if (state == 4) {
				turn_right_90_wall(1);
			} else {
				turn_left_90_wall(1);
			}
			state = 1;
			collected += 1;
			if(collected == 5){
				state = 6;
			}
			task3_oled_state();
			continue;
		}

		if (state == 6 && (right > open_lane || left > open_lane)) {
			if (right > open_lane) {
				turn_right_90_wall(1);
			}
			if (left > open_lane) {
				turn_left_90_wall(1);
			}
			state = 7;
			task3_oled_state();
			continue;
		}
		if (state == 7) {
			int sensor_reading = get_line_sensors();
			int junction = get_junction_type(sensor_reading);
			if (junction != 2)
				break;
		}

		wall_follow_move(left, right);
	}
	stop_motors();
}

