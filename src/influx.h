#pragma once

#include <stdbool.h>
#include "sensor_data.h"

bool influx_init(void);
bool influx_write(const sensor_reading_t *reading);