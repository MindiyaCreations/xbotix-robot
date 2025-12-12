#include "sensor.h"
#include "main.h"
#include "fastled.h"
#include "io.h"
#include "vl53l0x_api.h"
#include "vl53l0x_platform.h"

extern ADC_HandleTypeDef hadc1;
extern I2C_HandleTypeDef hi2c1;
ADC_ChannelConfTypeDef ADC_CH_Cfg = { 0 };
static int sensor_reading_red = 0, sensor_reading_green = 0,
		sensor_reading_blue = 0;
static int prev_junc = -1, prev_junc_cnt = 0;

VL53L0X_Dev_t sensor_l, sensor_r, sensor_f;

void tof_init() {
	VL53L0X_Error Status = VL53L0X_ERROR_NONE;
	uint32_t refSpadCount;
	uint8_t isApertureSpads;
	uint8_t VhvSettings;
	uint8_t PhaseCal;

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_Delay(10);

	sensor_l.I2cHandle = &hi2c1;
	sensor_l.I2cDevAddr = 0x52;

	VL53L0X_DataInit(&sensor_l);
	VL53L0X_StaticInit(&sensor_l);

	Status = VL53L0X_SetDeviceAddress(&sensor_l, 0x30 * 2);
	if (Status == VL53L0X_ERROR_NONE) {
		sensor_l.I2cDevAddr = 0x60;
	}

	VL53L0X_PerformRefSpadManagement(&sensor_l, &refSpadCount,
			&isApertureSpads);
	VL53L0X_PerformRefCalibration(&sensor_l, &VhvSettings, &PhaseCal);

	VL53L0X_SetLimitCheckValue(&sensor_l, VL53L0X_CHECKENABLE_SIGMA_FINAL_RANGE,
			18 * 65536);
	VL53L0X_SetLimitCheckValue(&sensor_l,
	VL53L0X_CHECKENABLE_SIGNAL_RATE_FINAL_RANGE, 16384);
	VL53L0X_SetMeasurementTimingBudgetMicroSeconds(&sensor_l, 33000);

	VL53L0X_SetDeviceMode(&sensor_l, VL53L0X_DEVICEMODE_CONTINUOUS_RANGING);
	VL53L0X_StartMeasurement(&sensor_l);

	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_SET);
	HAL_Delay(10);

	sensor_r.I2cHandle = &hi2c1;
	sensor_r.I2cDevAddr = 0x52;

	VL53L0X_DataInit(&sensor_r);
	VL53L0X_StaticInit(&sensor_r);

	Status = VL53L0X_SetDeviceAddress(&sensor_r, 0x32 * 2);
	if (Status == VL53L0X_ERROR_NONE) {
		sensor_r.I2cDevAddr = 0x64;
	}

	VL53L0X_PerformRefSpadManagement(&sensor_r, &refSpadCount,
			&isApertureSpads);
	VL53L0X_PerformRefCalibration(&sensor_r, &VhvSettings, &PhaseCal);

	VL53L0X_SetLimitCheckValue(&sensor_r, VL53L0X_CHECKENABLE_SIGMA_FINAL_RANGE,
			18 * 65536);
	VL53L0X_SetLimitCheckValue(&sensor_r,
	VL53L0X_CHECKENABLE_SIGNAL_RATE_FINAL_RANGE, 16384);
	VL53L0X_SetMeasurementTimingBudgetMicroSeconds(&sensor_r, 33000);

	VL53L0X_SetDeviceMode(&sensor_r, VL53L0X_DEVICEMODE_CONTINUOUS_RANGING);
	VL53L0X_StartMeasurement(&sensor_r);

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET);
	HAL_Delay(10);

	sensor_f.I2cHandle = &hi2c1;
	sensor_f.I2cDevAddr = 0x52;

	VL53L0X_DataInit(&sensor_f);
	VL53L0X_StaticInit(&sensor_f);

//	Status = VL53L0X_SetDeviceAddress(&sensor_f, 0x32 * 2);
//	if (Status == VL53L0X_ERROR_NONE) {
//		sensor_f.I2cDevAddr = 0x64;
//	}

	VL53L0X_PerformRefSpadManagement(&sensor_f, &refSpadCount,
			&isApertureSpads);
	VL53L0X_PerformRefCalibration(&sensor_f, &VhvSettings, &PhaseCal);

	VL53L0X_SetLimitCheckValue(&sensor_f, VL53L0X_CHECKENABLE_SIGMA_FINAL_RANGE,
			18 * 65536);
	VL53L0X_SetLimitCheckValue(&sensor_f,
	VL53L0X_CHECKENABLE_SIGNAL_RATE_FINAL_RANGE, 16384);
	VL53L0X_SetMeasurementTimingBudgetMicroSeconds(&sensor_f, 33000);

	VL53L0X_SetDeviceMode(&sensor_f, VL53L0X_DEVICEMODE_CONTINUOUS_RANGING);
	VL53L0X_StartMeasurement(&sensor_f);
}

int analogRead(int ADC_Channels) {
	ADC_ChannelConfTypeDef ADC_CH_Cfg = { 0 }; // Ensure clean init

	ADC_CH_Cfg.Rank = ADC_REGULAR_RANK_1;
	ADC_CH_Cfg.SamplingTime = ADC_SAMPLETIME_387CYCLES_5; // Keep this high
	ADC_CH_Cfg.Channel = ADC_Channels;

	/* 1. Configure the Channel */
	HAL_ADC_ConfigChannel(&hadc1, &ADC_CH_Cfg);

	/* 2. DUMMY READ (To flush the capacitor) */
	HAL_ADC_Start(&hadc1);
	HAL_ADC_PollForConversion(&hadc1, 10); // Increased timeout slightly for safety
	volatile int trash = HAL_ADC_GetValue(&hadc1); // Read and discard

	/* 3. REAL READ (Capacitor is now pre-charged close to target) */
	HAL_ADC_Start(&hadc1);
	HAL_ADC_PollForConversion(&hadc1, 10);
	int valid_value = HAL_ADC_GetValue(&hadc1);

	/* 4. Stop ADC (Good practice to reset state) */
	HAL_ADC_Stop(&hadc1);

	return valid_value;
}

int reading_to_mV(int reading) {
	return int(float(reading) * 3260 / 1024);
}

int get_left_distance() {
	VL53L0X_RangingMeasurementData_t datal;
	VL53L0X_GetRangingMeasurementData(&sensor_l, &datal);
	return int((datal.RangeMilliMeter - 16.2) / 1.03);
//	return reading_to_mV(analogRead(ADC_CHANNEL_4));
//	return int(
//			(129600.0 / (float(reading_to_mV(analogRead(ADC_CHANNEL_4))) - 34.0))
//					- 4.2);
}

int get_right_distance() {
	VL53L0X_RangingMeasurementData_t datar;
	VL53L0X_GetRangingMeasurementData(&sensor_r, &datar);
	return int((datar.RangeMilliMeter - 11.1) / 1.13);
//	return reading_to_mV(analogRead(ADC_CHANNEL_14));
//	return int(
//			(129600.0
//					/ (float(reading_to_mV(analogRead(ADC_CHANNEL_14))) - 34.0))
//					- 4.2);
}

int get_front_distance() {
	VL53L0X_RangingMeasurementData_t dataf;
	VL53L0X_GetRangingMeasurementData(&sensor_f, &dataf);
	return dataf.RangeMilliMeter - 40;
//	return analogRead(ADC_CHANNEL_18);
//	return int(
//			(49560.0 / (float(reading_to_mV(analogRead(ADC_CHANNEL_18))) - 58.0)));
}

int get_back_distance() {
	return analogRead(ADC_CHANNEL_19);
	return int(
			(58500.0 / (float(reading_to_mV(analogRead(ADC_CHANNEL_19))) - 70.0)));
}

int get_ir_left() { // 0 - White | 1 - Black
	return HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_1) == GPIO_PIN_SET;
}

int get_ir_right() { // 0 - White | 1 - Black
	return HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_2) == GPIO_PIN_SET;
}

extern I2C_HandleTypeDef hi2c1;

int get_line_sensors() {
	HAL_StatusTypeDef status;
	uint8_t SLAVE_ADDRESS_8BIT = 0x12 << 1;
	uint8_t reg_address = 0x30;
	uint8_t read_data = 0;

	status = HAL_I2C_Master_Transmit(&hi2c1, SLAVE_ADDRESS_8BIT, &reg_address,
			1, 100);

	if (status != HAL_OK) {
		return -1;
	}

	HAL_Delay(10);

	status = HAL_I2C_Master_Receive(&hi2c1, SLAVE_ADDRESS_8BIT, &read_data, 1,
			100);

	if (status != HAL_OK) {
		return -1;
	}

	return (int) read_data;
}

int get_junction_type(int sensor, int quick) {
	int junc = 0;
	switch (sensor) {
	case 255: //11111111
		junc = 1;// All white
		break;
	case 0:   //00000000
	case 1:   //00000001
	case 128: //10000000
		junc = 2; // All black
		break;
	case 15: //00001111
	case 7:  //00000111
	case 3:  //00000011
		junc = 3; // Left turn
		break;
	case 240: //11110000
	case 224: //11100000
	case 192: //11000000
		junc = 4; // Right turn
		break;
	case 135: //10001111
		junc = 5; // Left turn Task 2
		break;
	case 225: //11100001
		junc = 6; // Right turn Task 2
		break;
	case 60: //00111100
		junc = 7; // Box placement Task 1
		break;
	}
	if(quick){
		return junc;
	}
	if(junc == 0){
		prev_junc = 0;
		prev_junc_cnt = 0;
		return 0;
	}
	if(junc == prev_junc)
		prev_junc_cnt += 1;
	prev_junc = junc;
	if(prev_junc_cnt >= 1){
		prev_junc_cnt = 0;
		prev_junc = 0;
		return junc;
	}
	return 0;
}

int get_opto_isolator() {
	if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_10) == GPIO_PIN_RESET)
		return 1;
	if (HAL_GPIO_ReadPin(GPIOE, GPIO_PIN_4) == GPIO_PIN_RESET)
		return 2;
	return 0;
}

int get_color_sensor_values(int type) {
	switch (type) {
	case 0:
		return sensor_reading_red;
		break;
	case 1:
		return sensor_reading_green;
		break;
	case 2:
		return sensor_reading_blue;
		break;
	}
}

// Box : Red | Blue
int get_color_box() {
	color_sensor(1); // RED
	HAL_Delay(100);
	sensor_reading_red = 0;
	sensor_reading_blue = 0;
	for (int i = 0; i < 20; i++) {
		sensor_reading_red += analogRead(ADC_CHANNEL_11);
		HAL_Delay(10);
	}
	color_sensor(2); // BLUE
	HAL_Delay(100);
	for (int i = 0; i < 20; i++) {
		sensor_reading_blue += analogRead(ADC_CHANNEL_11);
		HAL_Delay(10);
	}
	color_sensor(0);
	if (sensor_reading_red > sensor_reading_blue) {
		return 1; // RED
	} else {
		return 0; // BLUE
	}
}

// Ball : Red | Green
int get_color_ball() {
	color_sensor(3); // RED
	sensor_reading_red = 0;
	sensor_reading_green = 0;
	for (int i = 0; i < 20; i++) {
		sensor_reading_red += analogRead(ADC_CHANNEL_11);
		HAL_Delay(10);
	}
	color_sensor(4); // GREEN
	for (int i = 0; i < 20; i++) {
		sensor_reading_green += analogRead(ADC_CHANNEL_11);
		HAL_Delay(10);
	}
	color_sensor(0);
	if (sensor_reading_red > sensor_reading_green) {
		return 1; // RED
	} else {
		return 0; // GREEN
	}
}

int tower_color(int isRed) {
	int ldr2 = analogRead(ADC_CHANNEL_3); //Tower Color Right
	int ldr3 = analogRead(ADC_CHANNEL_7); //Tower Color Left

	if (isRed) {
		return ldr2;
	} else {
		return ldr3;
	}
}
