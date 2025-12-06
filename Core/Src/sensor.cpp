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

VL53L0X_Dev_t sensor_l, sensor_r;

void tof_init() {
	VL53L0X_Error Status = VL53L0X_ERROR_NONE;
	uint32_t refSpadCount;
	uint8_t isApertureSpads;
	uint8_t VhvSettings;
	uint8_t PhaseCal;

	// --- STEP 1: SILENCE THE RIGHT SENSOR (PD4) ---
	// Turns off the sensor on PD4 so we can talk to the other one safely
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_Delay(10);

	// --- STEP 2: CONFIGURE LEFT SENSOR (Always On) ---
	sensor_l.I2cHandle = &hi2c1;
	sensor_l.I2cDevAddr = 0x52; // Default address

	// A. Basic Init
	VL53L0X_DataInit(&sensor_l);
	VL53L0X_StaticInit(&sensor_l);

	// B. Change Address immediately
	Status = VL53L0X_SetDeviceAddress(&sensor_l, 0x30 * 2);
	if (Status == VL53L0X_ERROR_NONE) {
		sensor_l.I2cDevAddr = 0x60; // Update struct manually to new address
	}

	// C. Calibrate Left Sensor
	VL53L0X_PerformRefSpadManagement(&sensor_l, &refSpadCount,
			&isApertureSpads);
	VL53L0X_PerformRefCalibration(&sensor_l, &VhvSettings, &PhaseCal);

	// --- TUNING LEFT SENSOR ---
	// 1. Sigma Limit (18mm) - Allows slightly more noise for longer range
	VL53L0X_SetLimitCheckValue(&sensor_l, VL53L0X_CHECKENABLE_SIGMA_FINAL_RANGE,
			18 * 65536);
	// 2. Signal Rate (0.25 MCPS) - Increases sensitivity to dark/far objects
	VL53L0X_SetLimitCheckValue(&sensor_l,
	VL53L0X_CHECKENABLE_SIGNAL_RATE_FINAL_RANGE, 16384); // 0.25 * 65536
	// 3. Timing Budget (33ms) - Standard speed
	VL53L0X_SetMeasurementTimingBudgetMicroSeconds(&sensor_l, 33000);

	// D. Start Left Sensor
	VL53L0X_SetDeviceMode(&sensor_l, VL53L0X_DEVICEMODE_CONTINUOUS_RANGING);
	VL53L0X_StartMeasurement(&sensor_l);

	// --- STEP 3: WAKE UP RIGHT SENSOR ---
	HAL_GPIO_WritePin(GPIOD, GPIO_PIN_4, GPIO_PIN_SET);
	HAL_Delay(10); // Allow boot time

	// --- STEP 4: CONFIGURE RIGHT SENSOR ---
	sensor_r.I2cHandle = &hi2c1;
	sensor_r.I2cDevAddr = 0x52; // Default address (It just woke up)

	// A. Basic Init
	VL53L0X_DataInit(&sensor_r);
	VL53L0X_StaticInit(&sensor_r);

	// B. Calibrate Right Sensor
	VL53L0X_PerformRefSpadManagement(&sensor_r, &refSpadCount,
			&isApertureSpads);
	VL53L0X_PerformRefCalibration(&sensor_r, &VhvSettings, &PhaseCal);

	// --- TUNING RIGHT SENSOR ---
	// 1. Sigma Limit
	VL53L0X_SetLimitCheckValue(&sensor_r, VL53L0X_CHECKENABLE_SIGMA_FINAL_RANGE,
			18 * 65536);
	// 2. Signal Rate
	VL53L0X_SetLimitCheckValue(&sensor_r,
	VL53L0X_CHECKENABLE_SIGNAL_RATE_FINAL_RANGE, 16384);
	// 3. Timing Budget
	VL53L0X_SetMeasurementTimingBudgetMicroSeconds(&sensor_r, 33000);

	// C. Start Right Sensor
	VL53L0X_SetDeviceMode(&sensor_r, VL53L0X_DEVICEMODE_CONTINUOUS_RANGING);
	VL53L0X_StartMeasurement(&sensor_r);
}

int analogRead(int ADC_Channels) {
	ADC_CH_Cfg.Rank = ADC_REGULAR_RANK_1;
	ADC_CH_Cfg.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
	ADC_CH_Cfg.Channel = ADC_Channels;
	HAL_ADC_ConfigChannel(&hadc1, &ADC_CH_Cfg);
	HAL_ADC_Start(&hadc1);
	HAL_ADC_PollForConversion(&hadc1, 1);
	return HAL_ADC_GetValue(&hadc1);
}

int reading_to_mV(int reading) {
	return int(float(reading) * 3260 / 1024);
}

int get_left_distance() {
	VL53L0X_RangingMeasurementData_t datal;
	VL53L0X_GetRangingMeasurementData(&sensor_l, &datal);
	return int((datal.RangeMilliMeter - 16.2)/1.03);
//	return reading_to_mV(analogRead(ADC_CHANNEL_4));
//	return int(
//			(129600.0 / (float(reading_to_mV(analogRead(ADC_CHANNEL_4))) - 34.0))
//					- 4.2);
}

int get_right_distance() {
	VL53L0X_RangingMeasurementData_t datar;
	VL53L0X_GetRangingMeasurementData(&sensor_r, &datar);
	return int((datar.RangeMilliMeter - 11.1)/1.13);
//	return reading_to_mV(analogRead(ADC_CHANNEL_14));
//	return int(
//			(129600.0
//					/ (float(reading_to_mV(analogRead(ADC_CHANNEL_14))) - 34.0))
//					- 4.2);
}

int get_front_distance() {
//	return analogRead(ADC_CHANNEL_18);
	return int(
			(49560.0 / (float(reading_to_mV(analogRead(ADC_CHANNEL_18))) - 58.0)));
}

int get_back_distance() {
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

int get_junction_type(int sensor) {
	switch (sensor) {
	case 255: // All white
		return 1;
		break;
	case 0: // All black
		return 2;
		break;
	case 15: // Left turn
	case 7:
	case 3:
	case 1:
		return 3;
		break;
	case 240: // Right turn
	case 224:
	case 192:
	case 128:
		return 4;
		break;
	case 135: // Left turn Task 2
		return 5;
		break;
	case 225: // Right turn Task 2
		return 6;
		break;
	case 60: // Box placement Task 1
		return 7;
		break;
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
	for (int i = 0; i < 100; i++) {
		sensor_reading_red += analogRead(ADC_CHANNEL_11);
		HAL_Delay(10);
	}
	color_sensor(4); // GREEN
	for (int i = 0; i < 100; i++) {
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
