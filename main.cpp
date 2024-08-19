#include <ncurses.h>

int main(){
    int xMax, yMax;
    initscr();
    curs_set(0); noecho();
    getmaxyx(stdscr, yMax, xMax);

    
}