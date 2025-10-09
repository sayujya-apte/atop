#include "print_menu.h"
#include "get_proc_info.h"
#include <ncurses.h>

void print_item(WINDOW* menu_win, char* pid, int y)
{
    int x = 2;
    mvwprintw(menu_win, y, x, "%-10s%-30s", pid, get_proc_name(pid));
//    mvwprintw(menu_win, y, x+10, "%s", get_proc_name(pid));
}

void print_menu(WINDOW* menu_win, int curr_choice, char* choices[], int n_choices)
{
    int x = 2;
    int y = 2;
    
    werase(menu_win);
    box(menu_win, 0, 0);
    mvwprintw(menu_win, 1, x, "%-10s%-30s", "PID", "Process Name");

    for (int i = 0; i < n_choices; i++)
    {
        //printf("Printing choice : %s\n", choices[i]);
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
