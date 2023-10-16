#include <stdlib.h>
#include "mcdata.h"

Note notes[7] = {
    {0x1, 'C', &notes[6], &notes[1], 0},
    {0x3, 'D', &notes[0], &notes[2], 0},
    {0x5, 'E', &notes[1], &notes[3], 0},
    {0x6, 'F', &notes[2], &notes[4], 0},
    {0x8, 'G', &notes[3], &notes[5], 0},
    {0xA, 'A', &notes[4], &notes[6], 0},
    {0xC, 'B', &notes[5], &notes[0], 0}
};

Scale scales[5] = {
    {{"MAJOR      \0"}, {2, 2, 1, 2, 2, 2, 1}, 1, &scales[1]},
    {{"NAT MIN    \0"}, {2, 1, 2, 2, 1, 2, 2}, 1, &scales[2]},
    {{"HAR MIN    \0"}, {2, 1, 2, 2, 1, 3, 1}, 1, &scales[3]},
    {{"MEL MIN ASC\0"}, {2, 1, 2, 2, 2, 2, 1}, 1, &scales[4]},
    {{"MEL MIN DSC\0"}, {2, 2, 1, 2, 2, 1, 2}, 0, &scales[0]}
};

Tone tones[12] = {
    {0x1, &tones[11], &tones[0]},
    {0x2, &tones[1],  &tones[2]},
    {0x3, &tones[2],  &tones[3]},
    {0x4, &tones[3],  &tones[4]},
    {0x5, &tones[4],  &tones[5]},
    {0x6, &tones[5],  &tones[6]},
    {0x7, &tones[6],  &tones[7]},
    {0x8, &tones[7],  &tones[8]},
    {0x9, &tones[7],  &tones[8]},
    {0xA, &tones[8],  &tones[9]},
    {0xB, &tones[9],  &tones[10]},
    {0xC, &tones[11],  &tones[0]},
};


// void dbl_insert_last(Node** list_ptr, Node* node_ptr) {
//   if (*list_ptr == NULL) {
//     *list_ptr = node_ptr;
//     node_ptr -> next = node_ptr;
//     node_ptr -> prev = node_ptr;
//     return;
//   } else {
//     node_ptr->next = *list_ptr;
//     node_ptr->prev = (*list_ptr)->prev;
//     (*list_ptr)->prev = node_ptr;
//     node_ptr->prev->next = node_ptr;
//   }
// }

// void sng_insert_last(Scale** list_ptr, Scale* node_ptr) {
//   static Scale* last_node = NULL;
//   if ((*list_ptr) == NULL) {
//     *list_ptr = node_ptr;
//     (*list_ptr)->next = node_ptr;
//   } else {
//     last_node->next = node_ptr;
//     node_ptr->next = *list_ptr;
//   }
//   last_node = node_ptr;
// }