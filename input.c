#include "music_calc.h"

extern State state;

void change_key() {
  state.curr.note = state.curr.note->next;
  while(state.curr.tone->tone != state.curr.note->tone){
    state.curr.tone = state.curr.tone->next;
  }
  Note note = (*state.curr.note);
}

void change_semi() {
  state.mod = (state.mod + 1) % 3;
}

void change_scale() {
  curr_nodes.scale = state.curr.scale->next;
}

void change_mode() {
  state.mode = (state.mode + 1) % 2;
}
