#pragma once
#include <stdbool.h>

// Sets up the servo signal on GPIO 14, starting closed
void door_servo_init(void);

// true = open (90 degrees), false = closed (0 degrees)
void door_servo_set(bool open);