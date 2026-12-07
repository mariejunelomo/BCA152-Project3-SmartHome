#include "influx.h"
#include "config.h"
#include <stdio.h>
#include <string.h>
#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "esp_wifi.h"
#include "esp_log.h"

static const char *TAG = "influx";
static const char *ROOM_NAMES[] = {"kitchen", "bathroom", "bedroom", "livingroom"};

static esp_http_client_handle_t client;

bool influx_init(void)
{
    char url[256];
    snprintf(url, sizeof(url), "%s/api/v2/write?org=%s&bucket=%s&precision=ms",
             INFLUX_URL, INFLUX_ORG, INFLUX_BUCKET);

    esp_http_client_config_t cfg = {
        .url = url,
        .method = HTTP_METHOD_POST,
        .crt_bundle_attach = esp_crt_bundle_attach,
        .timeout_ms = 10000,
        .keep_alive_enable = true,
    };

    client = esp_http_client_init(&cfg);
    if (client == NULL) {
        ESP_LOGE(TAG, "HTTP client init failed");
        return false;
    }

    char auth[256];
    snprintf(auth, sizeof(auth), "Token %s", INFLUX_TOKEN);
    esp_http_client_set_header(client, "Authorization", auth);
    esp_http_client_set_header(client, "Content-Type", "text/plain; charset=utf-8");
    return true;
}

bool influx_write(const sensor_reading_t *r)
{
    if (client == NULL) {
        return false;
    }

    int rssi = 0;
    wifi_ap_record_t ap;
    if (esp_wifi_sta_get_ap_info(&ap) == ESP_OK) {
        rssi = ap.rssi;
    }

    const char *room = ROOM_NAMES[r->room];
    char body[256];
    int len = snprintf(body, sizeof(body),
                       "environment,room=%s,device=node-%s "
                       "temperature=%.1f,humidity=%.1f,motion=%di,light=%di,rssi=%di %lld",
                       room, room, r->temperature_c, r->humidity_pct,
                       r->motion ? 1 : 0, r->light_level, rssi,
                       (long long)r->timestamp_ms);

    esp_http_client_set_post_field(client, body, len);
    esp_err_t err = esp_http_client_perform(client);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "Upload failed: %s", esp_err_to_name(err));
        return false;
    }

    int status = esp_http_client_get_status_code(client);
    if (status != 204) {
        ESP_LOGW(TAG, "InfluxDB returned HTTP %d", status);
        return false;
    }
    return true;
}