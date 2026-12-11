#include <stdbool.h>
#include <string.h>
#include <strings.h>
#include "esp_log.h"
#include "esp_crt_bundle.h"
#include "mqtt_client.h"
#include "config.h"
#include "door_mqtt.h"
#include "door_servo.h"

static const char *TAG = "door_mqtt";

static bool payload_is(const char *data, int len, const char *word)
{
    return (size_t)len == strlen(word) && strncasecmp(data, word, len) == 0;
}

static void mqtt_event_handler(void *arg, esp_event_base_t base,
                               int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = event_data;

    switch ((esp_mqtt_event_id_t)event_id) {
    case MQTT_EVENT_CONNECTED:
        ESP_LOGI(TAG, "Connected to broker");
        esp_mqtt_client_subscribe(event->client, MQTT_TOPIC_CMD, 1);
        break;

    case MQTT_EVENT_SUBSCRIBED:
        ESP_LOGI(TAG, "Listening for door commands");
        break;

    case MQTT_EVENT_DISCONNECTED:
        ESP_LOGW(TAG, "Disconnected, will retry");
        break;

    case MQTT_EVENT_DATA:
        if (event->retain) {
            ESP_LOGW(TAG, "Old retained command ignored");
        } else if (payload_is(event->data, event->data_len, "OPEN")) {
            ESP_LOGI(TAG, "Command received: OPEN");
            door_servo_set(true);
        } else if (payload_is(event->data, event->data_len, "CLOSE")) {
            ESP_LOGI(TAG, "Command received: CLOSE");
            door_servo_set(false);
        } else {
            ESP_LOGW(TAG, "Unknown command ignored");
        }
        break;

    case MQTT_EVENT_ERROR:
        ESP_LOGW(TAG, "MQTT error");
        break;

    default:
        break;
    }
}

void door_mqtt_start(void)
{
    door_servo_init();

    esp_mqtt_client_config_t cfg = {
        .broker.address.uri = MQTT_BROKER_URI,
        .broker.verification.crt_bundle_attach = esp_crt_bundle_attach,
        .credentials.username = MQTT_USERNAME,
        .credentials.authentication.password = MQTT_PASSWORD,
    };

    esp_mqtt_client_handle_t client = esp_mqtt_client_init(&cfg);
    if (client == NULL) {
        ESP_LOGE(TAG, "Failed to create MQTT client");
        return;
    }

    esp_mqtt_client_register_event(client, ESP_EVENT_ANY_ID, mqtt_event_handler, NULL);
    esp_mqtt_client_start(client);
}