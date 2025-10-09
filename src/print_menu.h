#ifndef PRINT_MENU_H
#define PRINT_MENU_H

#include <ncurses.h>

void print_item(WINDOW* menu_win, char* pid, int y);
void print_menu(WINDOW* menu_win, int curr_choice, char* choices[], int n_choices);

#endif
