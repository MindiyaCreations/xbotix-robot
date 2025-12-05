#include "servo.h"
#include "main.h"
#include <map>

using namespace std;

static int saved_gripper = 0;
static int saved_arm = 0;

int angle_pwm(int angle) {
	return 1804 + (1804 * angle / 180);
}

int pwm_angle(int pwm) {
	return int((pwm - 1804) * 180 / 1804);
}

void run_esc(int mode) {
	if (mode == 0) {
		for (int i = 0; i < 90; i++) {
			TIM3->CCR4 = 1804 + (1804 * i / 180);
			HAL_Delay(10);
		}
	} else if (mode == 1) {
		for (int i = 90; i >= 0; i--) {
			TIM3->CCR4 = 1804 + (1804 * i / 180);
			HAL_Delay(10);
		}
	}
}

void gripper(int mode) {
	//0 - open (rest)
	//10 - grab box
	//20 - grab ball
	//30 - grab bat voltage
	map<int, int> mode_to_value = { { 0, 100 }, { 10, 180 }, { 20, 180 }, { 30,
			160 } };

	if (mode_to_value.find(mode) == mode_to_value.end()) {
		return;
	}

	int target_value = mode_to_value[mode];
	saved_arm = pwm_angle(TIM3->CCR3);

	int step = (target_value > saved_gripper) ? 1 : -1;

	while (saved_gripper != target_value) {
		saved_gripper += step;
		TIM3->CCR3 = 1804 + (1804 * saved_gripper / 180);
		HAL_Delay(10);
	}
}

void arm(int mode) {
	//0 - upwards (rest)
	//10 - grab box
	//11 - hold box
	//12 - place box
	//13 - box battery holder
	//20 - push button
	//30 - grab ball
	//31 - place ball
	//32 - hold ball
	//40 - grab bat voltage
	//41 - hold bat
	//42 - place bat

	map<int, int> mode_to_value = { { 0, 220 }, { 10, -95 }, { 11, 278 }, { 12,
			-95 }, { 13, -85 }, { 20, 180 }, { 30, -40 }, { 31, 290 },
			{ 32, 220 }, { 40, 10 }, { 41, 70 }, { 42, 90 } };

	if (mode_to_value.find(mode) == mode_to_value.end()) {
		return;
	}

	int target_value = mode_to_value[mode];
	saved_arm = pwm_angle(TIM3->CCR1);

	int step = (target_value > saved_arm) ? 1 : -1;

	while (saved_arm != target_value) {
		saved_arm += step;
		TIM3->CCR1 = 1804 + (1804 * saved_arm / 180);
		HAL_Delay(10);
	}
}

void box_lock(int mode) {
	//0 - unlock (reset)
	//1 - lock box
	if (mode == 0) {
		for (int i = 80; i < 200; i++) {
			TIM3->CCR2 = 1804 + (1804 * i / 180);
			HAL_Delay(10);
		}
	} else if (mode == 1) {
		for (int i = 200; i >= 80; i--) {
			TIM3->CCR2 = 1804 + (1804 * i / 180);
			HAL_Delay(10);
		}
	}
}

void ball_feeder(int mode) {
	//0 - block (reset)
	//1 - pass ball
	int val[2] = { 28, 180 };
	if (mode == 1) {
		for (int i = val[0]; i < val[1]; i++) {
			TIM4->CCR1 = 1804 + (1804 * i / 180);
			HAL_Delay(10);
		}
	} else if (mode == 0) {
		for (int i = val[1]; i >= val[0]; i--) {
			TIM4->CCR1 = 1804 + (1804 * i / 180);
			HAL_Delay(10);
		}
	}
}

void battery_holder(int mode) {
	// 0 - Battery open
	// 1 - Battery close
	// 2 - battery grab
	// 3 - normal (reset)
	map<int, int> mode_to_value = { { 0, -90 }, { 1, 175 }, { 2, 183 },
			{ 3, 170 } };

	if (mode_to_value.find(mode) == mode_to_value.end()) {
		return;
	}

	int target_value = mode_to_value[mode];
	saved_arm = pwm_angle(TIM4->CCR2);

	int step = (target_value > saved_arm) ? 1 : -1;

	while (saved_arm != target_value) {
		saved_arm += step;
		TIM4->CCR2 = 1804 + (1804 * saved_arm / 180);
		HAL_Delay(10);
	}
}
