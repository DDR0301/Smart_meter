#ifndef JSON_SERIALIZER_H
#define JSON_SERIALIZER_H

#include <stddef.h>
#include <stdint.h>

/* ---------- CONFIG LIMITS ---------- */
#define MAX_DEVICES       2
#define MAX_DATA_POINTS   2
#define MAX_STR_LEN       32

/* ---------- DATA MODELS ---------- */

typedef struct {
    char timestamp[20];
    char meter_datetime[20];
    float total_m3;
    char status[8];
} MeterDataPoint;

typedef struct {
    char media[MAX_STR_LEN];
    char meter[MAX_STR_LEN];
    char deviceId[MAX_STR_LEN];
    char unit[8];
    uint8_t data_count;
    MeterDataPoint data[MAX_DATA_POINTS];
} DeviceReading;

typedef struct {
    char gatewayId[MAX_STR_LEN];
    char date[11];   // YYYY-MM-DD
    char deviceType[MAX_STR_LEN];
    uint16_t interval_minutes;
    uint16_t total_readings;

    uint8_t device_count;
    DeviceReading devices[MAX_DEVICES];
} GatewayData;

/* ---------- API ---------- */

typedef enum {
    JSON_OK = 0,
    JSON_BUFFER_TOO_SMALL = -1,
    JSON_INVALID_INPUT = -2
} JsonStatus;

JsonStatus serialize_to_json(
    const GatewayData *input,
    char *output,
    size_t output_size
);

#endif
