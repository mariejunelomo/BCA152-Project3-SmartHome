#include "timesync.h"
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include "freertos/FreeRTOS.h"
#include "esp_netif_sntp.h"
#include "esp_log.h"

static const char *TAG = "timesync";

bool timesync_start(uint32_t timeout_ms)
{
    setenv("TZ", "PST-8", 1);
    tzset();

    esp_sntp_config_t cfg = ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
    if (esp_netif_sntp_init(&cfg) != ESP_OK) {
        ESP_LOGE(TAG, "SNTP init failed");
        return false;
    }

    if (esp_netif_sntp_sync_wait(pdMS_TO_TICKS(timeout_ms)) != ESP_OK) {
        ESP_LOGW(TAG, "Time sync timed out");
        return false;
    }

    time_t now;
    time(&now);
    struct tm t;
    localtime_r(&now, &t);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &t);
    ESP_LOGI(TAG, "Time synchronized: %s (Philippine time)", buf);
    return true;
}

bool timesync_is_valid(void)
{
    time_t now;
    time(&now);
    return now > 1700000000;
}

int64_t timesync_now_ms(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (int64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
}