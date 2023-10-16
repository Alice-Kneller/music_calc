#include "music_calc.h"

int main() {
  // create lists, set up window, name notes
  State calc_state;
  state.curr.note = &notes[0];
  state.curr.tone = &tones[0];
  state.curr.scale = &scales[0];
  win_setup();
  calc_scale();
  name_notes();
  while(1) { 
    refresh();
    int input = wgetch(win);
    switch(input) {
      case 'z':
        change_key();
        calc_state.scale_change = 1;
        break;
      case 'x':
        change_semi();
        calc_state.scale_change = 1;
        break;
      case 'c':
        change_scale();
        calc_state.scale_change = 1;
        break;
      case KEY_LEFT:
        change_mode(KEY_LEFT);
        break;
      case KEY_RIGHT:
        change_mode(KEY_RIGHT);
        break;
      case KEY_UP:
        break;
      case KEY_DOWN:
        break;
      default:
        break;
    }
    if (calc_state.scale_change) {
      draw_win();
      calc_state.scale_change = 0;
    } 
  }
}
