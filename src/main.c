#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "sensors.h"
#include "wifi.h"
#include "timesync.h"
#include "influx.h"
#include "door_mqtt.h"

static const char *TAG = "main";
static const char *ROOM_NAMES[] = {"kitchen", "bathroom", "bedroom", "livingroom"};

static QueueHandle_t reading_queue;

static void sensor_task(void *arg)
{
    TickType_t last_wake = xTaskGetTickCount();
    sensor_reading_t reading;

    while (1) {
        if (sensors_read(&reading)) {
            if (xQueueSend(reading_queue, &reading, 0) != pdTRUE) {
                ESP_LOGW(TAG, "Queue full, reading dropped");
            }
        } else {
            ESP_LOGW(TAG, "Sensor read rejected, not sent");
        }
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(1000));
    }
}

static void network_task(void *arg)
{
    sensor_reading_t reading;

    while (1) {
        if (xQueueReceive(reading_queue, &reading, portMAX_DELAY) != pdTRUE) {
            continue;
        }

        if (reading.timestamp_ms == 0) {
            ESP_LOGW(TAG, "Time not synced yet, reading skipped");
        } else if (!wifi_is_connected()) {
            ESP_LOGW(TAG, "Wi-Fi down, reading skipped");
        } else if (influx_write(&reading)) {
            ESP_LOGI(TAG, "[%s] sent t=%.1fC h=%.1f%% motion=%d light=%d",
                     ROOM_NAMES[reading.room], reading.temperature_c,
                     reading.humidity_pct, reading.motion, reading.light_level);
        } else {
            ESP_LOGW(TAG, "[%s] upload failed", ROOM_NAMES[reading.room]);
        }
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "Node room: %s", ROOM_NAMES[NODE_ROOM]);
    ESP_LOGI(TAG, "Has servo: %d, fake sensors: %d", HAS_SERVO, USE_FAKE_SENSORS);

    sensors_init();

    wifi_init_sta();
    timesync_init();
    if (!wifi_wait_connected(15000)) {
        ESP_LOGW(TAG, "Wi-Fi not connected yet, will keep retrying in background");
    }

    influx_init();

    reading_queue = xQueueCreate(10, sizeof(sensor_reading_t));
    if (reading_queue == NULL) {
        ESP_LOGE(TAG, "Failed to create queue");
        return;
    }

    xTaskCreate(sensor_task, "sensor_task", 4096, NULL, 5, NULL);
    xTaskCreate(network_task, "network_task", 12288, NULL, 4, NULL);
    
    if (HAS_SERVO) {
        door_mqtt_start();
    }
}