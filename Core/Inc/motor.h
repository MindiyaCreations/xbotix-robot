#ifndef INC_MOTOR_H_
#define INC_MOTOR_H_

int encoder(int isLeft);

void run(int targetLeftSpeed, int targetRightSpeed);
void runR(int targetRightSpeed);
void runL(int targetLeftSpeed);

void move_forward(int encoder_cnts);
void move_forward_no_stop(int encoder_cnts);
void move_backward(int encoder_cnts);

void move_forward_slow(int encoder_cnts, int left_motor_speed = 700, int right_motor_speed = 700);
void move_backward_slow(int encoder_cnts);

void turn_left_45(int isMoveForward);
void turn_right_45(int isMoveForward);

void turn_left_60(int isMoveForward);
void turn_right_60(int isMoveForward);

void turn_left_90(int isMoveForward);
void turn_right_90(int isMoveForward);

void turn_left_120(int isMoveForward);
void turn_right_120(int isMoveForward);

void turn_left_custom(int left_cnt,int right_cnt,int forward_cnt);
void turn_right_custom(int left_cnt,int right_cnt,int forward_cnt);

void turn_left_90_wall(int isMoveForward);
void turn_right_90_wall(int isMoveForward);

void turn_left_180(int isMoveForward);
void turn_right_180(int isMoveForward);

void turn_left_scanning(int left_cnt, int right_cnt, int forward_cnt);
void turn_right_scanning(int left_cnt, int right_cnt, int forward_cnt);

void stop_motors();

void move_foward_wall_in_lane(int isLeftLane);
void move_foward_line_follow(int encoder_cnts);

int map_speeds(int s, int a, int b, int min, int max);

#endif /* INC_MOTOR_H_ */
