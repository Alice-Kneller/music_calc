#ifndef MUSIC_CALC_H
#define MUSIC_CALC_H
#include <ncurses.h>

typedef struct Note Note;
typedef struct Scale Scale;
typedef struct Tone Tone;
typedef union Current Current;

typedef union State {
  int scale_change;
  int mod_change;
  int key_change;
  int mod;
  int mode;
  int* scale;
  union Current {
    Tone* tone;
    Note* note;v 
    Scale* scale;
  } curr;
} State;

extern Note notes[7];
extern Tone tones[12];
extern Scale scales[5];


// Array to hold strings of scale output
char scale_notes[7][4];

// declaring State union to track program state;
State state;

// union holding node pointers for the different lists
Current curr_nodes;

// Window pointer
extern WINDOW* win;

// enum for modes
enum modes {
  SCALE,
  CHORDS
};

// enum for semitones
enum semitone {
  WHOLE,
  SHARP,
  FLAT
};

// window functions
  // sets up ncurses window [removed in embedded version]
void win_setup(); 
  // redraws interface when called
void draw_win(); 
  // Clears note strings after printing
void clear_notes();

extern void change_scale();
extern void change_key();
extern void change_semi();
extern void change_mode();

// music calculation functions
  // calculates tones in the scale
void calc_scale();
  // writes note names to screen
void name_notes();
  // calculates distance between two tones
int calc_tone_dist(int curr_tone, int target_tone);
#endif