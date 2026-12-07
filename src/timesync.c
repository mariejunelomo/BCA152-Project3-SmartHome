#include "timesync.h"
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include "freertos/FreeRTOS.h"
#include "esp_netif_sntp.h"
#include "esp_log.h"

static const char *TAG = "timesync";

static void on_time_synced(struct timeval *tv)
{
    time_t now = tv->tv_sec;
    struct tm t;
    localtime_r(&now, &t);
    char buf[32];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &t);
    ESP_LOGI(TAG, "Time synchronized: %s (Philippine time)", buf);
}

void timesync_init(void)
{
    setenv("TZ", "PST-8", 1);
    tzset();

    esp_sntp_config_t cfg = ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
    cfg.sync_cb = on_time_synced;
    if (esp_netif_sntp_init(&cfg) != ESP_OK) {
        ESP_LOGE(TAG, "SNTP init failed");
    }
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