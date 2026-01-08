#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <stddef.h>

typedef struct {
    char ts[20];
    char meter_ts[20];
    float value;
    char state[10];
} Measurement;

typedef struct {
    char medium[10];
    char type[20];
    char id[30];
    char unit[5];
    Measurement reading;
} Meter;

typedef struct {
    char gw_id[20];
    char capture_date[11];
    char dev_type[15];
    int interval;
    int count;
    Meter meter;
} Gateway;

int to_json(const Gateway *data, char *out, size_t size);

#endif
