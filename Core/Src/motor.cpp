#include "IO.h"
#include "main.h"
#include "motor_speeds.h"
#include <algorithm>
#include "motor.h"
#include "sensor.h"
#include "task3.h"
#include "fastled.h"
#include "task_helper.h"

using namespace std;

int currentSpeedLeftA = 0;
int currentSpeedLeftB = 0;
int currentSpeedRightA = 0;
int currentSpeedRightB = 0;
const int accelerationStep = 100;

extern int FORWARD_90_WALL_ENCODER_COUNT;
extern int FORWARD_90_WALL_AFTER_ENCODER_COUNT;
extern int FORWARD_90_WALL_ENCODER_COUNT_SUBLANE;
extern int FORWARD_90_WALL_AFTER_ENCODER_COUNT_SUBLANE;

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
		TIM1->CCR1 = -targetRightSpeed;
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
		TIM1->CCR3 = -targetLeftSpeed;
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

void move_forward_slow(int encoder_cnts, int left_motor_speed,
		int right_motor_speed) {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = encoder_cnts;
	int totalCountRight = encoder_cnts;

	while (abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight) {
		run(left_motor_speed, right_motor_speed);
	}
	stop_motors();
}

void move_backward_slow(int encoder_cnts) {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = encoder_cnts;
	int totalCountRight = encoder_cnts;

	while (abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight) {
		run(-MOTOR_L_MIN, -MOTOR_R_MIN);
	}
	stop_motors();
}

void move_forward(int encoder_cnts) {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = encoder_cnts;
	int totalCountRight = encoder_cnts;

	while (abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight) {
		run(MOTOR_L_NORMAL, MOTOR_R_NORMAL);
	}
	stop_motors();
}

void move_forward_wall(int encoder_cnts) {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = encoder_cnts;
	int totalCountRight = encoder_cnts;

	int left = get_left_distance();
	int right = get_right_distance();
//	int front = get_front_distance();

	while ((abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight)
//			&& (front < 20)
	) {
		left = (WALL_ALPHA * get_left_distance()) + ((1 - WALL_ALPHA) * left);
		right = (WALL_ALPHA * get_right_distance())
				+ ((1 - WALL_ALPHA) * right);
//		front = (WALL_ALPHA * get_front_distance())
//				+ ((1 - WALL_ALPHA) * front);
		wall_follow_move(left, right);
//		run(MOTOR_L_NORMAL, MOTOR_R_NORMAL);
	}
	stop_motors();
//	if (front < 20) {
//		buzzer(2);
//		move_forward(500);
//	}
}

void move_foward_wall_in_lane(int isLeftLane, int untilClose) {
	int left = get_left_distance();
	int right = get_right_distance();
	while ((untilClose == 0)
			&& ((isLeftLane && left > open_distance)
					|| ((isLeftLane == 0) && right > open_distance))
			|| (untilClose == 0)
					&& ((isLeftLane && left < open_distance)
							|| ((isLeftLane == 1) && right < open_distance))) {
		left = (WALL_ALPHA * get_left_distance()) + ((1 - WALL_ALPHA) * left);
		right = (WALL_ALPHA * get_right_distance())
				+ ((1 - WALL_ALPHA) * right);
		wall_follow_move(left, right);
	}
	stop_motors();
}

void move_foward_line_follow(int encoder_cnts) {
	int sensor_reading = get_line_sensors();
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = encoder_cnts;
	int totalCountRight = encoder_cnts;

	while (abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight) {
		line_follow_move(sensor_reading, 1);
	}
	stop_motors();
}

void move_forward_no_stop(int encoder_cnts) {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = encoder_cnts;
	int totalCountRight = encoder_cnts;

	while (abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight) {
		run(MOTOR_L_NORMAL, MOTOR_R_NORMAL);
	}
}

void move_backward(int encoder_cnts) {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = encoder_cnts;
	int totalCountRight = encoder_cnts;

	while (abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight) {
		run(-MOTOR_L_NORMAL, -MOTOR_R_NORMAL);
	}
	stop_motors();
}

void turn_left_encoder(int left_encoder, int right_encoder) {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = left_encoder;
	int totalCountRight = right_encoder;

	while (abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight) {
		run(-MOTOR_L_NORMAL, MOTOR_R_NORMAL);
	}
	stop_motors();
}

void turn_right_encoder(int left_encoder, int right_encoder) {
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	int totalCountLeft = left_encoder;
	int totalCountRight = right_encoder;

	while (abs(encoder(true) - initialLeftPos) < totalCountLeft
			&& abs(encoder(false) - initialRightPos) < totalCountRight) {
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

void turn_left_60(int isMoveForward) {
	if (isMoveForward) {
		move_forward(FORWARD_60_ENCODER_COUNT);
		HAL_Delay(500);
	}
	turn_left_encoder(LEFT_L_60_ENCODER_COUNT, LEFT_R_60_ENCODER_COUNT);
}

void turn_right_60(int isMoveForward) {
	if (isMoveForward) {
		move_forward(FORWARD_60_ENCODER_COUNT);
		HAL_Delay(500);
	}
	turn_right_encoder(RIGHT_L_60_ENCODER_COUNT, RIGHT_R_60_ENCODER_COUNT);
}

void turn_left_120(int isMoveForward) {
	if (isMoveForward) {
		move_forward(FORWARD_120_ENCODER_COUNT);
		HAL_Delay(500);
	}
	turn_left_encoder(LEFT_L_120_ENCODER_COUNT, LEFT_R_120_ENCODER_COUNT);
}

void turn_right_120(int isMoveForward) {
	if (isMoveForward) {
		move_forward(FORWARD_120_ENCODER_COUNT);
		HAL_Delay(500);
	}
	turn_right_encoder(RIGHT_L_120_ENCODER_COUNT, RIGHT_R_120_ENCODER_COUNT);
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

void turn_left_custom(int left_cnt, int right_cnt, int forward_cnt) {
	if (forward_cnt > 0) {
		move_forward(forward_cnt);
		HAL_Delay(500);
	}
	turn_left_encoder(left_cnt, right_cnt);
}

void turn_right_custom(int left_cnt, int right_cnt, int forward_cnt) {
	if (forward_cnt > 0) {
		move_forward(forward_cnt);
		HAL_Delay(500);
	}
	turn_right_encoder(left_cnt, right_cnt);
}

void turn_left_scanning(int left_cnt, int right_cnt, int forward_cnt) {
	if (forward_cnt > 0) {
		move_forward(forward_cnt);
		HAL_Delay(500);
	}
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	while (abs(encoder(true) - initialLeftPos) < left_cnt
			&& abs(encoder(false) - initialRightPos) < right_cnt) {
		run(-MOTOR_L_NORMAL, MOTOR_R_NORMAL);
	}

	int sensor_reading = get_line_sensors();
	while (sensor_reading == 255) {
		sensor_reading = get_line_sensors();
		run(-MOTOR_L_NORMAL, MOTOR_R_NORMAL);
	}
	stop_motors();
}

void turn_right_scanning(int left_cnt, int right_cnt, int forward_cnt) {
	if (forward_cnt > 0) {
		move_forward(forward_cnt);
		HAL_Delay(500);
	}
	int initialLeftPos = encoder(true);
	int initialRightPos = encoder(false);

	while (abs(encoder(true) - initialLeftPos) < left_cnt
			&& abs(encoder(false) - initialRightPos) < right_cnt) {
		run(MOTOR_L_NORMAL, -MOTOR_R_NORMAL);
	}

	int sensor_reading = get_line_sensors();
	while (sensor_reading == 255) {
		sensor_reading = get_line_sensors();
		run(MOTOR_L_NORMAL, -MOTOR_R_NORMAL);
	}
	stop_motors();
}

void turn_left_90_wall(int isMoveForward) {
//	move_foward_wall_in_lane(1, 1);
//	buzzer(1);
//	HAL_Delay(500);
	if (isMoveForward == 1 || isMoveForward == 2) {
		move_forward_wall(FORWARD_90_WALL_ENCODER_COUNT);
		buzzer(2);
		HAL_Delay(500);
	}
	if (isMoveForward == 3) {
		move_forward_wall(FORWARD_90_WALL_ENCODER_COUNT_SUBLANE);
		buzzer(2);
		HAL_Delay(500);
	}
	turn_left_encoder(LEFT_L_90_ENCODER_COUNT, LEFT_R_90_ENCODER_COUNT);
	HAL_Delay(500);
	if (isMoveForward == 2) {
//			move_foward_wall_in_lane(1, 0);
//			buzzer(1);
		move_forward_wall(FORWARD_90_WALL_AFTER_ENCODER_COUNT);
		HAL_Delay(500);
	} else if (isMoveForward == 3) {
		//		move_foward_wall_in_lane(0, 0);
		//		buzzer(1);
		//		HAL_Delay(500);
		move_forward_wall (FORWARD_90_WALL_AFTER_ENCODER_COUNT_SUBLANE);
		HAL_Delay(500);
	}
}

void turn_right_90_wall(int isMoveForward) {
//	move_foward_wall_in_lane(0, 1);
//	buzzer(1);
//	HAL_Delay(500);
	if (isMoveForward == 1 || isMoveForward == 2) {
		move_forward_wall(FORWARD_90_WALL_ENCODER_COUNT);
		buzzer(2);
		HAL_Delay(500);
	}
	if (isMoveForward == 3) {
		move_forward_wall(FORWARD_90_WALL_ENCODER_COUNT_SUBLANE);
		buzzer(2);
		HAL_Delay(500);
	}
	turn_right_encoder(RIGHT_L_90_ENCODER_COUNT, RIGHT_R_90_ENCODER_COUNT);
	HAL_Delay(500);
	if (isMoveForward == 2) {
//		move_foward_wall_in_lane(0, 0);
//		buzzer(1);
//		HAL_Delay(500);
		move_forward_wall(FORWARD_90_WALL_AFTER_ENCODER_COUNT);
		HAL_Delay(500);
	} else if (isMoveForward == 3) {
		//		move_foward_wall_in_lane(0, 0);
		//		buzzer(1);
		//		HAL_Delay(500);
		move_forward_wall (FORWARD_90_WALL_AFTER_ENCODER_COUNT_SUBLANE);
		HAL_Delay(500);
	}
}
