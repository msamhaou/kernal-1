#include <keyboard.h>


void print_command();
void switch_window_command();
void enter_pressed();
void cntl_handle();

// int selected_color = WINDOW_ONE_DEFAULT_COLOR;
// int selected_window = 0;


// void do_nothing(void){return;}

// typedef void (*key_handler_t )(void);
// void key_handler_init(){
// 	key_handler_t key_routine_table[0x52];
// 	for (int i = 0; i < 0x52; i++){
// 		key_routine_table[i] = do_nothing;
// 	}
// }

void extended_handler(unsigned char scan_code){
	switch (scan_code)
	{
	case PAGE_UP_PRESSED:
		selected_window = (MAX_WINDOWS + (--selected_window)) % MAX_WINDOWS;
		clear_window(&windows[selected_window]);
		render_window(&windows[selected_window]);
		break;
	case PAGE_DOWN_PRESSED:
		selected_window = ++selected_window % MAX_WINDOWS;
		clear_window(&windows[selected_window]);
		render_window(&windows[selected_window]);
		break;
	default :
		break;
	}
}
static void	print_hex(unsigned int num) {
	char	hex_chars[] = "0123456789ABCDEF";
	char	buffer[11] = "0x00000000";

	for (int i = 9; i >= 2; i--) {
	buffer[i] = hex_chars[num & 0xF];
	num >>= 4;
	}

	put_string(buffer);
}

int extended = 0;
void keyboard_scan(){
	char cntl = 0;
	char shift = 0;
	char numpad_lock = 0;

	unsigned char scan_code = inb(0x60);
	
	if (scan_code == 0xE0) {
        extended = 1;
        return;
    }

	// print_hex(scan_code);
	cntl = (scan_code ==  LEFT_CNTL_PRESSED);
	if (scan_code == LEFT_SHIFT_PRESSED)
		shift = !shift;
	if (scan_code == NUMLOCK_PRESSED)
		numpad_lock != numpad_lock;
	
	if (extended){
		extended_handler(scan_code);
		extended = 0;
		return;
	}
	
	if (scan_code < 0x58 &&  low_case != 0){
		window_t * current_window = &windows[selected_window];
		if (scan_code == 0x1C)
		{
			current_window->x = 0;
			current_window->y++;
		}else{
			current_window->buffer[(current_window->y * VGA_WIDTH) + current_window->x] = low_case[scan_code];
			put_char(low_case[scan_code], current_window->x++, current_window->y);
			if (current_window->x > VGA_WIDTH){
				current_window->y++;
				current_window->x= 0;
			}
			cursor++;
		}
	}
}