#include <keyboard.h>

void print_command();
void switch_window_command();
void enter_pressed();
void cntl_handle();

#define NUMLOCK_PRESSED 0x45
#define LEFT_SHIFT_PRESSED 0x2A
#define LEFT_CNTL_PRESSED 0x1D
#define CAPS_LOCK_PRESSED 0x3A
#define PAGE_UP_PRESSED 0xE0
#define PAGE_DOWN_PRESSED 

// void do_nothing(void){return;}

// typedef void (*key_handler_t )(void);
// void key_handler_init(){
// 	key_handler_t key_routine_table[0x52];
// 	for (int i = 0; i < 0x52; i++){
// 		key_routine_table[i] = do_nothing;
// 	}
// }

void extended_handler(unsigned char scan_code){
	put_string("extended\n");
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
	
	if (extended)
		extended_handler(scan_code);
	
	if (scan_code < 0x58 &&  low_case != 0){
		if (scan_code == 0x1C)
		{
			x = 0;
			y++;
		}else{
			put_char(low_case[scan_code], x++, y);
			if (x > VGA_WIDTH){
				y++;
				x= 0;
			}
			cursor++;
		}
	}
	extended= 0;
	
}