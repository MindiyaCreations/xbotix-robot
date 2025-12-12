#ifndef INC_TASK3_H_
#define INC_TASK3_H_

void task3();
void wall_follow_move(int left, int right);
void change_wall(int isKp, float dir);
float get_Kp_wall();
float get_Kp_angle_wall();
float get_Kd_wall();
int get_error_wall();

int get_r_wall_following();
int get_l_wall_following();

void task3_get_ball(int debug);
void task3_release_ball(int debug);

#define open_distance 130
#define open_lane 180

#define WALL_ALPHA 0.8

#endif
