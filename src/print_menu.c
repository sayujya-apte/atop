#include "print_menu.h"
#include "get_proc_info.h"
#include "get_sys_info.h"

void print_item(WINDOW* menu_win, char* pid, int y)
{
    const char* proc_name  = get_proc_name(pid);
    const char* proc_state = get_proc_state(pid);
    const char* proc_ppid  = get_proc_ppid(pid);
    const char* proc_ram   = get_proc_mem_usage(pid);
    const char* proc_cpu   = get_proc_cpu_usage(pid);

    mvwprintw(menu_win, y, 2, "%-10s%-30s%-20s%-10s%-20s%-10s", pid, proc_name, proc_state, proc_ppid, proc_ram,
              proc_cpu);
}

void print_menu(WINDOW* menu_win, int curr_choice, char* choices[], int n_choices)
{
    int x = 2;
    int y = 4;

    werase(menu_win);
    box(menu_win, 0, 0);

    mvwprintw(menu_win, 0, x, "Processes");

    mvwprintw(menu_win, 2, x, "%-10s%-30s%-20s%-10s%-20s%-10s", "PID", "Process Name", "Status", "PPID", "RAM",
              "CPU %");

    for (int i = 0; i < n_choices; i++)
    {
        if (i == curr_choice)
        {
            wattron(menu_win, A_REVERSE);
            print_item(menu_win, choices[i], y);
            y++;
            wattroff(menu_win, A_REVERSE);
        }
        else
        {
            print_item(menu_win, choices[i], y);
            y++;
        }
    }

    wrefresh(menu_win);
}

void print_progress_bar(WINDOW* sys_win, float percentage, int y, char* label[])
{
    int filled_length = (int)(percentage * BAR_WIDTH / 100);
    int empty_length  = BAR_WIDTH - filled_length;

    mvwprintw(sys_win, y, 2, "[");

    for (int i = 1; i < filled_length + 1; i++)
    {
        mvwprintw(sys_win, y, 2 + i, "|");
    }

    for (int i = filled_length; i < BAR_WIDTH + 1; i++)
    {
        mvwprintw(sys_win, y, 2 + i, " ");
    }

    mvwprintw(sys_win, y, BAR_WIDTH + 3, "]");

    mvwprintw(sys_win, y, BAR_WIDTH + 4, "\t%s", label);
}

void print_status_menu(WINDOW* sys_win)
{
    werase(sys_win);

    box(sys_win, 0, 0);

    mvwprintw(sys_win, 0, 2, "System Information");

    int n_cpu = get_no_cpus();

    float cpu_load = get_cpu_load();
    float cpux_load[n_cpu];
    float mem_used = get_mem_usage();

    for (int i = 0; i < n_cpu; i++)
    {
        cpux_load[i] = get_cpux_load(i);
    }

    print_progress_bar(sys_win, cpu_load, 2, "CPU");
    print_progress_bar(sys_win, cpux_load[0], 3, "CPU0");
    print_progress_bar(sys_win, cpux_load[1], 4, "CPU1");
    print_progress_bar(sys_win, cpux_load[2], 5, "CPU2");
    print_progress_bar(sys_win, cpux_load[3], 6, "CPU3");
    print_progress_bar(sys_win, mem_used, 7, "Memory");

    wrefresh(sys_win);
}
