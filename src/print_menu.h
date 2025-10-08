#ifndef PRINT_MENU_H
#define PRINT_MENU_H

#include <ncurses.h>

void print_menu(WINDOW* menu_win, int curr_choice, const char* choices[], int n_choices);

void print_test(int* choices[], int n_choices);

#endif
