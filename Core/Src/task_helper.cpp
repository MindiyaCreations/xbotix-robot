#include "main.h"
#include "task_helper.h"
#include "motor.h"
#include "motor_speeds.h"
#include <algorithm>

using namespace std;

static int prev_error = 0;

static float Kp = 6;
static float Kd = 0;
static int error = 0;

inline float constrain(float s, float a, float b) {
	return max(min(s, b), a);
}

void change(int isKp, float dir) {
	switch (isKp) {
	case 0:
		Kp += dir;
		break;
	case 1:
		Kd += dir;
		break;
	}
}

float get_Kp() {
	return Kp;
}

float get_Kd() {
	return Kd;
}

int get_error() {
	return error;
}

void line_follow_move(int sensor_reading,int autocorrect) {

	if (sensor_reading != 255 || autocorrect == 0) {
		error = 0;

		for (int i = 0; i < 4; i++) {
			error += ((sensor_reading >> i) & 1) ? (4 - i) * 100 : 0;
		}
		for (int i = 7; i >= 4; i--) {
			error -= ((sensor_reading >> i) & 1) ? (i - 3) * 100 : 0;
		}
		error /= 8 - __builtin_popcount(sensor_reading);
		error = (error * Kp) + ((error - prev_error) * Kd);
		prev_error = error;
	}



	int L = constrain(int(MOTOR_L_NORMAL - error), MOTOR_L_MIN, MOTOR_L_MAX);
	int R = constrain(int(MOTOR_R_NORMAL + error), MOTOR_R_MIN, MOTOR_R_MAX);

	run(L, R);
}
