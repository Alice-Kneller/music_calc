#ifndef WIN_H
#define WIN_H

#include <ncurses.h>

// ncurses window
WINDOW* win;

void win_setup();
void draw_win();
void draw_scale();

#endif