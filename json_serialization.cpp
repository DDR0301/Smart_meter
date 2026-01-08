#include "json_initializer.h"
#include <cstdio>
#include <cstring>

#define APPEND(fmt, ...)                                       \
    do {                                                       \
        int n = snprintf(ptr, remaining, fmt, ##__VA_ARGS__); \
        if (n < 0 || n >= (int)remaining)                     \
            return JSON_BUFFER_TOO_SMALL;                     \
        ptr += n;                                              \
        remaining -= n;                                       \
    } while (0)

JsonStatus serialize_to_json(
    const GatewayData *input,
    char *output,
    size_t output_size
) {
    if (!input || !output || output_size == 0)
        return JSON_INVALID_INPUT;

    char *ptr = output;
    size_t remaining = output_size;

    APPEND("[{");
    APPEND("\"gatewayId\":\"%s\",", input->gatewayId);
    APPEND("\"date\":\"%s\",", input->date);
    APPEND("\"deviceType\":\"%s\",", input->deviceType);
    APPEND("\"interval_minutes\":%u,", input->interval_minutes);
    APPEND("\"total_readings\":%u,", input->total_readings);

    APPEND("\"values\":{");
    APPEND("\"device_count\":%u,", input->device_count);
    APPEND("\"readings\":[");

    for (uint8_t i = 0; i < input->device_count; i++) {
        const DeviceReading *dev = &input->devices[i];

        APPEND("{");
        APPEND("\"media\":\"%s\",", dev->media);
        APPEND("\"meter\":\"%s\",", dev->meter);
        APPEND("\"deviceId\":\"%s\",", dev->deviceId);
        APPEND("\"unit\":\"%s\",", dev->unit);
        APPEND("\"data\":[");

        for (uint8_t j = 0; j < dev->data_count; j++) {
            const MeterDataPoint *dp = &dev->data[j];

            APPEND("{");
            APPEND("\"timestamp\":\"%s\",", dp->timestamp);
            APPEND("\"meter_datetime\":\"%s\",", dp->meter_datetime);
            APPEND("\"total_m3\":%.3f,", dp->total_m3);
            APPEND("\"status\":\"%s\"", dp->status);
            APPEND("}");

            if (j < dev->data_count - 1) APPEND(",");
        }

        APPEND("]}");
        if (i < input->device_count - 1) APPEND(",");
    }

    APPEND("]}");
    APPEND("}]");

    return JSON_OK;
}
