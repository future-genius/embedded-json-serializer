#include "serializer.h"
#include <stdio.h>
#include <string.h>

int to_json(const Gateway *data, char *out, size_t size) {
    if (!data || !out) return -1;
    
    int pos = 0;
    int written;
    
    written = snprintf(out + pos, size - pos, "[{\"gatewayId\":\"%s\",", data->gw_id);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"date\":\"%s\",", data->capture_date);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"deviceType\":\"%s\",", data->dev_type);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"interval_minutes\":%d,", data->interval);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"total_readings\":%d,", data->count);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"values\":{\"device_count\":1,\"readings\":[{");
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"media\":\"%s\",", data->meter.medium);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"meter\":\"%s\",", data->meter.type);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"deviceId\":\"%s\",", data->meter.id);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"unit\":\"%s\",", data->meter.unit);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"data\":[{");
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"timestamp\":\"%s\",", data->meter.reading.ts);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"meter_datetime\":\"%s\",", data->meter.reading.meter_ts);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"total_m3\":%.3f,", data->meter.reading.value);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    written = snprintf(out + pos, size - pos, "\"status\":\"%s\"}]}]}]}]", data->meter.reading.state);
    if (written < 0 || pos + written >= size) return -1;
    pos += written;
    
    return 0;
}
