#include "gyro.h"
#include "main.h"
#include "io.h"

extern I2C_HandleTypeDef hi2c1;

#define MPU6050_ADDR 0xD0

#define SMPLRT_DIV_REG 0x19
#define GYRO_CONFIG_REG 0x1B
#define ACCEL_CONFIG_REG 0x1C
#define ACCEL_XOUT_H_REG 0x3B
#define TEMP_OUT_H_REG 0x41
#define GYRO_XOUT_H_REG 0x43
#define PWR_MGMT_1_REG 0x6B
#define WHO_AM_I_REG 0x75

extern int Accel_X_RAW, Accel_Y_RAW, Accel_Z_RAW;
extern int Gyro_X_RAW, Gyro_Y_RAW, Gyro_Z_RAW;

extern float Ax, Ay, Az;
extern float Gx, Gy, Gz;

static float Total_Angle_Z = 0.0;
static uint32_t previous_time = 0;
static float Gz_offset = 0.0;

void gyro_init() {
	uint8_t check;
	uint8_t Data;

	HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, WHO_AM_I_REG, 1, &check, 1, 1000);

	if (check == 0x68) {
		Data = 0;
		HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, PWR_MGMT_1_REG, 1, &Data, 1,
				1000);
		Data = 0x07;
		HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, SMPLRT_DIV_REG, 1, &Data, 1,
				1000);
		Data = 0x00;
		HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, ACCEL_CONFIG_REG, 1, &Data, 1,
				1000);
		Data = 0x00;
		HAL_I2C_Mem_Write(&hi2c1, MPU6050_ADDR, GYRO_CONFIG_REG, 1, &Data, 1,
				1000);
	}

//	buzzer(1);
//	while (!get_button(1))
//		;
//
//	float temp_sum = 0;
//	for (int i = 0; i < 200; i++) {
//		gyro_read();
//		temp_sum += Gz;
//		HAL_Delay(10);
//	}
//	Gz_offset = temp_sum / 200.0;
//	buzzer(1);
}

void accel_read() {
	uint8_t Rec_Data[6];
	HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, ACCEL_XOUT_H_REG, 1, Rec_Data, 6,
			1000);

	Accel_X_RAW = (int16_t) (Rec_Data[0] << 8 | Rec_Data[1]);
	Accel_Y_RAW = (int16_t) (Rec_Data[2] << 8 | Rec_Data[3]);
	Accel_Z_RAW = (int16_t) (Rec_Data[4] << 8 | Rec_Data[5]);

	Ax = Accel_X_RAW / 16384.0;
	Ay = Accel_Y_RAW / 16384.0;
	Az = Accel_Z_RAW / 16384.0;
}

void gyro_read() {
	uint8_t Rec_Data[6];
	HAL_I2C_Mem_Read(&hi2c1, MPU6050_ADDR, GYRO_XOUT_H_REG, 1, Rec_Data, 6,
			1000);

	Gyro_X_RAW = (int16_t) (Rec_Data[0] << 8 | Rec_Data[1]);
	Gyro_Y_RAW = (int16_t) (Rec_Data[2] << 8 | Rec_Data[3]);
	Gyro_Z_RAW = (int16_t) (Rec_Data[4] << 8 | Rec_Data[5]);

	Gx = Gyro_X_RAW / 131.0;
	Gy = Gyro_Y_RAW / 131.0;
	Gz = Gyro_Z_RAW / 131.0;

	Gz -= Gz_offset;
}

float get_rotation(int init){
	if(init){
		previous_time = HAL_GetTick();
		Total_Angle_Z = 0;
		return 0;
	}
	uint32_t current_time = HAL_GetTick();
	float dt = (current_time - previous_time) / 1000.0;
	previous_time = current_time;
	float Gz_corrected = Gz - Gz_offset;
	if (Gz_corrected > -1.0 && Gz_corrected < 1.0) {
	    Gz_corrected = 0.0;
	}

	Total_Angle_Z += Gz_corrected * dt;
	return Total_Angle_Z;
}
