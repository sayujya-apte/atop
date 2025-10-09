#include "get_proc_info.h"
#include <string.h>

char** get_all_procs(char*** pids, int* pid_count)
{
    DIR*           dir;
    struct dirent* entry;

    int capacity = 10;

    dir = opendir("/proc");
    if (!dir)
    {
        perror("opendir status");
        return NULL;
    }

    if (*pids == NULL)
    {
        *pids = (char**)malloc(capacity * sizeof(char*));

        if (*pids == NULL)
        {
            perror("malloc status");
            return NULL;
        }
    }

    for (int i = 0; i < *pid_count; i++)
    {
        free((*pids)[i]);
    }
    *pid_count = 0;

    while ((entry = readdir(dir)) != NULL)
    {
        if (isdigit(entry->d_name[0]))
        {
            char* pid = strdup(entry->d_name);

            if (*pid_count >= capacity)
            {
                capacity *= 2;
                *pids = (char**)realloc(*pids, capacity * sizeof(char*));
                if (*pids == NULL)
                {
                    perror("realloc status");
                    return NULL;
                }
            }

            (*pids)[*pid_count] = pid;
            (*pid_count)++;
        }
    }

    closedir(dir);

    return *pids;
}

char* get_proc_name(const char* pid)
{
    static char process_name[MAX_DATA];
    char        path[MAX_PATH];

    snprintf(path, sizeof(path), "/proc/%s/status", pid);

    FILE* file = fopen(path, "r");

    if (!file)
    {
        perror("fopen status");
        return NULL;
    }

    char line[256];

    while (fgets(line, sizeof(line), file))
    {

        if (strncmp(line, "Name:", 5) == 0)
        {
            line[strcspn(line, "\n")] = 0;

            snprintf(process_name, sizeof(process_name), "%s", line + 6);
            fclose(file);

            return process_name;
        }
    }

    fclose(file);
    return NULL;
}

char* get_proc_state(const char* pid)
{
    static char process_state[MAX_DATA];
    char*       path[MAX_PATH];

    snprintf(path, sizeof(path), "/proc/%s/status", pid);

    FILE* file = fopen(path, "r");

    if (!file)
    {
        perror("fopen status");
        return NULL;
    }

    char line[256];

    while (fgets(line, sizeof(line), file))
    {
        if (strncmp(line, "State:", 6) == 0)
        {
            line[strcspn(line, "\n")] = 0;

            snprintf(process_state, sizeof(process_state), "%s", line + 7);
            fclose(file);

            return process_state;
        }
    }

    fclose(file);
    return NULL;
}

char* get_proc_ppid(const char* pid)
{
    static char process_ppid[MAX_DATA];
    char*       path[MAX_PATH];

    snprintf(path, sizeof(path), "/proc/%s/status", pid);

    FILE* file = fopen(path, "r");

    if (!file)
    {
        perror("fopen status");
        return NULL;
    }

    char line[256];

    while (fgets(line, sizeof(line), file))
    {
        if (strncmp(line, "PPid:", 5) == 0)
        {
            line[strcspn(line, "\n")] = 0;

            snprintf(process_ppid, sizeof(process_ppid), "%s", line + 6);
            fclose(file);

            return process_ppid;
        }
    }

    fclose(file);
    return NULL;
}

char* get_proc_mem_usage(const char* pid)
{
    static char process_memusage[MAX_DATA];
    char*       path[MAX_PATH];

    snprintf(path, sizeof(path), "/proc/%s/status", pid);

    FILE* file = fopen(path, "r");

    if (!file)
    {
        perror("fopen status");
        return NULL;
    }

    char line[256];

    while (fgets(line, sizeof(line), file))
    {
        if (strncmp(line, "VmRSS:", 6) == 0)
        {

            line[strcspn(line, "\n")] = 0;
            line[strcspn(line, "\t")] = 0;

            snprintf(process_memusage, sizeof(process_memusage), "%s", line + 10);
            fclose(file);

            return process_memusage;
        }
    }

    fclose(file);
    return NULL;
}

char* get_proc_cpu_usage(const char* pid)
{
    static char process_cpu_usage[MAX_DATA];
    char*       path[MAX_PATH];

    snprintf(path, sizeof(path), "/proc/%s/stat", pid);

    FILE* file = fopen(path, "r");

    if (!file)
    {
        perror("fopen status");
        return NULL;
    }

    long               utime, stime, cutime, cstime;
    long               start_time;
    long               total_time;
    unsigned long long total_jiffies;

    fscanf(file, "%*d %*s %*c %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %*d %ld %ld %ld %ld %*d %*d %ld", &utime, &stime,
           &cutime, &cstime, &start_time);

    fclose(file);

    total_time    = utime + stime + cutime + cstime;
    total_jiffies = sysconf(_SC_CLK_TCK);

    file = fopen("/proc/uptime", "r");
    if (!file)
    {
        perror("fopen status");
        return NULL;
    }

    double uptime;
    fscanf(file, "%lf", &uptime);
    fclose(file);

    double elapsed_time = uptime - (start_time / (double)total_jiffies);
    double cpu_usage    = (total_time / (double)total_jiffies) / elapsed_time * 100;

    snprintf(process_cpu_usage, sizeof(process_cpu_usage), "%.2f", cpu_usage);

    return process_cpu_usage;
}
