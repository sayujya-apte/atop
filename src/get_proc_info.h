#ifndef GET_PROC_INFO_H
#define GET_PROC_INFO_H

#define MAX_PATH 256
#define MAX_DATA 512

#include <ctype.h>
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

char** get_all_procs(char*** pids, int* pid_count);

char* get_proc_name(const char* pid);

char* get_proc_state(const char* pid);

char* get_proc_ppid(const char* pid);

char* get_proc_mem_usage(const char* pid);

char* get_proc_cpu_usage(const char* pid);

#endif
