#ifndef INC_OLED_H_
#define INC_OLED_H_

void print_sensor();
void print_page(int page);
void motor_test_page(int type);
void print_tuning(float Kp, float Kd, int isKp, int sensor_reading, int error);
void print_tuning_wall(float Kp, float Kd, float Kp_angle, int isKp, int left,
		int right, int error, int left_speed, int right_speed);
void print_tower_data(int red, int green);
void print_color_data(int a, int b);
void print_align(int dis, int delta, int error);
void print_gyro(float Ax, float Ay, float Az, float Gx, float Gy, float Gz,
		float z_rotation);
void print_gyro_raw(int Ax, int Ay, int Az, int Gx, int Gy, int Gz,
		float z_rotation);
void print_servo_test(int id, int val);
void print_config_page(int id, int task_1_arc_crosses,
		int task_2_color_lit_tresh, int task_4_ball_shoot_speed,
		int task_5_bat_grab_dir, int FORWARD_90_WALL_ENCODER_COUNT,
		int FORWARD_90_WALL_AFTER_ENCODER_COUNT,
		int FORWARD_90_WALL_ENCODER_COUNT_SUBLANE,
		int FORWARD_90_WALL_AFTER_ENCODER_COUNT_SUBLANE);

#endif
