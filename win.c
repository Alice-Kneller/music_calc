#include "win.h"
#include "music_calc.h"

void win_setup(WINDOW* win) { 
  initscr();
  win = newwin(6, 32, 0, 0);
  keypad(win, 1);
  noecho();
  draw_win();
}

void draw_win() {
  calc_scale();
  name_notes();
  box(win, 0, 0);
  wrefresh(win);
  clear_notes();
}

void draw_scale(int* mod, int* scale_notes) {
  char mod_char;
  switch (*mod) {
    case 0:
      mod_char = ' ';
      break;
    case 1:
      mod_char = '#';
      break;
    case 2:
      mod_char = 'b';
      break;
  }
  for (int i = 0; i < 7; ++i) {
    mvprintw(1, i*4+1, "%c ", scale_notes[i]);
  }
  mvprintw(4, 1, "%c", state.curr.note->note);
  mvprintw(4, 2, "%c", mod_char);
  mvprintw(4, 4, "%s", state.curr.scale->name);

}