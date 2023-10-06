#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>

// enum for semitones
enum semitone {
  WHOLE,
  SHARP,
  FLAT
};

// ncurses window
WINDOW* win;
char output[21] = {"                     "};
// Major scale pattern 
// TODO: Expand to 2D Array, include other scales
// MAJOR:     W W H W W W H
// NATMIN:    W‑H‑W‑W‑H‑W‑W
// HARMIN:    W‑H‑W‑W‑H‑3Hs‑H
// MELMINASC: W‑H‑W‑W‑W‑W‑H
// MELMINDES: W‑W‑H‑W‑W‑H‑W
int tones[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
int pattern[2][7] = {{2, 2, 1, 2, 2, 2, 1}, {2, 1, 2, 2, 1, 2, 2}};
// Array to hold tone values of scale
int scale[7];
// whole/sharp/flat
int mod = WHOLE;
// Header node of list
struct Node* header = NULL;
// current node of note list
struct Node* curr_node = NULL; 

char notes[7] = {'C', 'D', 'E', 'F', 'G', 'A', 'B'};
int note_tones[7] = { 1, 3, 5, 6, 8, 10, 12};


// circularly linked list function
void create_list();
void insert_last(struct Node** node_ptr, int tone, char note);

// window functions
void win_setup(); // sets up ncurses window [removed in embedded version]
void draw_win(); // redraws interface when called

// input handler functions
void change_key(); // updates position, scale, and output when button is pressed
void change_semi();

// music calculation functions
void calc_scale();
void name_notes();

struct Node {
  int tone;
  char note;
  struct Node* next;
  struct Node* prev;
};

int main() {
  create_list();
  win_setup();
  char input;
  while(1) {
    input = getch();

    switch(input) {
      case 'z':
        change_key();
        break;
      case 'x':
        change_semi();
        break;
      case 'c':
        break;
      default:
        break;
    }
    draw_win();
  }
}

void create_list() {
  for (int i = 0; i<7; i++) {
    insert_last(&header, note_tones[i], notes[i]);
  }
  curr_node = header;
}

void insert_last(struct Node** node_ptr, int tone, char note) {
  struct Node* new_node_ptr = malloc(sizeof(struct Node));
  new_node_ptr -> tone = tone;
  new_node_ptr -> note = note;

  if (*node_ptr == NULL) {
    *node_ptr = new_node_ptr;
    new_node_ptr -> next = new_node_ptr;
    new_node_ptr -> prev = new_node_ptr;
    return;
  } else {
    struct Node* last_node = *node_ptr;
    while (last_node->next != *node_ptr) {
      last_node = last_node->next;
    }
    new_node_ptr -> next = *node_ptr;
    new_node_ptr -> prev = last_node;
    last_node -> next = new_node_ptr;
    (*node_ptr) -> prev = new_node_ptr;
    int x = 1;
  }
}

void win_setup() { 
  initscr();
  noecho();
  win = newwin(6, 25, 0, 0);
  draw_win();
}

void draw_win() {
  calc_scale();
  name_notes();
  char mod_char;

  switch (mod) {
    case WHOLE:
      mod_char = ' ';
      break;
    case SHARP:
      mod_char = '#';
      break;
    case FLAT:
      mod_char = 'b';
      break;
  }
  mvprintw(4, 1, "%c", curr_node -> note);
  mvprintw(4, 2, "%c", mod_char);
  box(win, 0, 0);
  wrefresh(win);
  //mvprintw(1, 1, "%s", output);
}

void change_key() {
  curr_node = curr_node -> next;
}

void change_semi() {
  mod = (mod + 1) % 3;
}

void calc_scale() {
  int tone = curr_node -> tone;
  
  switch(mod) {
    case 1:
      tone++;
      break;
    case 2:
      tone--;
      break;
    default:
      break;
  }
  
  for (int i=0; i<7; i++) {
    scale[i] = tone;
    tone += pattern[0][i];
    if (tone > 12) {
      tone = tone % 12;
    }
  }
};

void name_notes() {
  for (int i=0; i<7; i++) {
    int str_index = 1;
    int curr_tone = curr_node->tone;
    int scale_tone = scale[i];
    int tone_diff =   abs(scale_tone - curr_tone);
    mvprintw(1, i*3+1, " %c  ", curr_node->note);
    mvprintw(2, i*3+1, "%2d", curr_tone);
    mvprintw(3, i*3+1, "%3d", tone_diff);

    while(curr_tone != scale_tone) {
      if (mod != 0) {
        curr_tone %= 12;
      }
      if (curr_tone < scale_tone) {
        mvprintw(1, i*3+2+str_index, "#");
        curr_tone++;
      } else {
        mvprintw(1, i*3+2+str_index, "b");
        curr_tone--;
      }
      str_index++;
    }
    curr_node = curr_node -> next;
  }
}