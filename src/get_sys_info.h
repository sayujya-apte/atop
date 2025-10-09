#ifndef GET_SYS_INFO_H
#define GET_SYS_INFO_H

#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024

int get_no_cpus();

float get_cpu_load();
float get_cpux_load(int x);

float get_mem_usage();

#endif
