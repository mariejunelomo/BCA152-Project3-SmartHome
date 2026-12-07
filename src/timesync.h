#pragma once

#include <stdbool.h>
#include <stdint.h>

void timesync_init(void);
bool timesync_is_valid(void);
int64_t timesync_now_ms(void);