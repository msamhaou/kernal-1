#include <window.h>
#include <utils.h>

window_t windows[MAX_WINDOWS];
int selected_window = 0;

void render_window(window_t * window){
    for(int x = 0; x < VGA_HEIGHT;x++){
        for (int y = 0; y < VGA_WIDTH; y++){
            put_char(window->buffer[(y * VGA_WIDTH) + x], x, y);
        }
    } 
}

 void init_windows(window_t * windows){
    for (int i = 0; i < MAX_WINDOWS; i++){
        windows[i].x = 0;
        windows[i].y = 0;
        memset(windows[i].buffer, 0, sizeof(windows[i].buffer));
    }

    windows[0].color = WINDOW_ONE_DEFAULT_COLOR;
    windows[1].color = WINDOW_TWO_DEFAULT_COLOR;
    windows[2].color = WINDOW_THREE_DEFAULT_COLOR;
}


void clear_window(window_t * window){
    for(int x = 0; x < VGA_WIDTH;x++){
        for (int y = 0; y < VGA_HEIGHT; y++){
            put_char(' ', x, y);
        }
    } 
}