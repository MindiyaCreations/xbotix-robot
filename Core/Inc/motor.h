#ifndef INC_MOTOR_H_
#define INC_MOTOR_H_

int encoder(int isLeft);

void run(int targetLeftSpeed, int targetRightSpeed);
void runR(int targetRightSpeed);
void runL(int targetLeftSpeed);

void move_forward(int encoder_cnts);
void move_backward(int encoder_cnts);

void move_forward_slow(int encoder_cnts);
void move_backward_slow(int encoder_cnts);

void turn_left_45(int isMoveForward);
void turn_right_45(int isMoveForward);

void turn_left_90(int isMoveForward);
void turn_right_90(int isMoveForward);

void turn_left_90_wall(int isMoveForward);
void turn_right_90_wall(int isMoveForward);

void turn_left_180(int isMoveForward);
void turn_right_180(int isMoveForward);
void stop_motors();

int map_speeds(int s, int a, int b, int min, int max);

#endif /* INC_MOTOR_H_ */
