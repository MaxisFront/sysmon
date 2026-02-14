#include "cpu.h"
#include "memory.h"
#include "uptime.h"
#include <stdio.h>
#include <unistd.h>

int main() {
    while (1)
    {
        printf("\033[H\033[J");
        // || ------- SYSTEM MONITORING ------- ||

        display_cpu_info();
        display_memory_info();
        display_uptime_info();

        // || -------------------------------- ||
        sleep(1);
    }
    return 0;
}