#include "print_menu.h"

void print_menu(WINDOW* menu_win, int curr_choice, const char* choices[], int n_choices)
{
    int x = 2;
    int y = 2;

    mvwprintw(menu_win, 1, x, "PID");

    for (int i = 0; i < n_choices; i++)
    {
        if (i == curr_choice)
        {
            wattron(menu_win, A_REVERSE);
            mvwprintw(menu_win, y, x, choices[i]);
            y++;
            wattroff(menu_win, A_REVERSE);
        }
        else
        {
            mvwprintw(menu_win, y, x, choices[i]);
            y++;
        }
    }

    wrefresh(menu_win);
}
