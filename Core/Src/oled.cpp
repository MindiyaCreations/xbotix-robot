#include "main.h"
#include "oled.h"
#include "sensor.h"
#include "motor.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include <cstdio>

void print_sensor() {
	ssd1306_Fill(Black);
	ssd1306_SetCursor(2, 0);
	char msg_buffer[20];
	snprintf(msg_buffer, 20, "L - %d R - %d", get_left_distance(),
			get_right_distance());
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20, "F - %d B - %d", get_front_distance(),
			get_back_distance());
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 20);
	snprintf(msg_buffer, 20, "L - %d P - %d R - %d", get_ir_left(),
			get_line_sensors(), get_ir_right());
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 30);
	snprintf(msg_buffer, 20, "R %d G %d C %d", analogRead(ADC_CHANNEL_3), //Tower Right
	analogRead(ADC_CHANNEL_7), //Tower Left
	analogRead(ADC_CHANNEL_11) //LDR
			);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 40);
	snprintf(msg_buffer, 20, "O %d 1 %d 2 %d 3 %d 4 %d", get_opto_isolator(),
			HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_0),
			HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_1),
			HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_2),
			HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_3));
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_UpdateScreen();
	HAL_Delay(100);
}

void print_align(int dis, int delta, int error) {
	ssd1306_Fill(Black);
	ssd1306_SetCursor(2, 0);
	char msg_buffer[20];
	snprintf(msg_buffer, 20, "F - %d", dis);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20, "delta - %d", delta);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 20);
	snprintf(msg_buffer, 20, "error - %d", error);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);
	ssd1306_UpdateScreen();
}

void print_gyro(float Ax, float Ay, float Az, float Gx, float Gy, float Gz,
		float z_rotation) {
	ssd1306_Fill(Black);
	char msg_buffer[40];

	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, sizeof(msg_buffer), "A: %.3f %.3f %.3f", Ax, Ay, Az);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, sizeof(msg_buffer), "G: %.3f %.3f %.3f", Gx, Gy, Gz);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 20);
	snprintf(msg_buffer, sizeof(msg_buffer), "Rot: %.6f", z_rotation);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_UpdateScreen();
}

void print_gyro_raw(int Ax, int Ay, int Az, int Gx, int Gy, int Gz,
		float z_rotation) {
	ssd1306_Fill(Black);
	char msg_buffer[40];

	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, sizeof(msg_buffer), "A: %d %d %d", Ax, Ay, Az);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, sizeof(msg_buffer), "G: %d %d %d", Gx, Gy, Gz);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 20);
	snprintf(msg_buffer, sizeof(msg_buffer), "Rot: %.6f", z_rotation);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_UpdateScreen();
}

void print_page(int page) {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	switch (page) {
	case 0:
		snprintf(msg_buffer, 20, "Config");
		break;
	case 1:
		snprintf(msg_buffer, 20, "Start");
		break;
	case 2:
		snprintf(msg_buffer, 20, "Task 2");
		break;
	case 3:
		snprintf(msg_buffer, 20, "Task 3");
		break;
	case 4:
		snprintf(msg_buffer, 20, "Task 4");
		break;
	case 5:
		snprintf(msg_buffer, 20, "Task 5");
		break;
	case 6:
		snprintf(msg_buffer, 20, "Task 1 Only");
		break;
	case 7:
		snprintf(msg_buffer, 20, "Task 2 Only");
		break;
	case 8:
		snprintf(msg_buffer, 20, "Task 3 Only");
		break;
	case 9:
		snprintf(msg_buffer, 20, "Task 4 Only");
		break;
	case 10:
		snprintf(msg_buffer, 20, "Task 5 Only");
		break;
	case 11:
		snprintf(msg_buffer, 20, "Sensor");
		break;
	case 12:
		snprintf(msg_buffer, 20, "Turns");
		break;
	case 13:
		snprintf(msg_buffer, 20, "Motor 500");
		break;
	case 14:
		snprintf(msg_buffer, 20, "Motor 800");
		break;
	case 15:
		snprintf(msg_buffer, 20, "Motor 1000");
		break;
	case 16:
		snprintf(msg_buffer, 20, "Ball Shoot");
		break;
	case 17:
		snprintf(msg_buffer, 20, "Get Box");
		break;
	case 18:
		snprintf(msg_buffer, 20, "Get Ball");
		break;
	case 19:
		snprintf(msg_buffer, 20, "Get Battery");
		break;
	case 20:
		snprintf(msg_buffer, 20, "Line following");
		break;
	case 21:
		snprintf(msg_buffer, 20, "Wall following");
		break;
	case 22:
		snprintf(msg_buffer, 20, "Battery Lock");
		break;
	case 23:
		snprintf(msg_buffer, 20, "Tower Color");
		break;
	case 24:
		snprintf(msg_buffer, 20, "MPU 6050");
		break;
	case 25:
		snprintf(msg_buffer, 20, "Arm test");
		break;
	}

	ssd1306_WriteString(msg_buffer, Font_11x18, White);

	ssd1306_SetCursor(2, 18);
	snprintf(msg_buffer, 20, "Press Red - Conti");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 28);
	snprintf(msg_buffer, 20, "Press Blue - Next");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_UpdateScreen();
}

void print_config_page(int id, int task_1_arc_crosses,
		int task_2_color_lit_tresh, int task_4_ball_shoot_speed,
		int task_5_bat_grab_dir, int FORWARD_90_WALL_ENCODER_COUNT,
		int FORWARD_90_WALL_AFTER_ENCODER_COUNT,
		int FORWARD_90_WALL_ENCODER_COUNT_SUBLANE,
		int FORWARD_90_WALL_AFTER_ENCODER_COUNT_SUBLANE) {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Config Page");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20,
			((id == 0) ? "o Task 1 Cross %d" : "Task 1 Cross %d"),
			task_1_arc_crosses);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 20);
	snprintf(msg_buffer, 20, ((id == 1) ? "o Task 2 Lit %d" : "Task 2 Lit %d"),
			task_2_color_lit_tresh);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 30);
	snprintf(msg_buffer, 20, ((id == 2) ? "o Ball shoot %d" : "Ball shoot %d"),
			task_4_ball_shoot_speed);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 40);
	switch (id) {
	case 3:
		snprintf(msg_buffer, 20, "o Battery %c",
				(task_5_bat_grab_dir == 0) ? 'L' : 'R');
		ssd1306_WriteString(msg_buffer, Font_6x8, White);
		break;
	case 4:
		snprintf(msg_buffer, 20, "o B ENC LANE %d",
				FORWARD_90_WALL_ENCODER_COUNT);
		ssd1306_WriteString(msg_buffer, Font_6x8, White);
		break;
	case 5:
		snprintf(msg_buffer, 20, "o A LANE %d",
				FORWARD_90_WALL_AFTER_ENCODER_COUNT);
		ssd1306_WriteString(msg_buffer, Font_6x8, White);
		break;
	case 6:
		snprintf(msg_buffer, 20, "o B SLANE %d",
				FORWARD_90_WALL_ENCODER_COUNT_SUBLANE);
		ssd1306_WriteString(msg_buffer, Font_6x8, White);
		break;
	case 7:
		snprintf(msg_buffer, 20, "o A SLANE %d",
				FORWARD_90_WALL_AFTER_ENCODER_COUNT_SUBLANE);
		ssd1306_WriteString(msg_buffer, Font_6x8, White);
		break;
	}

	ssd1306_SetCursor(2, 50);
	snprintf(msg_buffer, 20, ((id == 8) ? "o Exit Page" : "Exit Page"));
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_UpdateScreen();
}

void motor_test_page(int type) {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	switch (type) {
	case 0:
		snprintf(msg_buffer, 20, "L 45");
		break;
	case 1:
		snprintf(msg_buffer, 20, "R 45");
		break;
	case 2:
		snprintf(msg_buffer, 20, "L 90");
		break;
	case 3:
		snprintf(msg_buffer, 20, "R 90");
		break;
	case 4:
		snprintf(msg_buffer, 20, "L 180");
		break;
	case 5:
		snprintf(msg_buffer, 20, "R 180");
		break;
	}

	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20, "Press Red - Conti");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 20);
	snprintf(msg_buffer, 20, "Press Blue - Skip");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 30);
	snprintf(msg_buffer, 20, "Press Black - Exit");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 40);
	snprintf(msg_buffer, 20, "L - %d R - %d", encoder(1), encoder(0));
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_UpdateScreen();
}

void print_tuning(float Kp, float Kd, int isKp, int sensor_reading, int error) {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "PID Tuning");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20, ((isKp == 0) ? "o Kp %d.%d" : "Kp %d.%d"), int(Kp),
			int(int(Kp * 10) % 10));
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 20);
	snprintf(msg_buffer, 20, ((isKp == 1) ? "o Kd %d.%d" : "Kd %d.%d"), int(Kd),
			int(int(Kd * 10) % 10));
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 30);
	snprintf(msg_buffer, 20, "Sensor Read = %d", sensor_reading);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 40);
	snprintf(msg_buffer, 20, "Error = %d", error);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_UpdateScreen();
}

void print_tuning_wall(float Kp, float Kd, float Kp_angle, int isKp, int left,
		int right, int error, int left_speed, int right_speed) {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "PID Tuning");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20, ((isKp == 0) ? "o Kp %d.%d" : "Kp %d.%d"), int(Kp),
			int(int(Kp * 10) % 10));
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 20);
	snprintf(msg_buffer, 20, ((isKp == 1) ? "o Kd %d.%d" : "Kd %d.%d"), int(Kd),
			int(int(Kd * 10) % 10));
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 30);
	snprintf(msg_buffer, 20, ((isKp == 2) ? "o KpA %d.%d" : "KpA %d.%d"),
			int(Kp_angle), int(int(Kp_angle * 10) % 10));
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 40);
	snprintf(msg_buffer, 20, "%d %d %d", left, right, error);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 50);
	snprintf(msg_buffer, 20, "L = %d | R = %d", left_speed, right_speed);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_UpdateScreen();
}

void print_tower_data(int red, int green) {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Tower Color");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20, "R:%d | G:%d", red, green);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_UpdateScreen();
}

void print_servo_test(int id, int val) {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	switch (id) {
	case 0:
		snprintf(msg_buffer, 20, "GRIPPER");
		break;
	case 1:
		snprintf(msg_buffer, 20, "ARM");
		break;
	case 2:
		snprintf(msg_buffer, 20, "BOX LOCK");
		break;
	case 3:
		snprintf(msg_buffer, 20, "BALL FEEDER");
		break;
	case 4:
		snprintf(msg_buffer, 20, "BAT HOLDER");
		break;
	case 5:
		snprintf(msg_buffer, 20, "ESC");
		break;
	}
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20, "val:%d", val);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_UpdateScreen();
}

void print_color_data(int a, int b) {
	ssd1306_Fill(Black);
	char msg_buffer[20];
	ssd1306_SetCursor(2, 0);
	snprintf(msg_buffer, 20, "Color Detector");
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 10);
	snprintf(msg_buffer, 20, "R:%d", a);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_SetCursor(2, 20);
	snprintf(msg_buffer, 20, "G/B:%d", b);
	ssd1306_WriteString(msg_buffer, Font_6x8, White);

	ssd1306_UpdateScreen();
}
