#include "main.h"
#include "task1.h"
#include "motor.h"
#include "motor_speeds.h"
#include "sensor.h"
#include "fastled.h"
#include "servo.h"
#include "task_helper.h"
#include "io.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include "oled.h"
#include <cstdio>
#include <string>

static int task_1_f_box = 0;
static int state = 0;
static int color_box = 0;
static int print_state = -1;
static std::string decisions = "";
static std::string junction_types = "";
bool is_left_rule = true;

static int sensor_reading = 0;
static int junction = 0;
static int junction_cat = 0;

extern int task_1_arc_crosses;
int arc_crosses_cnt = 0;

#define JUNCTION_DETECTION_FORWARD 1200

void task1_oled_init() {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Task 1");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);
	ssd1306_UpdateScreen();
}

void task1_oled_state() {
	static int print_state = -1;
	if (state == print_state && junction_cat == 0)
		return;
	print_state = state;
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Task 1 | %d", state);
	ssd1306_WriteString(msg_buffer, Font_11x18, White);
	ssd1306_SetCursor(2, 18);
	snprintf(msg_buffer, 20, "%d %d", junction_cat, arc_crosses_cnt);
	ssd1306_WriteString(msg_buffer, Font_11x18, White);

	ssd1306_SetCursor(2, 36);
	switch (state) {
	case 0:
	case 1:
	case 2:
		switch (junction_cat) {
		case 0:
			snprintf(msg_buffer, 20, "NO JUNC");
			break;
		case 1:
			snprintf(msg_buffer, 20, "EOL");
			break;
		case 2:
			snprintf(msg_buffer, 20, "CROSS");
			break;
		case 3:
			snprintf(msg_buffer, 20, "L ONLY");
			break;
		case 4:
			snprintf(msg_buffer, 20, "R ONLY");
			break;
		case 5:
			snprintf(msg_buffer, 20, "T L");
			break;
		case 6:
			snprintf(msg_buffer, 20, "T R");
			break;
		case 7:
			snprintf(msg_buffer, 20, "T S");
			break;
		case 8:
			snprintf(msg_buffer, 20, "Y");
			break;
		case 9:
			snprintf(msg_buffer, 20, "BOX");
			break;
		}
		break;
	case 3:
		snprintf(msg_buffer, 20, "At ARC");
		break;
	case 4:
		snprintf(msg_buffer, 20, "At T");
		break;
	case 5:
		snprintf(msg_buffer, 20, "1 BOX");
		break;
	case 6:
		snprintf(msg_buffer, 20, "At T 2");
		break;
	case 7:
		snprintf(msg_buffer, 20, "2 BOX");
		break;
	case 8:
		snprintf(msg_buffer, 20, "At ARC");
		break;
	case 9:
		snprintf(msg_buffer, 20, "TASK 2");
		break;
	}
	ssd1306_WriteString(msg_buffer, Font_11x18, White);
	ssd1306_UpdateScreen();
}

void task1_get_box(int debug) {
	// Get to initial position
	arm(0);
	if (state == 0)
		box_lock(0);
	gripper(0);
	battery_holder(0);
	while (debug && !get_button(1))
		;

	//Get to the box gripping point and grip the box
	arm(20);
	HAL_Delay(500);
	move_forward_slow(450);
	HAL_Delay(500);
	move_forward_slow(150, 300, 300);
	HAL_Delay(500);
	gripper(23);
	HAL_Delay(500);
	move_forward_slow(100, 300, 300);
	HAL_Delay(500);
	gripper(20);
	HAL_Delay(500);

	//Get arm to the resting position
	arm(0);
}

void task1_get_box_color(int debug) {
	//Set the box to the color sensor
	arm(21);
	HAL_Delay(1500);

	//Set arm to the resting position and lock the box
	gripper(21);
	HAL_Delay(500);
	arm(22);
	HAL_Delay(500);
	box_lock(10);

	while (debug && !get_button(1))
		;

	//Get box color
	color_box = get_color_box();
	if (color_box == 1)
		tower_led(1);
	else
		tower_led(3);
	print_color_data(get_color_sensor_values(0), get_color_sensor_values(2));
	while (debug && !get_button(1))
		;
	HAL_Delay(1000);
	print_state = -1;
	tower_led(0);
}

void task1_unload_box_lock(int debug) {
	//Unlock box and get the box
	box_lock(0);
	arm(21);
	HAL_Delay(1500);
	gripper(20);
	HAL_Delay(500);
	arm(0);
}

void task1_unload_box(int debug) {
	//Get the arm to the position
	arm(20);
	HAL_Delay(500);
	move_backward(700);
	HAL_Delay(500);

	//Unload the box
	gripper(22);
	HAL_Delay(500);
	move_backward_slow(500);

	//Get the arm to the resting position
	gripper(0);
	arm(0);

	turn_left_180(0);
	HAL_Delay(500);
	move_backward(1400);
	HAL_Delay(500);
}

int get_junction_category(int junction_type) {
	/*
	 Types of junctions that can exist:
	 0 - No junction
	 1 - End of the line
	 2 - Cross junction
	 3 - Left turn (90 degrees)
	 4 - Right turn (90 degrees)
	 5 - T junction Left (90 degrees)
	 6 - T junction Right (90 degrees)
	 7 - T junction Straight
	 8 - Y junction
	 9 - Box placement junction
	 */

	// Get special types to handle
	if (junction_type == 1) {
		return 1; // End of the line
	}

	int step_cnt = 20;
	int step_size = 25;

	if (junction_type == 2) {
		// move robot forward slightly and get multiple readings to confirm junction type
		for (int i = 0; i < step_cnt; i++) {
			move_forward(step_size); // ---- NEED TUNINIG ----
//			stop_motors();
//			HAL_Delay(1000);
					// buzzer(2);
			int sensor_reading = get_line_sensors();
			if (sensor_reading == 0b00111100 || sensor_reading == 0b00111110
					|| sensor_reading == 0b01111100
					|| sensor_reading == 0b01111110) {
//				stop_motors();
//				HAL_Delay(100);
				//		buzzer(1);
				move_forward(
				JUNCTION_DETECTION_FORWARD - step_size * (i + 1)); // ---- NEED TUNINIG ----
				HAL_Delay(100);
				return 8; // Y junction
			}

		}
	}

	if (junction_type == 2 || junction_type == 3 || junction_type == 4) {
		// move robot forward slightly and get multiple readings to confirm junction type
		stop_motors();
		HAL_Delay(100);
//		buzzer(1);
		if (junction_type == 2) {
			move_forward(JUNCTION_DETECTION_FORWARD - step_cnt * step_size); // ---- NEED TUNINIG ----
		} else {
			move_forward(JUNCTION_DETECTION_FORWARD); // ---- NEED TUNINIG ---
		}
		HAL_Delay(100);
//		buzzer(1);
		int new_sensor_reading = get_line_sensors();
		if (new_sensor_reading == 255) {
			if (junction_type == 2) {
				return 7; // T junction Straight
			} else
				return junction_type; // Left or Right turn
		} else {
			if (junction_type == 2) {
				return 2; // Cross junction
			} else if (junction_type == 3) {
				return 5; // T junction Left
			} else if (junction_type == 4) {
				return 6; // T junction Right
			}
		}
	}
	// Remaining types: Y junction No junction
	if (junction_type == 7) {
		return 8; // Y junction
	}

//	if (junction_type == 7){
//		// move robot forward slightly and get multiple readings to confirm junction type
//		int sample_count = 5;
//		int average_sensor_reading = 0;
//		for (int i = 0; i < sample_count; i++) {
//			move_forward(100); // ---- NEED TUNINIG ----
//			stop_motors();
//			HAL_Delay(1000);
//			buzzer(2);
//			int sensor_reading = get_line_sensors();
//			if(sensor_reading == 0b00111100)return 8; // Y junction
//		}
//	}

	return 0; // No junction
}

char substitiute_decision(std::string decision) {
	if (decision == "LBL" || decision == "RBR")
		return 'F';
	else if (decision == "RBF" || decision == "FBR")
		return 'L';
	else if (decision == "LBF" || decision == "FBL")
		return 'R';
	else if (decision == "RBL" || decision == "LBR")
		return 'B';
	else
		return 'X';
}

std::string wrap_decisions(std::string decisions_list) {
	std::string wrapped = decisions_list;
	int wrapped_length = 0;
	int cur_ind = 0;

	while (cur_ind < decisions_list.length()) {
		if (wrapped[wrapped_length - 1] == 'B') {
			wrapped_length -= 1;
			wrapped[wrapped_length - 1] = substitiute_decision(
					wrapped[wrapped_length - 1] + "B"
							+ decisions_list[cur_ind]);
		} else {
			wrapped[wrapped_length] = decisions_list[cur_ind];
			wrapped_length += 1;
		}
		cur_ind += 1;
	}
}

void task1() {
	task_1_f_box = 0;
	state = 0;
	arc_crosses_cnt = 0;
	task1_oled_init();
	/*
	 State values
	 0: Initial (no boxes have been collected)
	 1: First box collected
	 2: Second box collected
	 3: Entered the circle
	 4: At first box placement point
	 5: First box placed, returning to line
	 6: Reached second box placement point
	 7: Second box placed, returning to the T junction in the circle
	 8: At the exit of the circle; Turn right and move along the curve
	 9: Exit the circle; Turn left to rejoin the main line
	 */
	while (true) {
		sensor_reading = get_line_sensors();
		junction = get_junction_type(sensor_reading, 0);

		// Navigation based on left-hand rule and right-hand rule
		if (state <= 2) {
			junction_cat = get_junction_category(junction);
			debug_led(junction_cat + 16);
			task1_oled_state();
			if (junction_cat == 2 && state == 2) {
				arc_crosses_cnt += 1;
				if (arc_crosses_cnt > task_1_arc_crosses) {
					stop_motors();
					move_forward(1000);
					buzzer(2);
					state = 3;
					task1_oled_state();
					continue;
				}
			}
			// Implement left rule and right rule
			if (junction_cat == 4) { // Right turn
				turn_right_scanning(RIGHT_L_45_ENCODER_COUNT,
				RIGHT_R_45_ENCODER_COUNT,
				FORWARD_90_ENCODER_COUNT - JUNCTION_DETECTION_FORWARD);
				decisions += "R";
				junction_types += "4";
				continue;
			}
			if (junction_cat == 6) { // Move Forward
				decisions += "F";
				junction_types += "6";
				continue;
			}
//			if (junction_cat == 8) { // Y junction
//				// Prefer Left
//				// Turn left 60 degrees
//				decisions += "L";
//				junction_types += "8";
//				continue;
//			}
			// End of the line
			if (junction == 1 && abs(get_error()) < 300) {
//			if (junction == 1) {
				stop_motors();
				turn_left_180(0);
				HAL_Delay(500);
				move_backward(2000);
				HAL_Delay(500);
				decisions += "B";
				continue;
			}
			if (junction_cat != 0 && junction_cat != 1 && junction_cat != 9) {
				// Left rule
				turn_left_scanning(LEFT_L_45_ENCODER_COUNT,
				LEFT_R_45_ENCODER_COUNT,
				FORWARD_90_ENCODER_COUNT - JUNCTION_DETECTION_FORWARD);
				decisions += "L";
				junction_types += std::__cxx11::to_string(junction_cat);
				continue;
			}
		}

		// Box detected and need to collect box
		if (state < 2 && get_front_distance() < 30) {
			stop_motors();
			HAL_Delay(500);
			move_backward_slow(300);
			front_align_object_line_follow(80, 5, 1);
//			front_align_object(80, 5, 1);
			task1_get_box(0);
			//box not loaded
			if (task_1_f_box == 0) {
				task1_get_box_color(0);
			}
			task_1_f_box = 1;
			state += 1;
			continue;
		}

		// Entering the circle
//		if (state == 2 && junction == 2 && get_ir_left() && get_ir_right()) {
//			move_forward(100);
//			sensor_reading = get_line_sensors();
//			junction = get_junction_type(sensor_reading);
//			if (junction != 1) {
//				state = 3;
//				continue;
//			}
//		}

		// T junction at box placement point
		if (state == 3 && junction == 2) {
			// Place box according to color
			if (color_box == 1) { // BLUE - Hand | RED - Stored
				turn_right_90(1);
			} else { //RED - Hand | BLUE - Stored
				turn_left_90(1);
			}
			state = 4;
			buzzer(4);
			task1_oled_state();
			continue;
		}

		// At the first box placement point
		if (state == 4 && junction != 0) {
//			if (junction == 7) {
			stop_motors();
			task1_unload_box(0);
			state = 5;
			task1_oled_state();
//			} else {
//				state = 2;
//			}
			continue;
		}

		// Returning to T junction after first box placement
		if (state == 5 && (junction == 3 || junction == 4)) {
			move_forward(1000);
			state = 6;
			task1_oled_state();
			continue;
		}

		// At the second box placement point
		if (state == 6 && junction != 0) {
			stop_motors();
			task1_unload_box_lock(0);
			task1_unload_box(0);
			state = 7;
			task1_oled_state();
			continue;
		}

		// Returning to the T junction in the circle after second box placement
		if (state == 7 && (junction == 3 || junction == 4)) {
			if (junction == 3) {
				turn_left_90(1);
			} else {
				turn_right_90(1);
			}
			state = 8;
			task1_oled_state();
			continue;
		}

		// At the exit of the circle; Turn right and move along the curve
		if (state == 8 && junction == 2) {
			turn_right_90(1);
			state = 9;
			task1_oled_state();
			continue;
		}

		// Exit the circle; Turn left to rejoin the main line
		if (state == 9 && junction == 3) {
			turn_left_custom(1400, 1400, 1600);
			HAL_Delay(500);
			move_backward(800);
			HAL_Delay(500);
			break;
		}

		line_follow_move(sensor_reading, 1);
	}
}

