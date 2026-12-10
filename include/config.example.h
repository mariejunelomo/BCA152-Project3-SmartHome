#pragma once

// Copy this file to include/config.h and fill in your real values.
// include/config.h is ignored by Git. Never commit real secrets.

// Wi-Fi
#define WIFI_SSID        "your-wifi-name"
#define WIFI_PASSWORD    "your-wifi-password"

// InfluxDB
#define INFLUX_URL       "https://your-influxdb-host"
#define INFLUX_ORG       "your-org"
#define INFLUX_BUCKET    "smarthome"
#define INFLUX_TOKEN     "your-write-only-token"

// MQTT (living room node only)
#define MQTT_BROKER_URI  "mqtt://your-broker-host:1883"
#define MQTT_USERNAME    ""
#define MQTT_PASSWORD    ""
#define MQTT_TOPIC_CMD   "bca152/lomo/smarthome/livingroom/door/cmd"

#define MQTT_BROKER_URI  "mqtts://YOUR_BROKER_ADDRESS:8883"
#define MQTT_USERNAME    "YOUR_MQTT_USERNAME"
#define MQTT_PASSWORD    "YOUR_MQTT_PASSWORD"
#define MQTT_TOPIC_CMD   "bca152/lomo/smarthome/livingroom/door/cmd"