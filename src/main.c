#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_proc_info.h"
#include "print_menu.h"

int main(int argc, char* argv[])
{
    initscr();
    keypad(stdscr, TRUE);
    noecho();

    curs_set(0);

    int startx    = 0;
    int starty    = 0;
    int highlight = 0;

    char** pids      = NULL;
    int  pid_count = 0;

    pids = get_all_procs(&pids, &pid_count);
    if (pids == NULL)
    {
        perror("get_all_procs status");
        return 1;
    }

    WINDOW* menu_win = newwin(LINES - 2, COLS - 2, startx, starty);
    box(menu_win, 0, 0);
    refresh();

    print_menu(menu_win, highlight, pids, pid_count);
    int choice = 0;

    keypad(menu_win, TRUE);

    while (1)
    {
        //pid_count = 0;
        pids = get_all_procs(&pids, &pid_count);
        refresh();
        int input = wgetch(menu_win);

        switch (input)
        {
        case KEY_UP:
            if (highlight == 0)
                highlight = pid_count - 1;
            else
                highlight--;
            break;
        case KEY_DOWN:
            if (highlight == pid_count - 1)
                highlight = 0;
            else
                highlight++;
            break;
        case 10:
            choice = highlight;
            break;
        default:
            break;
        }
        
        print_menu(menu_win, highlight, pids, pid_count);

        if (input == 'q')
            break;
    }

    endwin();

    free(pids);

    return 0;
}
