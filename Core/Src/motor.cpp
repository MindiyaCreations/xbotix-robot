#include "IO.h"
#include "main.h"
#include "motor_speeds.h"
#include <algorithm>
#include "motor.h"

using namespace std;

int currentSpeedLeftA = 0;
int currentSpeedLeftB = 0;
int currentSpeedRightA = 0;
int currentSpeedRightB = 0;
const int accelerationStep = 100;

extern TIM_HandleTypeDef htim2, htim5;

int encoder(int isLeft) {
	if (isLeft == 1)
		return __HAL_TIM_GET_COUNTER(&htim2);
	return __HAL_TIM_GET_COUNTER(&htim5);
}

void stop_motors() {
	TIM1->CCR1 = 1023;
	TIM1->CCR2 = 1023;
	TIM1->CCR3 = 1023;
	TIM1->CCR4 = 1023;
	currentSpeedLeftA = 0;
	currentSpeedLeftB = 0;
	currentSpeedRightA = 0;
	currentSpeedRightB = 0;
}

void run(int targetLeftSpeed, int targetRightSpeed) {
	runL(targetLeftSpeed);
	runR(targetRightSpeed);
}

void runR(int targetRightSpeed) {
	if (targetRightSpeed > 0) {
		// --- Forward Motion ---
		TIM1->CCR2 = targetRightSpeed;
		TIM1->CCR1 = 0;

	} else if (targetRightSpeed < 0) {
		// --- Reverse Motion ---
		TIM1->CCR2 = 0;
		TIM1->CCR1 = targetRightSpeed;
	} else {
		// --- Stop Motion ---
		TIM1->CCR2 = 0;
		TIM1->CCR1 = 0;
	}
}

void runL(int targetLeftSpeed) {
	if (targetLeftSpeed > 0) {
		// --- Forward Motion ---
		TIM1->CCR4 = targetLeftSpeed;
		TIM1->CCR3 = 0;
	} else if (targetLeftSpeed < 0) {
		// --- Reverse Motion ---
		TIM1->CCR4 = 0;
		TIM1->CCR3 = targetLeftSpeed;
	} else {
		// --- Stop Motion ---
		TIM1->CCR4 = 0;
		TIM1->CCR3 = 0;
	}
}

int map_speeds(int s, int a, int b, int min, int max) {
	double normalized_value = (double) (s - a) / (double) (b - a);
	double mapped_double = normalized_value * (max - min) + min;
	return (int) mapped_double;
}

void move_forward(int encoder_cnts) {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = encoder_cnts;
	int totalCountRight = encoder_cnts;
	int rampCountsLeft = totalCountLeft / 3;
	int rampCountsRight = totalCountRight / 3;

	while (abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight) {

//		int countL = abs(encoder(true) - initialLeftPos);
//		int countR = abs(encoder(false) - initialRightPos);
//
//		int targetSpeedL = 0;
//		int targetSpeedR = 0;
//
//		// --- Left motor turning forwards (+) ---
//		if (countL < rampCountsLeft) {
//			// Accelerate
//			targetSpeedL = map_speeds(countL, 0, rampCountsLeft,
//			MOTOR_L_MIN, MOTOR_L_MAX);
//
//		} else if (countL > (totalCountLeft - rampCountsLeft)) {
//			// Decelerate
//			targetSpeedL = map_speeds(totalCountLeft - countL, 0,
//					rampCountsLeft,
//					MOTOR_L_MIN, MOTOR_L_MAX);
//
//		} else {
//			// Constant speed phase
//			targetSpeedL = MOTOR_L_MAX;
//		}
//
//		// --- Right motor turning forward (+) ---
//		if (countR < rampCountsRight) {
//			// Accelerate
//			targetSpeedR = map_speeds(countR, 0, rampCountsRight,
//			MOTOR_R_MIN, MOTOR_R_MAX);
//
//		} else if (countR > (totalCountRight - rampCountsRight)) {
//			// Decelerate: Speed ramps from CONST_SPEED_R back to 0
//			targetSpeedR = map_speeds(totalCountRight - countR, 0,
//					rampCountsRight,
//					MOTOR_R_MIN, MOTOR_R_MAX);
//
//		} else {
//			// Constant speed phase
//			targetSpeedR = MOTOR_R_MAX;
//		}
//
//		run(targetSpeedL, targetSpeedR);

		run(MOTOR_L_NORMAL, MOTOR_R_NORMAL);
	}
	stop_motors();
}

void move_backward(int encoder_cnts) {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = encoder_cnts;
	int totalCountRight = encoder_cnts;
	int rampCountsLeft = totalCountLeft / 3;
	int rampCountsRight = totalCountRight / 3;

	while (abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight) {

//		int countL = abs(encoder(true) - initialLeftPos);
//		int countR = abs(encoder(false) - initialRightPos);
//
//		int targetSpeedL = 0;
//		int targetSpeedR = 0;
//
//		// --- Left motor turning backwards (-) ---
//		if (countL < rampCountsLeft) {
//			// Accelerate
//			targetSpeedL = -map_speeds(countL, 0, rampCountsLeft,
//			MOTOR_L_MIN, MOTOR_L_MAX);
//
//		} else if (countL > (totalCountLeft - rampCountsLeft)) {
//			// Decelerate
//			targetSpeedL = -map_speeds(totalCountLeft - countL, 0,
//					rampCountsLeft,
//					MOTOR_L_MIN, MOTOR_L_MAX);
//
//		} else {
//			// Constant speed phase
//			targetSpeedL = -MOTOR_L_MAX;
//		}
//
//		// --- Right motor turning backward (-) ---
//		if (countR < rampCountsRight) {
//			// Accelerate
//			targetSpeedR = -map_speeds(countR, 0, rampCountsRight,
//			MOTOR_R_MIN, MOTOR_R_MAX);
//
//		} else if (countR > (totalCountRight - rampCountsRight)) {
//			// Decelerate: Speed ramps from CONST_SPEED_R back to 0
//			targetSpeedR = -map_speeds(totalCountRight - countR, 0,
//					rampCountsRight,
//					MOTOR_R_MIN, MOTOR_R_MAX);
//
//		} else {
//			// Constant speed phase
//			targetSpeedR = -MOTOR_R_MAX;
//		}
//
//		run(targetSpeedL, targetSpeedR);
		run(-MOTOR_L_NORMAL, -MOTOR_R_NORMAL);
	}
	stop_motors();
}

void turn_left_encoder(int left_encoder, int right_encoder) {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = left_encoder;
	int totalCountRight = right_encoder;
	int rampCountsLeft = totalCountLeft / 3;
	int rampCountsRight = totalCountRight / 3;

	while (abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight) {
//		int countL = abs(encoder(true) - initialLeftPos);
//		int countR = abs(encoder(false) - initialRightPos);
//
//		int targetSpeedL = 0;
//		int targetSpeedR = 0;
//
//		// --- Left motor turning backwards (-) ---
//		if (countL < rampCountsLeft) {
//			// Accelerate
//			targetSpeedL = -map_speeds(countL, 0, rampCountsLeft,
//			MOTOR_L_MIN, MOTOR_L_MAX);
//
//		} else if (countL > (totalCountLeft - rampCountsLeft)) {
//			// Decelerate
//			targetSpeedL = -map_speeds(totalCountLeft - countL, 0,
//					rampCountsLeft,
//					MOTOR_L_MIN, MOTOR_L_MAX);
//
//		} else {
//			// Constant speed phase
//			targetSpeedL = -MOTOR_L_MAX;
//		}
//
//		// --- Right motor turning forward (+) ---
//		if (countR < rampCountsRight) {
//			// Accelerate
//			targetSpeedR = map_speeds(countR, 0, rampCountsRight,
//			MOTOR_R_MIN, MOTOR_R_MAX);
//
//		} else if (countR > (totalCountRight - rampCountsRight)) {
//			// Decelerate: Speed ramps from CONST_SPEED_R back to 0
//			targetSpeedR = map_speeds(totalCountRight - countR, 0,
//					rampCountsRight,
//					MOTOR_R_MIN, MOTOR_R_MAX);
//
//		} else {
//			// Constant speed phase
//			targetSpeedR = MOTOR_R_MAX;
//		}
//
//		run(targetSpeedL, targetSpeedR);
		run(-MOTOR_L_NORMAL, MOTOR_R_NORMAL);
	}
	stop_motors();
}

void turn_right_encoder(int left_encoder, int right_encoder) {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = left_encoder;
	int totalCountRight = right_encoder;
	int rampCountsLeft = totalCountLeft / 3;
	int rampCountsRight = totalCountRight / 3;

	while (abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight) {

//		int countL = abs(encoder(true) - initialLeftPos);
//		int countR = abs(encoder(false) - initialRightPos);
//
//		int targetSpeedL = 0;
//		int targetSpeedR = 0;
//
//		// --- Left motor turning forwards (+) ---
//		if (countL < rampCountsLeft) {
//			// Accelerate
//			targetSpeedL = map_speeds(countL, 0, rampCountsLeft,
//			MOTOR_L_MIN, MOTOR_L_MAX);
//
//		} else if (countL > (totalCountLeft - rampCountsLeft)) {
//			// Decelerate
//			targetSpeedL = map_speeds(totalCountLeft - countL, 0,
//					rampCountsLeft,
//					MOTOR_L_MIN, MOTOR_L_MAX);
//
//		} else {
//			// Constant speed phase
//			targetSpeedL = MOTOR_L_MAX;
//		}
//
//		// --- Right motor turning backward (-) ---
//		if (countR < rampCountsRight) {
//			// Accelerate
//			targetSpeedR = -map_speeds(countR, 0, rampCountsRight,
//			MOTOR_R_MIN, MOTOR_R_MAX);
//
//		} else if (countR > (totalCountRight - rampCountsRight)) {
//			// Decelerate: Speed ramps from CONST_SPEED_R back to 0
//			targetSpeedR = -map_speeds(totalCountRight - countR, 0,
//					rampCountsRight,
//					MOTOR_R_MIN, MOTOR_R_MAX);
//
//		} else {
//			// Constant speed phase
//			targetSpeedR = -MOTOR_R_MAX;
//		}

		run(MOTOR_L_NORMAL, -MOTOR_R_NORMAL);
	}
	stop_motors();
}

void turn_left_45(int isMoveForward) {
	if (isMoveForward) {
		move_forward(FORWARD_45_ENCODER_COUNT);
		HAL_Delay(500);
	}
	turn_left_encoder(LEFT_L_45_ENCODER_COUNT, LEFT_R_45_ENCODER_COUNT);
}

void turn_right_45(int isMoveForward) {
	if (isMoveForward) {
		move_forward(FORWARD_45_ENCODER_COUNT);
		HAL_Delay(500);
	}
	turn_right_encoder(RIGHT_L_45_ENCODER_COUNT, RIGHT_R_45_ENCODER_COUNT);
}

void turn_left_90(int isMoveForward) {
	if (isMoveForward) {
		move_forward(FORWARD_90_ENCODER_COUNT);
		HAL_Delay(500);
	}
	turn_left_encoder(LEFT_L_90_ENCODER_COUNT, LEFT_R_90_ENCODER_COUNT);
}

void turn_right_90(int isMoveForward) {
	if (isMoveForward) {
		move_forward(FORWARD_90_ENCODER_COUNT);
		HAL_Delay(500);
	}
	turn_right_encoder(RIGHT_L_90_ENCODER_COUNT, RIGHT_R_90_ENCODER_COUNT);
}

void turn_left_180(int isMoveForward) {
	if (isMoveForward) {
		move_forward(FORWARD_180_ENCODER_COUNT);
		HAL_Delay(500);
	}
	turn_left_encoder(LEFT_L_180_ENCODER_COUNT, LEFT_R_180_ENCODER_COUNT);
}

void turn_right_180(int isMoveForward) {
	if (isMoveForward) {
		move_forward(FORWARD_180_ENCODER_COUNT);
		HAL_Delay(500);
	}
	turn_right_encoder(RIGHT_L_180_ENCODER_COUNT, RIGHT_R_180_ENCODER_COUNT);
}
