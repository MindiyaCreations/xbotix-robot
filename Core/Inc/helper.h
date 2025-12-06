#ifndef HELPER_H
#define HELPER_H
#include <string>

using namespace std;

#define MAX_SERIAL_BUF_SIZE 80

void serialPrint(string a);
void serialPrint(string a, int b);
void serialPrintln(string a);
void serialPrintln(string a, int b);

void serialPrint_sensor();

#endif
