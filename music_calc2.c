#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>
#include <math.h>

// enum for semitones
enum semitone {
  WHOLE,
  SHARP,
  FLAT
};

// ncurses window
WINDOW* win;

// scale members
int pattern[5][7] = {
  {2, 2, 1, 2, 2, 2, 1},
  {2, 1, 2, 2, 1, 2, 2},
  {2, 1, 2, 2, 1, 3, 1},
  {2, 1, 2, 2, 2, 2, 1},
  {2, 2, 1, 2, 2, 1, 2},
};

char scale_names[5][12] = {
  {"MAJOR      \0"},
  {"NAT MIN    \0"},
  {"HAR MIN    \0"},
  {"MEL MIN ASC\0"},
  {"MEL MIN DSC\0"},
};

int scale_asc[5] = { 1, 1, 1, 1, 0};

// note members
  // note characters
char notes[7] = {'C', 'D', 'E', 'F', 'G', 'A', 'B'};
  // note tones
int note_tones[7] = { 1, 3, 5, 6, 8, 10, 12};

// tones
int tones[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };


//booleans
int scale_change = 0;

// Array to hold tone values of scale
int scale[7];

// whole/sharp/flat
int mod = WHOLE;

// Header nodes for linked lists
  // Doubly linked lists
struct Node* note_header = NULL;
struct Node* tone_header = NULL;
  // Singly linked lists
struct Scale* scale_header = NULL;

// Current nodes for linked lists
  // Doubly linked lists
struct Node* curr_note_node = NULL;
struct Node* curr_tone_node = NULL;
  // Singly linked lists
struct Scale* curr_scale_node = NULL;

// circularly linked list functions
  // Create linked lists for tones, notes, and scale structs
void create_lists();
  // Used for tone and note lists
void dbl_insert_last(struct Node** node_ptr, int tone, char note);
  // Used for scale list
void sng_insert_last(struct Scale** scale_ptr, char* name, int* pattern, int ascend);

// window functions
  // sets up ncurses window [removed in embedded version]
void win_setup(); 
  // redraws interface when called
void draw_win(); 

// input handler functions
  // updates the current key 
void change_key(); 
  // changes semitone value (0, 1, 2), corresponding to (whole, sharp, flat)
void change_semi();
  // changes which scale is currently being used
void change_scale();

// music calculation functions
  // calculates tones in the scale
void calc_scale();
  // writes note names to screen
void name_notes();
  // calculates distance between two tones
int calc_tone_dist(int curr_tone, int target_tone);


// Node used for both notes and tones (tones do not have a character)
struct Node {
  int tone;
  int note;
  struct Node* next;
  struct Node* prev;
  int aligned;
};

// Node used for scale entries
struct Scale{
  char* name;
  int* pattern;
  int ascend;
  struct Scale* next;
};

int main() {
  // create lists, set up window, name notes
  create_lists();
  win_setup();
  calc_scale();
  name_notes();
  
  while(1) {
    refresh();
    int input = wgetch(win);
    switch(input) {
      case 'z':
        change_key();
        scale_change = 1;
        break;
      case 'x':
        change_semi();
        scale_change = 1;
        break;
      case 'c':
        change_scale();
        scale_change = 1;
        break;
      case KEY_LEFT:
        break;
      case KEY_RIGHT:
        break;
      case KEY_UP:
        break;
      case KEY_DOWN:
        break;
      default:
        break;
    }
    if (scale_change) {
      draw_win();
      scale_change = 0;
    } 
  }
}

void create_lists() {
  // Creating note list (doubly linked)
  for (int i = 0; i<7; i++) {
    dbl_insert_last(&note_header, note_tones[i], notes[i]);
  }
  curr_note_node = note_header;

  // Creating tone list (doubly linked)
  for (int i = 0; i<12; i++) {
    dbl_insert_last(&tone_header, tones[i], 0);
  }
  curr_tone_node = tone_header;

  // Creating scale list (singly linked)
  for (int i = 0; i<5; i++) {
    sng_insert_last(&scale_header, scale_names[i], pattern[i], scale_asc[i]);
  }
  curr_scale_node = scale_header;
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
  }
}

void sng_insert_last(struct Scale** scale_ptr, char* name, int* pattern, int ascend) {
  struct Scale* new_scale_ptr = malloc(sizeof(struct Scale));
  
  new_scale_ptr->name = name;
  new_scale_ptr->pattern = pattern;
  new_scale_ptr->ascend = ascend;
  new_scale_ptr->next = new_scale_ptr;

  if (*scale_ptr == NULL) {
    *scale_ptr = new_scale_ptr;
    return;
  } else {
    struct Scale* last_node = *scale_ptr;
    while(last_node->next != *scale_ptr) {
      last_node = last_node->next;
    }
    last_node->next = new_scale_ptr;
    new_scale_ptr->next = (*scale_ptr);
  }
}

void win_setup() { 
  initscr();
  win = newwin(6, 32, 0, 0);
  keypad(win, 1);
  noecho();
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

  mvprintw(4, 1, "%c", curr_note_node->note);
  mvprintw(4, 2, "%c", mod_char);
  mvprintw(4, 20, "%s", curr_scale_node->name);

  box(win, 0, 0);
  
  wrefresh(win);
}

void change_key() {
  curr_note_node = curr_note_node -> next;
}

void change_semi() {
  mod = (mod + 1) % 3;
}

void change_scale() {
  curr_scale_node = curr_scale_node->next;
}


void calc_scale() {
  int dist = calc_tone_dist(curr_tone_node->tone, curr_note_node->tone);
  if (dist > 0) {
    for(dist;dist>0;dist--) {
      curr_tone_node = curr_tone_node-> next;
    }
  } else {
    for(dist;dist<0;dist++) {
      curr_tone_node = curr_tone_node-> prev;
    }
  }

  switch(mod) {
    case 1:
      curr_tone_node = curr_tone_node->next;
      break;
    case 2:
      curr_tone_node = curr_tone_node->prev;
      break;
  }

  int x =1;
  for (int i=0;i<7;++i) {
    scale[i] = curr_tone_node->tone;
    int asc = curr_scale_node->ascend;
    if(asc) {
      for(int j=curr_scale_node->pattern[i];j>0;--j) {
        curr_tone_node = curr_tone_node->next;
      }
    } else {
      for(int j=curr_scale_node->pattern[i];j>0;--j) {
        curr_tone_node = curr_tone_node->prev;
      }
    }
  }
}

int calc_tone_dist(int curr_tone, int target_tone) {
    float a = (target_tone - curr_tone+12) / 12.0;
    float b = ((target_tone - curr_tone) + 11) / 12.0;
    float dist = (a - floor(0.5+b)) * 12.0;
    dist = roundf(dist);
    return (int)dist;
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
      dist = calc_tone_dist(curr_tone, scale_tone);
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
      if (curr_scale_node->ascend) {
        curr_note_node = curr_note_node->next;
      } else {
        curr_note_node = curr_note_node->prev;
      }
  }
}