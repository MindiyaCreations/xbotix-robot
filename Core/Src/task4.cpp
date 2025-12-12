#include "main.h"
#include "task4.h"
#include "motor.h"
#include "motor_speeds.h"
#include "sensor.h"
#include "fastled.h"
#include "servo.h"
#include "task_helper.h"
#include <algorithm>
#include "io.h"
#include "ssd1306.h"
#include "task3.h"
#include "ssd1306_fonts.h"
#include <cstdio>

using namespace std;

extern int task_2_arr[3];
extern int task_3_green_cnt;
extern int task_3_ball_order[5];

static int state = 0;
static int collected = 0;
static int X = 0;
static int Y = 0;
static int task_2_reg = 0;
static int basket = 0;
const int sweep_range = 100;
static int sweep_pos = 0;

void task4_oled_init() {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Task 4");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);
	ssd1306_UpdateScreen();
}

void task4_oled_state(int id) {
	static int print_id = -1;
	if (print_id == id)
		return;
	print_id = id;
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Task 4 %d", state);
	ssd1306_WriteString(msg_buffer, Font_11x18, White);
	ssd1306_SetCursor(2, 18);
	snprintf(msg_buffer, 20, "%d %d %d %d", task_2_reg, task_3_green_cnt, X, Y);
	ssd1306_WriteString(msg_buffer, Font_11x18, White);

	ssd1306_SetCursor(2, 36);
	switch (id) {
	case 0:
		snprintf(msg_buffer, 20, "START");
		break;
	case 1:
		snprintf(msg_buffer, 20, "ENTERING");
		break;
	case 2:
		snprintf(msg_buffer, 20, "FRONT ALIGN");
		break;
	case 3:
		snprintf(msg_buffer, 20, "SIDE ALIGN");
		break;
	case 4:
		snprintf(msg_buffer, 20, "BALL SHOOT");
		break;
	case 5:
		snprintf(msg_buffer, 20, "EXITING");
		break;
	case 6:
		snprintf(msg_buffer, 20, "FINISHING");
		break;
	case 7:
		snprintf(msg_buffer, 20, "GO TO CENTER");
		break;
	case 8:
		snprintf(msg_buffer, 20, "GO TO Task 5");
		break;
	}
	ssd1306_WriteString(msg_buffer, Font_11x18, White);
	ssd1306_UpdateScreen();
}

void task4_math() {
	task_2_reg = (task_2_arr[0] << 2) + (task_2_arr[1] << 1) + (task_2_arr[2]);
	int cnt = (((task_3_green_cnt >> 2) & 1) * task_2_arr[0])
			+ (((task_3_green_cnt >> 1) & 1) * task_2_arr[1])
			+ ((task_3_green_cnt & 1) * task_2_arr[2]);
	cnt = __builtin_popcount(task_2_reg) + __builtin_popcount(task_3_green_cnt)
			+ (cnt * 2);
	X = cnt / 4;
	Y = cnt % 4;
}

void task4_align_robot_front() {
	stop_motors();
	int L = get_ir_left();
	int R = get_ir_right();
	while (L == 1 || R == 1) {
		L = get_ir_left();
		R = get_ir_right();
		if (L == 1)
			runL(MOTOR_L_NORMAL);
		else
			runL(0);
		if (R == 1)
			runR(MOTOR_R_NORMAL);
		else
			runR(0);
	}
	stop_motors();
	buzzer(2);
}

void task4_align_robot() {
	task4_oled_state(2);
	task4_align_robot_front();
	stop_motors();
	HAL_Delay(500);
	move_backward(800); // Get to the center
	stop_motors();
	HAL_Delay(500);
	if (task_3_ball_order[collected] == 0) //Green
		basket = X;
	else
		//Red
		basket = Y;

	switch (basket) {
	case 0: //A
		turn_right_90(0);
		break;
	case 1: //B
		turn_left_90(0);
		break;
	case 2: //C
		turn_right_90(0);
		break;
	case 3: //D
		turn_left_90(0);
		break;
	}
	stop_motors();
	HAL_Delay(500);
	task4_oled_state(3);
	task4_align_robot_front();
	stop_motors();
	HAL_Delay(500);
	move_backward(800); // Get to the center
	stop_motors();
	HAL_Delay(500);

	switch (basket) {
	case 0: //A
		turn_right_45(0);
		break;
	case 1: //B
		turn_left_45(0);
		break;
	case 2: //C
		turn_left_45(0);
		break;
	case 3: //D
		turn_right_45(0);
		break;
	}
	stop_motors();
	HAL_Delay(500);
}

void task4_turn_robot() {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	while (abs(encoder(true) - initialLeftPos) < sweep_range
			&& abs(encoder(false) - initialRightPos) < sweep_range) {
		run(MOTOR_L_NORMAL, -MOTOR_L_NORMAL);
	}
	stop_motors();

	initialLeftPos = encoder(true);
	initialRightPos = encoder(false);
	float min_dis = 500;
	int sensor_dis = get_back_distance();
	const int alpha = 0.3;
	sweep_pos = 0;

	while (abs(encoder(true) - initialLeftPos) < (sweep_range * 2)
			&& abs(encoder(false) - initialRightPos) < (sweep_range * 2)) {
		run(-MOTOR_L_NORMAL, MOTOR_L_NORMAL);
		sensor_dis = (alpha * get_back_distance()) + ((1 - alpha) * sensor_dis);
		if (sensor_dis < min_dis) {
			min_dis = sensor_dis;
			sweep_pos = (abs(encoder(true) - initialLeftPos)
					+ abs(encoder(false) - initialRightPos)) / 2;
		}
	}
	stop_motors();

	initialLeftPos = encoder(true);
	initialRightPos = encoder(false);

	while (abs(encoder(true) - initialLeftPos) < ((sweep_range * 2) - sweep_pos)
			&& abs(encoder(false) - initialRightPos)
					< ((sweep_range * 2) - sweep_pos)) {
		run(MOTOR_L_MIN, -MOTOR_R_MIN);
	}
	stop_motors();
}

void task4_ball_shoot() {
	stop_motors();
	task4_oled_state(4);
	run_esc(0);
	HAL_Delay(1000);
	ball_feeder(0);
	HAL_Delay(50);
	ball_feeder(1);
	HAL_Delay(1000);
	run_esc(1);
}

void task4_return_robot() {
	task4_oled_state(7);
//	sweep_pos -= sweep_range;
//	int initialLeftPos = encoder(true);
//	int initialRightPos = encoder(false);
//
//	while (abs(encoder(true) - initialLeftPos) < abs(sweep_pos)
//			&& abs(encoder(false) - initialRightPos) < abs(sweep_pos)) {
//		if (sweep_pos < 0)
//			run(-MOTOR_L_MIN, MOTOR_R_MIN);
//		else
//			run(MOTOR_L_MIN, -MOTOR_R_MIN);
//	}
//	stop_motors();

	switch (basket) {
	case 0: //A
		turn_left_custom(2475, 2475, 0);
//		turn_left_45(0);
//		turn_left_90(0);
		break;
	case 1: //B
		turn_right_custom(2475, 2475, 0);
//		turn_right_45(0);
//		turn_right_90(0);
		break;
	case 2: //C
		turn_left_custom(825, 825, 0);
//		turn_right_45(0);
//		turn_left_90(0);
		break;
	case 3: //D
		turn_right_custom(825, 825, 0);
//		turn_left_45(0);
//		turn_right_90(0);
		break;
	}

	stop_motors();
	buzzer(2);
	HAL_Delay(500);
	move_backward(800); // Get to the center
	stop_motors();
	HAL_Delay(500);
}

void task4() {
	state = 0;
	task4_oled_init();
	task4_math();
	task4_oled_state(0);
	while (get_button(3) == 0) {
		int sensor_reading = get_line_sensors();
		int junction = get_junction_type(sensor_reading, 0);
		int L = get_ir_left();
		int R = get_ir_right();

		if (state == 0 && junction == 4) {
			turn_right_90(1);
			task4_oled_state(1);
			state = 1;
			continue;
		}

		while (state == 1 && junction == 2 && L == 0 && R == 0) {
			run(MOTOR_L_NORMAL, MOTOR_R_NORMAL);
			int L = get_ir_left();
			int R = get_ir_right();
			if (L == 1 && R == 1) {
				state = 2;
				break;
			}
			buzzer(1);
		}

		if (state == 2 && junction == 2 && L == 1 && R == 1) {
			task4_align_robot();
//			task4_turn_robot();
			task4_ball_shoot();
			if (collected == 0) {
				task3_release_ball(0);
			}
			task4_return_robot();
			collected += 1;
			if (collected == 5) {
				task4_oled_state(5);
				task4_align_robot_front();
				turn_left_180(0);
				state = 3;
			}
			continue;
		}

		while (state == 3 && L == 1 && R == 1) {
			L = get_ir_left();
			R = get_ir_right();
			run(MOTOR_L_NORMAL, MOTOR_R_NORMAL);
		}

		if (state == 3 && junction != 2) {
			state = 4;
			continue;
		}

		if (state == 4 && junction == 2) {
			task4_oled_state(6);
			turn_right_90(1);
			break;
		}

		line_follow_move(sensor_reading, 0);
	}

	task4_oled_state(8);

	// Task 4 - 5 line follow
	while (get_button(3) == 0) {
		int sensor_reading = get_line_sensors();
		int junction = get_junction_type(sensor_reading, 0);

		if (junction == 2) {
			break;
		} else if (junction == 3) {
			turn_left_90(1);
//			turn_left_scanning(LEFT_L_60_ENCODER_COUNT,
//			LEFT_R_60_ENCODER_COUNT,
//			FORWARD_90_ENCODER_COUNT);
			continue;
		} else if (junction == 4) {
			turn_right_90(1);
//			turn_right_scanning(RIGHT_L_60_ENCODER_COUNT,
//			RIGHT_R_60_ENCODER_COUNT,
//			FORWARD_90_ENCODER_COUNT);
			continue;
		}

		line_follow_move(sensor_reading, 1);
	}

	stop_motors();
	move_backward(1000);
}
