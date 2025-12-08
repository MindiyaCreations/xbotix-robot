#ifndef INC_SERVO_H_
#define INC_SERVO_H_

// TIM3 CH1 - ESC
// TIM3 CH2 - BOX LOCK
// TIM3 CH3 - GRIPPER
// TIM3 CH4 - ARM
// TIM4 CH1 - BALL FEEDER
// TIM4 CH2 - BATTERY HOLDER

void run_esc(int mode);
void gripper(int mode);
void arm(int mode);
void box_lock(int mode);
void ball_feeder(int mode);
void servo(int mode);
void battery_holder(int mode);
int angle_pwm(int angle);

void servo_test(int id,int angle);
int servo_test_get_cur(int id);
int servo_test_get_min_max(int id, int isMax);
void esc_test(int speed);

#endif
