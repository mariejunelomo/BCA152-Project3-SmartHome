#pragma once

#include "sensor_data.h"

void sensors_init(void);
bool sensors_read(sensor_reading_t *out);