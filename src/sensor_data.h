#pragma once

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    uint8_t room;           // 0 kitchen, 1 bathroom, 2 bedroom, 3 livingroom
    int64_t timestamp_ms;   // time since boot for now; real time comes later
    float temperature_c;
    float humidity_pct;
    bool motion;
    int light_level;        // 0 to 4095
    bool valid;             // false means the read was rejected
} sensor_reading_t;