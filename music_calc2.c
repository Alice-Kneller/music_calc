#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>

//enum for scale names
enum scales {
  MAJOR,
  MINOR
};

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

// ncurses window
WINDOW* win;
// current node of note list
struct Node* curr_node = NULL; 
char output[21] = {"                     "};
// Major scale pattern 
// TODO: Expand to 2D Array, include other scales
// MAJOR:     W W H W W W H
// NATMIN:    W‑H‑W‑W‑H‑W‑W
// HARMIN:    W‑H‑W‑W‑H‑3Hs‑H
// MELMINASC: W‑H‑W‑W‑W‑W‑H
// MELMINDES: W‑W‑H‑W‑W‑H‑W
int pattern[2][7] = {{2, 2, 1, 2, 2, 2, 1}, {2, 1, 2, 2, 1, 2, 2}};
// Array to hold tone values of scale
int scale[7];
//int position = 0;
int scale_ind = 0;
// whole/sharp/flat
int mod = WHOLE;
// Header node of list
struct Node* header = NULL;

// circularly linked list function
void create_list();
void insert_last(struct Node** node_ptr, int tone, char note);

// window functions
void win_setup(); // sets up ncurses window [removed in embedded version]
void draw_win(); // redraws interface when called

// music calculation functions
void calc_tones(int tone); // calculates tones using and tone parameter and pattern
void name_notes(); // names notes using a switch statement
char get_mod_char(); // returns the appropriate symbol for a note (sharp, flat, space)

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
    insert_last(&header, tones[i], notes[i]);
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
  calc_tones(1); 
  name_notes();
  initscr();
  win = newwin(5, 25, 0, 0);
  draw_win();
}

void draw_win() {
  char mod_char = get_mod_char();
  wrefresh(win);
  box(win, 0, 0);
  mvprintw(3, 1, "%c", curr_node -> note);
  mvprintw(3, 2, "%c", mod_char);
  mvprintw(1, 1, "%s", output);
}

void change_key() {
  curr_node = curr_node -> next;
  calc_tones(curr_node -> tone);
  name_notes();
}

void change_semi() {
  mod = (mod + 1) % 3;
  calc_tones(curr_node -> tone);
  name_notes();
}

void calc_tones(int tone) {
  int inc = 0;
  int inc_tone;
  switch(mod) {
    case SHARP:
      inc++;
      break;
    case FLAT:
      inc--;
      break;
    default:
      break;
  }
  for (int i=0; i<7; i++) {
    inc_tone = tone + inc;
    if (inc_tone > 12) {
      inc_tone = inc_tone % 12;
    }
    scale[i] = inc_tone;
    inc += pattern[scale_ind][i];
  }
}

// void name_notes() {
//   int curr_tone;
//   for (int i=0; i<7; i++) {
//     output[i*3] = curr_node -> note;
//     curr_node = curr_node -> next;
//   }
// }

void name_notes() {
  int curr_tone;
  int prev_tone;
  int tone_diff;
  //char note_str[3] = {"   "};
  for (int i=0; i<7; i++) {
    int str_index = 1;
    curr_tone = curr_node -> tone;
    prev_tone = curr_node -> prev -> tone;
    tone_diff = (prev_tone + scale[i]) - curr_tone;
    //mvprintw(2, i*3+1,)
    //note_str[0] = curr_note;
    output[i*3] = curr_node -> note;
    output[i*3+1] = ' ';
    output[i*3+2] = ' ';

    // if (tone_diff == 0) {
    //   output[i*3+1] = ' ';
    // } else if (tones_diff > 0) {
    //   output[i*3+1] = '#';
    // } else if (tone_diff < 0) {
    //     output[i*3+1] = 'b';
    // }
    //mvprintw(1, i*3+1, "%s", note_str);
    curr_node = curr_node -> next;
  }
}

// void name_notes() {
//   int curr_tone;
//   int curr_note;
//   int tone_diff;
//   //char note_str[3] = {"   "};
//   for (int i=0; i<7; i++) {
//     int str_index = 1;
//     curr_tone = curr_node -> tone;
//     curr_note = curr_node -> note;
//     tone_diff = scale[i] - curr_tone;
//     //note_str[0] = curr_note;
//     output[i*3] = curr_note;
//     output[i*3+1] = ' ';
//     output[i*3+2] = ' ';
//     mvprintw(2, i*3+1, "%2d", tone_diff);
//     while (tone_diff != 0) {
//       if (tone_diff > 0) {
//         output[i*3+str_index] = '#';
//         tone_diff--;
//       } else {
//         output[i*3+str_index] = 'b';
//         tone_diff++;
//       }
//       str_index++;
//     }
//     // if (tone_diff == 0) {
//     //   output[i*3+1] = ' ';
//     // } else if (tone_diff > 0) {
//     //   output[i*3+1] = '#';
//     // } else if (tone_diff < 0) {
//     //     output[i*3+1] = 'b';
//     // }
//     //mvprintw(1, i*3+1, "%s", note_str);
//     curr_node = curr_node -> next;
//   }
// }

// char get_mod_char() {
//   char mod_char;

//   switch(mod) {
//     case WHOLE:
//       mod_char = ' ';
//       break;
//     case SHARP:
//       mod_char = '#';
//       break;
//     case FLAT:
//       mod_char = 'b';
//       break;
//   }

//   return mod_char;
// }
    // curr_tone = scale[i];
    // int tone_diff = curr_node -> tone - curr_tone;
    // if (tone_diff != 0) {
    //   if (tone_diff < 0) {
    //     //output[i*3] = curr_node -> prev -> note;
    //     output[i*3+1] = get_semi();
    //   } else {
    //     //output[i*3] = curr_node -> next -> note;
    //     output[i*3+1] = get_semi();
    //   }
      
    // }