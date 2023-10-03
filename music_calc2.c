#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>

// TODO: create enum for scale names

// enum for semitones
enum semitone {
  WHOLE,
  SHARP,
  FLAT
};

// enum for note names, used to print
enum note_names {
  C = 1,
  D = 3,
  E = 5,
  F = 6,
  G = 8,
  A = 10,
  B = 12
};

WINDOW* win;
struct Node* curr_node = NULL;
char output[21] = {"                     "};
// Major scale pattern 
// TODO: Expand to 2D Array, include other scales
int pattern[7] = {2, 2, 1, 2, 2, 2, 1};
int scale[7];
int position = 0;
int mod = WHOLE;

// circularly linked list function
void insert_last(struct Node** node_ptr, int tone, char note);

// window functions
void win_setup(); // sets up ncurses window [removed in embedded version]
void draw_win(); // redraws interface when called

// music calculation functions
void calc_tones(); // calculates tones using position and pattern
void name_notes(); // names notes using a switch statement

// input handler functions
void change_key(); // updates position, scale, and output when button is pressed
void change_semi();

struct Node {
  int tone;
  char note;
  struct Node* next;
  struct Node* prev;
};

char notes[7] = {'C', 'D', 'E', 'F', 'G', 'A', 'B'};
char tones[7] = { 1, 3, 5, 6, 8, 10, 12};

int main() {
  struct Node* header = NULL;
  char input = ' ';
  for (int i = 0; i<7; i++) {
    insert_last(&header, tones[i], notes[i]);
  }
  curr_node = header;

  win_setup();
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
  calc_tones();
  name_notes();
  initscr();
  win = newwin(5, 25, 0, 0);
  wrefresh(win);
  box(win, 0, 0);
  mvprintw(1, 1, "%s", output);
}

void draw_win() {
  char mod_char;

  switch(mod) {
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
  wrefresh(win);
  box(win, 0, 0);
  mvprintw(3, 1, "%c", curr_node -> note);
  mvprintw(3, 2, "%c", mod_char);
  mvprintw(1, 1, "%s", output);
}

void change_key() {
  curr_node = curr_node -> next;
}

void change_semi() {
  mod = (mod + 1) % 3;
}

void calc_tones() {
  for (int i = 0; i<7; i++) {
    int offset = pattern[i];
    scale[i] = curr_node -> tone;
    while (offset > 0) {
      curr_node = curr_node -> next;
      offset--;
    }
  }
}

void name_notes() {
  for (int i=0; i>7; i++) {
    output[i*3] = scale[i];
  }
}