#include <stdio.h>
#include <stdint.h>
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

// Variable to store input
char input;
// Array of tones in scale
int scale[7];
// String printed to interface
char output[21] = {"                     "};
// All tones
int tones[12] = {C, 2, D, 4, E, F, 7, G, 9, A, 11, B};
// Index of notes, used to write currently selected note to interface
int notes_index = 0;
// Notes in order
char notes[7] = {'C', 'D', 'E', 'F', 'G', 'A', 'B'};
// Major scale pattern 
// TODO: Expand to 2D Array, include other scales
int pattern[7] = {2, 2, 1, 2, 2, 2, 1};
// Current position in the tones [changed by button press]
int position = 0;
// Modifier [changed by button press]
int mod = WHOLE;

void win_setup(WINDOW** win_ptr); // sets up ncurses window [removed in embedded version]
void draw_win(WINDOW** win_ptr); // redraws interface when called
void calc_tones(); // calculates tones using position and pattern
void name_notes(); // names notes using a switch statement
void name_note(int tone, char* note);
void change_key(); // updates position, scale, and output when button is pressed
void change_semi(); 

int main() {
  WINDOW* win;
  win_setup(&win);
  while(1) {
    input = getch();
    switch(input) {
      case 'z':
        change_key();
        //name_notes();
        break;
      case 'x':
        change_semi();
        break;
      default:
        break;
    }
    draw_win(&win);
  }
}

void win_setup(WINDOW** win_ptr) {  
  calc_tones();
  //name_notes();
  initscr();
  *win_ptr = newwin(5, 25, 0, 0);
  wrefresh(*win_ptr);
  box(*win_ptr, 0, 0);
  mvprintw(1, 1, "%s", output);
}

void draw_win(WINDOW** win_ptr) {
  char mod_char;
  char note_char;
  switch(mod) {
    case 0:
      mod_char = ' ';
      break;
    case 1:
      if (notes_index != 2 && notes_index != 6) {
        mod_char = '#';
      } else {
        mod_char = ' ';
      }
      break;
    case 2:
      if (notes_index != 0 && notes_index != 3) {
        mod_char = 'b';
      } else {
        mod_char = ' ';
      }
      break;
  }

  wrefresh(*win_ptr);
  box(*win_ptr, 0, 0);
  mvprintw(1, 1, "%d  %d  %d  %d  %d  %d  %d  ", scale[0], scale[1], scale[2], scale[3], scale[4], scale[5], scale[6]);
  mvprintw(3, 1, "%c", notes[notes_index]);
  mvprintw(3, 3, "%c", mod_char);
}

void change_key() {
  position = (position + 1) % 12;
  notes_index = (notes_index + 1) % 7;
  calc_tones();
  //name_notes();
}

void change_semi() {
  mod = (mod + 1) % 3;
  calc_tones();
  //name_notes();
}

void calc_tones() {
  for (int i = 0; i<7; i++) {
    scale[i] = tones[position];
    position = (position + pattern[i]) % 12;
  }
}

void name_note(int tone, char* note) {
  switch(tone) {
    case 1:
      note = 'C';
      break;
    case 3:
      note = 'D';
      break;
    case 5:
      note = 'E';
      break;
    case 6:
      note = 'F';
      break;
    case 8:
      note = 'G';
      break;
    case 10:
      note = 'A';
      break;
    case 12:
      note = 'B';
      break;
  }
}

// void name_notes() {
//   for (int i = 0; i < 7; i++) {
//     switch(scale[i]) {
//       case 1:
//         output[i*3] = 'C';
//         break;
//       // case 2:
//       //   if (mod == 1) {
//       //     output[i*3] = 'C';
//       //     output[i*3+1] = '#';
//       //   } else if (mod == 2) {
//       //     output[i*3]++;
//       //     output[i*3+1] = 'b';
//       //   }
//       //   break;
//       case 3:
//         output[i*3] = 'D';
//         break;
//       // case 4:
//       //   if (mod == 1) {
//       //     output[i*3]--;
//       //     output[i*3+1] = '#';
//       //   } else if (mod == 2) {
//       //     output[i*3]++;
//       //     output[i*3+1] = 'b';
//       //   }
//       //   break;
//       case 5:
//         output[i*3] = 'E';
//         break;
//       case 6:
//         output[i*3] = 'F';
//         break;
//       // case 7:
//       //   if (mod == 1) {
//       //     output[i*3]--;
//       //     output[i*3+1] = '#';
//       //   } else if (mod == 2) {
//       //     output[i*3]++;
//       //     output[i*3+1] = 'b';
//       //   }
//       //   break;
//       case 8:
//         output[i*3] = 'G';
//         break;
//       // case 9:
//       //   if (mod == 1) {
//       //     output[i*3]--;
//       //     output[i*3+1] = '#';
//       //   } else if (mod == 2) {
//       //     output[i*3]++;
//       //     output[i*3+1] = 'b';
//       //   }
//         break;
//       case 10:
//         output[i*3] = 'A';
//         break;
//       // case 11:
//       //   if (mod == 1) {
//       //     output[i*3]--;
//       //     output[i*3+1] = '#';
//       //   } else if (mod == 2) {
//       //     output[i*3]++;
//       //     output[i*3+1] = 'b';
//       //   }
//       //   break;
//       case 12:
//         output[i*3] = 'B';
//         break;
//       default:

//         break;
//     }
//   }
// }