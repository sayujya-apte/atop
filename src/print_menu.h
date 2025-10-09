#ifndef PRINT_MENU_H
#define PRINT_MENU_H

#include <ncurses.h>

#define BAR_WIDTH 50

void print_item(WINDOW* menu_win, char* pid, int y);
void print_menu(WINDOW* menu_win, int curr_choice, char* choices[], int n_choices);

void print_progress_bar(WINDOW* sys_win, float percentage, int y, char* label[]);
void print_status_menu(WINDOW* sys_win);

#endif
