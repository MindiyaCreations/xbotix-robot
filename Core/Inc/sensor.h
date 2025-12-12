#ifndef SENSOR_H
#define SENSOR_H

int analogRead(int ADC_Channels);

int get_left_distance();
int get_right_distance();
int get_front_distance();
int get_back_distance();

int get_ir_left();
int get_ir_right();

int get_line_sensors();
int get_junction_type(int sensor, int quick);

int get_opto_isolator();
int get_color_ball();
int get_color_box();
int tower_color(int isRed);
int get_color_sensor_values(int type);

void tof_init();

#endif
