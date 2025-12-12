#include "servo.h"
#include "main.h"
#include <map>

using namespace std;

static int saved_gripper = 0;
static int saved_arm = 0;
extern int task_4_ball_shoot_speed;

int angle_pwm(int angle) {
	return 1804 + (1804 * angle / 180);
}

int pwm_angle(int pwm) {
	return int(max((pwm - 1804), 0) * 180 / 1804);
}

void run_esc(int mode) {
	if (mode == 0) {
		for (int i = 0; i < task_4_ball_shoot_speed; i++) {
			TIM3->CCR4 = 1804 + (1804 * i / 180);
			HAL_Delay(4);
		}
	} else if (mode == 1) {
		for (int i = task_4_ball_shoot_speed; i >= 0; i--) {
			TIM3->CCR4 = 1804 + (1804 * i / 180);
			HAL_Delay(4);
		}
	}
}

void gripper(int mode) {
	//0 - open (rest)
	//20 - box grab
	//21 - box slow release to holder
	//22 - box slow release to task
	//23 - box pre-grab move
	//30 - ball open to align
	//31 - ball grab
	//32 - ball open
	//40 - battery check
	map<int, int> mode_to_value = { { 0, 120 }, { 20, 170 }, { 21, 130 }, { 22,
			160 }, { 30, 157 }, { 31, 174 }, { 32, 160 }, { 40, 165 },
			{ 23, 155 } };

	if (mode_to_value.find(mode) == mode_to_value.end()) {
		return;
	}

	int target_value = mode_to_value[mode];
	saved_arm = max(pwm_angle(TIM3->CCR3), mode_to_value[0]);

	int step = (target_value > saved_gripper) ? 1 : -1;

	while (saved_gripper != target_value) {
		saved_gripper += step;
		TIM3->CCR3 = 1804 + (1804 * saved_gripper / 180);
		HAL_Delay(4);
	}
}

void arm(int mode) {
	//0 - upwards (rest)
	//10 - lower the arm to press the button
	//20 - box grabbing level
	//21 - box place level
	//22 - box place align
	//30 - ball grabbing level
	//31 - ball place level
	//40 - battery checking level
	//41 - battery temp resting
	//42 - battery grabbing level
	//43 - battery lifting level

	map<int, int> mode_to_value = { { 0, 290 }, { 10, 19 }, { 20, -15 }, { 21,
			300 }, { 22, 290 }, { 30, 60 }, { 31, 300 }, { 40, 80 },
			{ 41, 200 }, { 42, 170 }, { 43, 185 } };

	if (mode_to_value.find(mode) == mode_to_value.end()) {
		return;
	}

	int target_value = mode_to_value[mode];
	saved_arm = pwm_angle(TIM3->CCR1);

	int step = (target_value > saved_arm) ? 1 : -1;

	while (saved_arm != target_value) {
		saved_arm += step;
		TIM3->CCR1 = 1804 + (1804 * saved_arm / 180);
		HAL_Delay(8);
	}
}

void box_lock(int mode) {
	//0 - default
	//10 - lock box
	//20 - lock ball
	map<int, int> mode_to_value = { { 0, 120 }, { 10, 200 }, { 20, 200 } };

	if (mode_to_value.find(mode) == mode_to_value.end()) {
		return;
	}

	int target_value = mode_to_value[mode];
	saved_arm = pwm_angle(TIM3->CCR2);

	int step = (target_value > saved_arm) ? 1 : -1;

	while (saved_arm != target_value) {
		saved_arm += step;
		TIM3->CCR2 = 1804 + (1804 * saved_arm / 180);
		HAL_Delay(4);
	}
}

void ball_feeder(int mode) {
	//0 - block (reset)
	//1 - pass ball
	map<int, int> mode_to_value = { { 0, 156 }, { 1, 0 } };

	if (mode_to_value.find(mode) == mode_to_value.end()) {
		return;
	}

	int target_value = mode_to_value[mode];
	saved_arm = pwm_angle(TIM4->CCR1);

	int step = (target_value > saved_arm) ? 1 : -1;

	while (saved_arm != target_value) {
		saved_arm += step;
		TIM4->CCR1 = 1804 + (1804 * saved_arm / 180);
		HAL_Delay(4);
	}
}

void battery_holder(int mode) {
	// 0 - normal (reset)
	// 10 - battery open
	// 11 - battery grab
	// 12 - battery lock
	map<int, int> mode_to_value = { { 0, 160 }, { 10, 0 }, { 11, 150 }, { 12,
			165 } };

	if (mode_to_value.find(mode) == mode_to_value.end()) {
		return;
	}

	int target_value = mode_to_value[mode];
	saved_arm = pwm_angle(TIM4->CCR2);

	int step = (target_value > saved_arm) ? 1 : -1;

	while (saved_arm != target_value) {
		saved_arm += step;
		TIM4->CCR2 = 1804 + (1804 * saved_arm / 180);
		HAL_Delay(4);
	}
}

int servo_test_get_cur(int id) {
	switch (id) {
	case 0: // GRIPPER
		return pwm_angle(TIM3->CCR3);
		break;
	case 1: // ARM
		return pwm_angle(TIM3->CCR1);
		break;
	case 2: // BOX LOCK
		return pwm_angle(TIM3->CCR2);
		break;
	case 3: // BALL FEEDER
		return pwm_angle(TIM4->CCR1);
		break;
	case 4: // BAT HOLDER
		return pwm_angle(TIM4->CCR2);
		break;
	case 5: // ESC
		return task_4_ball_shoot_speed;
		break;
	}
}

int servo_test_get_min_max(int id, int isMax) {
	int arr[6][2] = { { 120, 180 }, { -15, 300 }, { 0, 250 }, { 0, 200 }, {
			-100, 200 }, { 0, 180 } };
	return arr[id][isMax];
}

void esc_test(int speed) {
	for (int i = 0; i < speed; i++) {
		TIM3->CCR4 = 1804 + (1804 * i / 180);
		HAL_Delay(4);
	}
	HAL_Delay(500);
	ball_feeder(0);
	HAL_Delay(50);
	ball_feeder(1);
	for (int i = speed; i >= 0; i--) {
		TIM3->CCR4 = 1804 + (1804 * i / 180);
		HAL_Delay(4);
	}
}

void servo_test(int id, int angle) {
	int target_value = angle;
	saved_arm = servo_test_get_cur(id);

	int step = (target_value > saved_arm) ? 1 : -1;

	while (saved_arm != target_value) {
		saved_arm += step;
		int pwm = 1804 + (1804 * saved_arm / 180);

		switch (id) {
		case 0: // GRIPPER
			TIM3->CCR3 = pwm;
			break;
		case 1: // ARM
			TIM3->CCR1 = pwm;
			break;
		case 2: // BOX LOCK
			TIM3->CCR2 = pwm;
			break;
		case 3: // BALL FEEDER
			TIM4->CCR1 = pwm;
			break;
		case 4: // BAT HOLDER
			TIM4->CCR2 = pwm;
			break;
		}
		HAL_Delay(8);
	}
}
