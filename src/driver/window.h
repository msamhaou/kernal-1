#ifndef WINDOW_H
#define WINDOW_H

#include <vga.h>
#define MAX_WINDOWS 3
#define WINDOW_ONE_DEFAULT_COLOR RED
#define WINDOW_TWO_DEFAULT_COLOR MAGENTA
#define WINDOW_THREE_DEFAULT_COLOR GREEN
#define DEFAULT_BG  BLACK

typedef struct{
    int x;
    int y;
    unsigned char buffer[VGA_HEIGHT * VGA_WIDTH];
    unsigned char color;
}window_t; 

extern int selected_window;
extern window_t windows[MAX_WINDOWS];

void render_window(window_t * window);
void init_windows(window_t * windows);
void clear_window(window_t * window);

#endif