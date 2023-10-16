#ifndef MC_DATA_H
#define MC_DATA_H
#include "music_calc.h"

typedef struct Note Note;
typedef struct Tone Tone;
typedef struct Scale Scale;

void setup_lists();

struct Note {
  int tone;
  int note;
  struct Note* prev;
  struct Note* next;
  int aligned;
};

struct Tone {
  int tone;
  struct Tone* prev;
  struct Tone* next;
};

// Node used for scale entries
struct Scale{
  char name[12];
  int pattern[7];
  int ascend;
  struct Scale* next;
};

Note notes[7];
Tone tones[12];
Scale scales[5];
#endif