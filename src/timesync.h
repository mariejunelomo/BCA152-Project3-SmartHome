#pragma once

#include <stdbool.h>
#include <stdint.h>

bool timesync_start(uint32_t timeout_ms);
bool timesync_is_valid(void);
int64_t timesync_now_ms(void);