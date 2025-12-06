#ifndef INC_OLED_H_
#define INC_OLED_H_

void print_sensor();
void print_page(int page);
void motor_test_page(int type);
void print_tuning(float Kp, float Kd, int isKp, int sensor_reading, int error);
void print_tuning_wall(float Kp, float Kd, int isKp, int left, int right,
		int error, int left_speed, int right_speed);
void print_tower_data(float red_confidence, float green_confidence,
		int ambient_red, int ambient_green, int red_reading, int green_reading);
void print_color_data(int a, int b);
void print_align(int dis, int delta, int error);

#endif
