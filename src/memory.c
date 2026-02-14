#include "memory.h"
#include <stdio.h>
#include <string.h>

long get_meminfo_value(const char* key) {
    
    FILE* file = fopen("/proc/meminfo", "r");
    if (file == NULL) {
        perror("Error when opening /proc/meminfo");
        return -1;
    }

    char line[256];
    long value_kb = -1;

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, key, strlen(key)) == 0) {
            sscanf(line, "%*s %ld kB", &value_kb);
            break;
        }
    }

    fclose(file);
    return value_kb;
}

void display_memory_info() {

    // Retrieve memory values from /proc/meminfo
    long total_memory_kb = get_meminfo_value("MemTotal:");
    long available_memory_kb = get_meminfo_value("MemAvailable:");

    if (total_memory_kb < 0 || available_memory_kb < 0) {
        printf("Error retrieving memory data.\n");
        return;
    }

    // Convertions (KB => GB) and used memory calculation
    double total_memory_gb = (total_memory_kb) / (1024.0 * 1024.0);
    double available_memory_gb = (available_memory_kb) / (1024.0 * 1024.0);
    double used_memory_gb = total_memory_gb - available_memory_gb;

    printf("| Memory: %.2f GB Used | %.2f GB Available | %.2f GB Total |\n", used_memory_gb, available_memory_gb, total_memory_gb);
}
