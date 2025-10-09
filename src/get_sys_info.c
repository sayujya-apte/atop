#include "get_sys_info.h"
// #include <cstring>
// #include <iomanip>
#include <stdio.h>

int get_no_cpus()
{
    int  no_cpus = 0;
    char line[MAX_LINE_LENGTH];

    FILE* file = fopen("/proc/stat", "r");

    while (fgets(line, sizeof(line), file))
    {
        if (strncmp(line, "cpu", 3) == 0)
        {
            if (line[3] != ' ')
            {
                no_cpus += 1;
            }
        }
    }

    return no_cpus;
}

float get_cpu_load()
{
    char line[MAX_LINE_LENGTH];
    long user, nice, system, idle, iowait, irq, softirq, steal, guest, guest_nice;
    long total_time, idle_time;

    FILE* file = fopen("/proc/stat", "r");

    while (fgets(line, sizeof(line), file))
    {
        if (strncmp(line, "cpu", 3) == 0 && line[3] == ' ')
        {
            sscanf(line, "cpu %ld %ld %ld %ld %ld %ld %ld %ld %ld", &user, &nice, &system, &idle, &iowait, &irq,
                   &softirq, &steal, &guest, &guest_nice);
            total_time = user + nice + system + idle + iowait + irq + softirq + steal + guest + guest_nice;
            idle_time  = idle + iowait;

            float cpu_usage = ((float)(total_time - idle_time) / total_time) * 100.0;
            fclose(file);
            return cpu_usage;
        }
    }

    fclose(file);
    return 0;
}

float get_cpux_load(int x)
{
    char line[MAX_LINE_LENGTH];
    long user, nice, system, idle, iowait, irq, softirq, steal, guest, guest_nice;
    long total_time, idle_time;

    FILE* file = fopen("/proc/stat", "r");

    while (fgets(line, sizeof(line), file))
    {
        if (strncmp(line, "cpu", 3) == 0 && line[3] == (char)x)
        {
            sscanf(line, "cpu %ld %ld %ld %ld %ld %ld %ld %ld %ld", &user, &nice, &system, &idle, &iowait, &irq,
                   &softirq, &steal, &guest, &guest_nice);
            total_time = user + nice + system + idle + iowait + irq + softirq + steal + guest + guest_nice;
            idle_time  = idle + iowait;

            float cpu_usage = ((float)(total_time - idle_time) / total_time) * 100.0;
            fclose(file);
            return cpu_usage;
        }
    }

    fclose(file);
    return 0;
}

float get_mem_usage()
{
    FILE* file = fopen("/proc/meminfo", "r");

    long total_mem, free_mem, avail_mem;

    if (!file)
    {
        perror("fopen status");
        return -1;
    }

    char buf[256];

    while (fgets(buf, 256, file) != NULL)
    {
        if (strncmp(buf, "MemTotal", 9) == 0)
        {
            sscanf(buf, "%ld", total_mem);
        }
        else if (strncmp(buf, "MemFree", 8) == 0)
        {
            sscanf(buf, "%ld", free_mem);
        }
        else if (strncmp(buf, "MemAvailable", 13) == 0)
        {
            sscanf(buf, "%ld", avail_mem);
        }
    }

    fclose(file);

    float memory_usage = ((float)(total_mem - free_mem) / total_mem) * 100;

    return memory_usage;
    ;
}
