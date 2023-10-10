#include <stdio.h>
#include <stdlib.h>
#include <time.h>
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
// MELMINDSC: W‑W‑H‑W‑W‑H‑W

int pattern[5][7] = {
  {2, 2, 1, 2, 2, 2, 1},
  {2, 1, 2, 2, 1, 2, 2},
  {2, 1, 2, 2, 1, 3, 1},
  {2, 1, 2, 2, 2, 2, 1},
  {2, 2, 1, 2, 2, 1, 2}
};

char scale_names[5][12] = {
  {"MAJOR      \0"},
  {"NAT MIN    \0"},
  {"HAR MIN    \0"},
  {"MEL MIN ASC\0"},
  {"MEL MIN DSC\0"},
};

int scale_asc[5] = { 1, 1, 1, 1, 0};

// index 
int patt_index;

// Array to hold tone values of scale
int scale[7];
// whole/sharp/flat
int mod = WHOLE;
// Header nodes for linked lists
struct Node* note_header = NULL;
struct Node* tone_header = NULL;
struct Scale* scale_header = NULL;

// Current nodes for linked lists
struct Node* curr_note_node = NULL;
struct Node* curr_tone_node = NULL;
struct Node* curr_scale_node = NULL;

char notes[7] = {'C', 'D', 'E', 'F', 'G', 'A', 'B'};
int note_tones[7] = { 1, 3, 5, 6, 8, 10, 12};

int tones[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };

// circularly linked list functions
void create_list();
void dbl_insert_last(struct Node** node_ptr, int tone, char note);
void sng_insert_last(struct Scale** scale_ptr, char** name, int** pattern, int ascend);

// window functions
void win_setup(); // sets up ncurses window [removed in embedded version]
void draw_win(); // redraws interface when called

// input handler functions
void change_key(); // updates position, scale, and output when button is pressed
void change_semi();
void change_scale();

// music calculation functions
void calc_scale();
void calc_scale2();
void name_notes();
int calc_dist(int curr_tone, int target_tone);

struct Node {
  int tone;
  char note;
  struct Node* next;
  struct Node* prev;
  int aligned;
};

struct Scale{
  char* name;
  int* pattern;
  int ascend;
  struct Scale* next;
};

int main() {
  create_list();
  win_setup();
  int node_sz = sizeof(struct Node);
  int scale_sz = sizeof(struct Scale);
  clock_t t;
  double elapsed;
  t = clock();
  calc_scale();
  t = clock() - t;
  elapsed = ((double)t)/CLOCKS_PER_SEC;
  mvprintw(2, 3, "%24f time", elapsed);
  t = clock();
  calc_scale2();
  t = clock() - t;
  elapsed = ((double)t)/CLOCKS_PER_SEC;
  mvprintw(3, 3, "%24f time", elapsed); 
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
        change_scale();
        break;
      default:
        break;
    }
    draw_win();
  }
}

void create_list() {
  for (int i = 0; i<7; i++) {
    dbl_insert_last(&note_header, note_tones[i], notes[i]);
  }
  curr_note_node = note_header;

  for (int i = 0; i<12; i++) {
    dbl_insert_last(&tone_header, tones[i], NULL);
  }
  curr_tone_node = tone_header;

  for (int i = 0; i<5; i++) {
    sng_insert_last(&scale_header, scale_names[i][0], pattern[i][0], scale_asc[i]);
  }
}

void dbl_insert_last(struct Node** node_ptr, int tone, char note) {
  struct Node* new_node_ptr = malloc(sizeof(struct Node));
  new_node_ptr -> tone = tone;
  new_node_ptr -> note = note;

  if (*node_ptr == NULL) {
    *node_ptr = new_node_ptr;
    new_node_ptr -> next = new_node_ptr;
    new_node_ptr -> prev = new_node_ptr;
    return;
  } else {
    struct Node* tmp_prev = (*node_ptr)->prev;
    new_node_ptr->next = *node_ptr;
    new_node_ptr->prev = (*node_ptr)->prev;
    (*node_ptr)->prev = new_node_ptr;
    tmp_prev->next = new_node_ptr;
    //struct Node* last_node = *node_ptr;  
    // while (last_node->next != *node_ptr) {
    //   last_node = last_node->next;
    // }
    // new_node_ptr -> next = *node_ptr;
    // new_node_ptr -> prev = last_node;
    // last_node -> next = new_node_ptr;
    // (*node_ptr) -> prev = new_node_ptr;
    // int x = 1;
  }
}

void sng_insert_last(struct Scale** scale_ptr, char** name, int** pattern, int ascend) {
  struct Scale* new_scale_ptr = malloc(sizeof(struct Scale));

  if (*scale_ptr == NULL) {
    *scale_ptr = new_scale_ptr;
    new_scale_ptr->name = name;
    new_scale_ptr->pattern = pattern;
    new_scale_ptr->ascend = ascend;
    new_scale_ptr->next = new_scale_ptr;
    return;
  } else {
    
  }
}

void win_setup() { 
  initscr();
  noecho();
  win = newwin(6, 32, 0, 0);
  draw_win();
}

void draw_win() {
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
  calc_scale();
  name_notes();

  mvprintw(4, 1, "%c", curr_note_node -> note);
  mvprintw(4, 2, "%c", mod_char);
  mvprintw(4, 20, "%s", &scale_names[patt_index][0]);
  box(win, 0, 0);
  wrefresh(win);
}

void change_key() {
  curr_note_node = curr_note_node -> next;
  while(curr_tone_node->tone != curr_note_node->tone) {
    curr_tone_node = curr_tone_node->next;
  }
}

void change_semi() {
  mod = (mod + 1) % 3;
}

void change_scale() {
  patt_index = (patt_index + 1) % 5;
}

void calc_scale() {
  switch(mod) {
    case 1:
      curr_tone_node = curr_tone_node->next;
      break;
    case 2:
      curr_tone_node = curr_tone_node->prev;
      break;
    default:
      break;
  }
  
  for (int i=0; i<7; i++) {
    scale[i] = curr_tone_node -> tone;
    int dist = pattern[patt_index][i];
    for (dist;dist>0;dist--) {
      curr_tone_node = curr_tone_node -> next;
    }
  }
};

void calc_scale2() {
  switch(mod) {
    case 1:
      curr_tone_node = curr_tone_node->next;
      break;
    case 2:
      curr_tone_node = curr_tone_node->prev;
      break;
    default:
      break;
  }

  scale[0] = curr_tone_node->tone;
  
  for (int i=1;i<7;i++) {
    scale[i]=scale[i-1]+pattern[patt_index][i-1];
  }
}

int calc_dist(int curr_tone, int target_tone) {
    float a = (target_tone - curr_tone+12) / 12.0;
    float b = ((target_tone - curr_tone) + 11) / 12.0;
    float dist = (a - floor(0.5+b)) * 12.0;
    dist = roundf(dist);
    return (int) dist;
}

void name_notes() {
  int scale_tone;
  int curr_tone;
  int str_index;
  int dist;
  int x = 1;
  for (int i=0; i<7; i++) {
      mvprintw(1, i*4+1, "%c   ", curr_note_node->note);
      str_index=2;
      scale_tone = scale[i];
      curr_tone = curr_note_node->tone;
      dist = calc_dist(curr_tone, scale_tone);
      while (dist != 0) {
        if (dist<0) {
          mvprintw(1, i*4+str_index, "%c", 'b');
          dist++;
        } else {
          mvprintw(1, i*4+str_index, "%c", '#');
          dist--;
        }
        str_index++;
      }
      curr_note_node = curr_note_node-> next;
  }
}