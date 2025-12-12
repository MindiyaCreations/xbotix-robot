#ifndef INC_TASK_HELPER_H_
#define INC_TASK_HELPER_H_

void line_follow_move(int sensor_reading, int autocorrect);
void change(int isKp, float dir);
float get_Kp();
float get_Kd();
int get_error();
void front_align_object(int distance, int tolarance, int debug);
void front_align_object_line_follow(int distance, int tolarance, int debug);

#endif
