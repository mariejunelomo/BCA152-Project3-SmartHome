#include "driver/ledc.h"
#include "esp_err.h"
#include "esp_log.h"
#include "door_servo.h"

#define SERVO_GPIO       14
#define SERVO_FREQ_HZ    50       // one pulse every 20000 us
#define SERVO_CLOSED_US  500      // about 0 degrees
#define SERVO_OPEN_US    1500     // about 90 degrees

static const char *TAG = "door_servo";

static uint32_t pulse_to_duty(uint32_t pulse_us)
{
    return (pulse_us * (1 << 14)) / 20000;
}

void door_servo_init(void)
{
    ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_14_BIT,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = SERVO_FREQ_HZ,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer));

    ledc_channel_config_t channel = {
        .gpio_num = SERVO_GPIO,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0,
        .duty = pulse_to_duty(SERVO_CLOSED_US),
    };
    ESP_ERROR_CHECK(ledc_channel_config(&channel));

    ESP_LOGI(TAG, "Servo ready on GPIO %d, door closed", SERVO_GPIO);
}

void door_servo_set(bool open)
{
    uint32_t duty = pulse_to_duty(open ? SERVO_OPEN_US : SERVO_CLOSED_US);

    ESP_ERROR_CHECK(ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, duty));
    ESP_ERROR_CHECK(ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0));

    ESP_LOGI(TAG, "Door %s", open ? "OPEN" : "CLOSED");
}