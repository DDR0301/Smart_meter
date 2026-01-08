#include <Arduino.h>
#include "json_initializer.h"

#define JSON_BUFFER_SIZE 512

char json_buffer[JSON_BUFFER_SIZE];
GatewayData gateway;

void setup() {
    Serial.begin(115200);
    delay(1000);

    /* -------- Gateway Info -------- */
    strcpy(gateway.gatewayId, "gateway_1234");
    strcpy(gateway.date, "2026-01-08");
    strcpy(gateway.deviceType, "stromleser");
    gateway.interval_minutes = 15;
    gateway.total_readings = 1;

    /* -------- Device Info -------- */
    gateway.device_count = 1;
    DeviceReading *dev = &gateway.devices[0];

    strcpy(dev->media, "water");
    strcpy(dev->meter, "waterstarm");
    strcpy(dev->deviceId, "stromleser_50898527");
    strcpy(dev->unit, "m3");

    dev->data_count = 1;
    strcpy(dev->data[0].timestamp, "2026-01-08 18:00");
    strcpy(dev->data[0].meter_datetime, "2026-01-08 18:00");
    dev->data[0].total_m3 = 107.752;
    strcpy(dev->data[0].status, "OK");

    /* -------- Serialize -------- */
    JsonStatus status = serialize_to_json(
        &gateway,
        json_buffer,
        JSON_BUFFER_SIZE
    );

    if (status == JSON_OK) {
        Serial.println("JSON OUTPUT:");
        Serial.println(json_buffer);
    } else {
        Serial.println("ERROR: JSON serialization failed");
    }
}

void loop() {
}
