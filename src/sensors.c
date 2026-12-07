#include <string.h>
#include "sensors.h"
#include "timesync.h"
#include "esp_random.h"

void sensors_init(void)
{
    // Real sensor setup (DHT22, PIR, LDR) comes later with the hardware.
}

bool sensors_read(sensor_reading_t *out)
{
    memset(out, 0, sizeof(*out));
    out->room = NODE_ROOM;
    out->timestamp_ms = timesync_is_valid() ? timesync_now_ms() : 0;

#if USE_FAKE_SENSORS
    // About 1 in 10 fake reads is rejected, to test the error handling.
    if (esp_random() % 10 == 0) {
        out->valid = false;
        return false;
    }
    out->temperature_c = 25.0f + (esp_random() % 100) / 10.0f;
    out->humidity_pct = 50.0f + (esp_random() % 300) / 10.0f;
    out->motion = (esp_random() % 4) == 0;
    out->light_level = esp_random() % 4096;
    out->valid = true;
    return true;
#else
    out->valid = false;
    return false;
#endif
}