#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <math.h>

int calc_dist(int curr_tone, int target_tone) {
    float a = (target_tone - curr_tone+12) / 12.0;
    float b = ((target_tone - curr_tone) + 11) / 12.0;
    float dist = (a - floor(0.5+b)) * 12.0;
    dist = roundf(dist);
    return (int) dist;
}

int main() {
    initscr();
    noecho();
    WINDOW* win = newwin(13, 37,0,0);
    
    int res1;
    int res2;
    for (int x=0;x<13;x++) {
        res1 = mvprintw(1, x*3+1, "%3d", x);
        res2 = mvprintw(x+1, 1, "%3d", x);
    }
    
    for (int curr_tone=1;curr_tone<13;curr_tone++) {
        for (int target_tone=1;target_tone<13;target_tone++) {
            int x = curr_tone;
            //int x = target_tone - (curr_tone - target_tone);
            int dist = calc_dist(curr_tone, target_tone);
            mvprintw(target_tone+1, curr_tone*3+1, "%3d", dist);
        }
    }

    wrefresh(win); 
    while(1) {
        getch();
          
    }
    
}