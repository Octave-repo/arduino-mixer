#ifndef SERIAL_H
#define SERIAL_H

#include "headers.h"

int serial_open(char *device);
int serial_value(int serial, int *is_pressed);

#endif