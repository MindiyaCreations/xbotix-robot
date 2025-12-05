#include "main.h"
#include "helper.h"
#include "io.h"
#include "sensor.h"
#include "motor.h"
#include <string>
#include <cstring>

using namespace std;

extern UART_HandleTypeDef huart4;

static void _UART_Transmit_String(const char *msg_buffer) {
	size_t len = strlen(msg_buffer);

	if (len > 0) {
		HAL_UART_Transmit(&huart4, (uint8_t*) msg_buffer, len, 100);
	}
}

void serialPrint(string a) {
	_UART_Transmit_String(a.c_str());
}

void serialPrint(string a, int b) {
	char msg_buffer[MAX_SERIAL_BUF_SIZE];

	snprintf(msg_buffer, MAX_SERIAL_BUF_SIZE, "%s%d", a.c_str(), b);

	_UART_Transmit_String(msg_buffer);
}

void serialPrintln(string a) {
	char msg_buffer[MAX_SERIAL_BUF_SIZE];

	snprintf(msg_buffer, MAX_SERIAL_BUF_SIZE, "%s\r\n", a.c_str());

	_UART_Transmit_String(msg_buffer);
}

void serialPrintln(string a, int b) {
	char msg_buffer[MAX_SERIAL_BUF_SIZE];

	snprintf(msg_buffer, MAX_SERIAL_BUF_SIZE, "%s%d\r\n", a.c_str(), b);

	_UART_Transmit_String(msg_buffer);
}

void serialPrint_sensor() {
	serialPrintln("get_l_distance = ", get_left_distance());
	serialPrintln("get_r_distance = ", get_right_distance());
	serialPrintln("get_front_distance = ", get_front_distance());
	serialPrintln("get_back_distance = ", get_back_distance());
	serialPrintln("get_ir_left = ", get_ir_left());
	serialPrintln("get_ir_right = ", get_ir_right());
	serialPrintln("get_line_sensors = ", get_line_sensors());
	serialPrintln("get_opto_isolator = ", get_opto_isolator());
	serialPrintln("ldr2 = ", analogRead(ADC_CHANNEL_3));
	serialPrintln("ldr3 = ", analogRead(ADC_CHANNEL_7));
	serialPrintln("encoder L = ", encoder(1));
	serialPrintln("encoder R = ", encoder(0));
}
