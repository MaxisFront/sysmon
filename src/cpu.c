#include "cpu.h"
#include <stdio.h>
#include <unistd.h>

// Structure to hold CPU times
typedef struct {
    long long total;
    long long idle;
} cpu_times_t;

static int read_cpu_times(cpu_times_t *times) {
    
    FILE *file = fopen("/proc/stat", "r");
    if (file == NULL){
        perror("Error when opening /proc/stat");
        return -1;
    }

    char line[256];
    if (!fgets(line, sizeof(line), file)) {
        printf("Error reading retrieving CPU data.\n");
        fclose(file);
        return -1;
    }

    // Store the jiffies values
    long long user, nice, system, idle, iowait, irq, softirq, steal;

    if (sscanf(line, "cpu %lld %lld %lld %lld %lld %lld %lld %lld", 
        &user, &nice, &system, &idle, &iowait, &irq, &softirq, &steal) < 0) {
            printf("Error parsing CPU data.\n");
            fclose(file);
            return 1;
        }   
    
    fclose(file);

    times -> total = user + nice + system + idle + iowait + irq + softirq + steal;
    times -> idle = idle + iowait;

    return 0;

}

void display_cpu_info() {
    
    cpu_times_t t1, t2;

    if (read_cpu_times(&t1) != 0) {
        printf("Error retrieving initial CPU data.\n");
        return;
    }

    // Wait a short interval to measure CPU usage
    usleep(500000); // 500 miliseconds

    if (read_cpu_times(&t2) != 0) {
        printf("Error retrieving subsequent CPU data.\n");
        return;
    }

    long long delta_total = t2.total - t1.total;
    long long delta_idle = t2.idle - t1.idle;

    if (delta_total == 0) {
        printf("No CPU activity registered.\n");
        return;
    }

    // Calculate CPU usage percentage
    // The result is double to avoid integer division and lost of precision
    double cpu_usage = (1.0 - ((double)delta_idle / (delta_total))) * 100.0;
    printf("| CPU Usage: %.2f%% |\n", cpu_usage);
}