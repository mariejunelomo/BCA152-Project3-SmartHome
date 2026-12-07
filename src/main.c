#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "main";

static const char *ROOM_NAMES[] = {"kitchen", "bathroom", "bedroom", "livingroom"};

void app_main(void)
{
    ESP_LOGI(TAG, "Node room: %s", ROOM_NAMES[NODE_ROOM]);
    ESP_LOGI(TAG, "Has servo: %d, fake sensors: %d", HAS_SERVO, USE_FAKE_SENSORS);

    while (1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}