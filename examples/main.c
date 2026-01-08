#include <stdio.h>
#include <string.h>
#include "serializer.h"

int main() {
    Gateway gw;
    
    strcpy(gw.gw_id, "gateway_1234");
    strcpy(gw.capture_date, "1970-01-01");
    strcpy(gw.dev_type, "stromleser");
    gw.interval = 15;
    gw.count = 1;
    
    strcpy(gw.meter.medium, "water");
    strcpy(gw.meter.type, "waterstarm");
    strcpy(gw.meter.id, "stromleser_50898527");
    strcpy(gw.meter.unit, "m3");
    
    strcpy(gw.meter.reading.ts, "1970-01-01 00:00");
    strcpy(gw.meter.reading.meter_ts, "1970-01-01 00:00");
    gw.meter.reading.value = 107.752f;
    strcpy(gw.meter.reading.state, "OK");
    
    char json[1024];
    int result = to_json(&gw, json, sizeof(json));
    
    if (result == 0) {
        printf("%s\n", json);
    } else {
        printf("Error: buffer overflow\n");
    }
    
    return 0;
}
