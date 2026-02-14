#include "uptime.h"
#include <stdio.h>

double get_uptime_value() {
    
    FILE* file = fopen("/proc/uptime", "r");
    if (file == NULL) {
        perror("Error when opening /proc/uptime");
        return -1;
    }

    char line[128];
    double uptime_seconds = -1.0;
    
    if (!fgets(line, sizeof(line), file) ) {
        printf("Error reading retrieving uptime data.\n");
        fclose(file);
        return -1.0;
    }

    if (sscanf(line, "%lf", &uptime_seconds) < 0) {
        printf("Error parsing uptime data.\n");
        fclose(file);
        return -1.0;
    }

    fclose(file);
    return uptime_seconds;
}

void display_uptime_info() {

    double uptime_seconds = get_uptime_value();
    if (uptime_seconds < 0) {
        printf("Error retrieving uptime data.\n");
        return;
    }

    // Convertions (seconds => days, hours, minutes)
    // substracting minutes accordingly to avoid carry over
    int days = uptime_seconds / 86400;
    uptime_seconds -= days * 86400;
    
    int hours = uptime_seconds / 3600;
    uptime_seconds -= hours * 3600;

    int minutes = uptime_seconds / 60;    
    uptime_seconds -= minutes * 60;

    printf("| Uptime: %d Days | %d Hours | %d Minutes |\n", days, hours, minutes);
}