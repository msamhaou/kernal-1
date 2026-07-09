#include <keyboard.h>

static inline char get_arrow(unsigned char s){
	return  (s == ARROW_UP) | (s== ARROW_DOWN) * 2 | (s == ARROW_LEFT) * 3 | (s == ARROW_RIGHT) * 4;
}


void arrow_up(){
	int diff = cursor - VGA_WIDTH;
	unsigned char is_positive = diff > 0;
	cursor -= (is_positive) * (VGA_WIDTH + 1);
}

void shift_window(unsigned short * buffer){
	
	unsigned char color = set_color(WHITE, BLACK);
    char c = ' ';
	unsigned short last_line = VGA_WIDTH * (VGA_HEIGHT - 1); 
	memmove(buffer, buffer + (VGA_WIDTH), sizeof(unsigned short) * last_line);
	memset(buffer + last_line, (c | color << 8), VGA_WIDTH);
	cursor = last_line;
}

void arrow_down(){
	volatile unsigned short * vga = (unsigned short *)VGA_MEMORY;
	int next_cursor = cursor + VGA_WIDTH;
	unsigned char is_less = next_cursor < 2000;
	cursor+= (is_less) * (VGA_WIDTH - 1);
	if (!is_less){

		shift_window(vga);
		cursor = VGA_WIDTH * (VGA_HEIGHT - 2);
	}
}

void arrow_right(){

}

void arrow_left(){

}

void do_nothing(){
	return;
}

void	print_hex(unsigned int num) {
	char	hex_chars[] = "0123456789ABCDEF";
	char	buffer[11] = "0x00000000";

	for (int i = 9; i >= 2; i--) {
	buffer[i] = hex_chars[num & 0xF];
	num >>= 4;
	}

	put_string((unsigned char *)buffer);
}

void keyboard_scan(){
	unsigned char scan_code = inb(0x60);

	if (scan_code == 0xE0)
		return;
	char arrow = get_arrow(scan_code);
	void (* arrow_function[])() = {do_nothing, arrow_up, arrow_down, arrow_left, arrow_right};
	arrow_function[arrow]();
	if (arrow || scan_code > 87)
		return;
	if (scan_code == 28){
		handle_cmd();
	}
	unsigned char ascii = low_case[scan_code];
	if (ascii)
	{
		put_char(low_case[scan_code], cursor % VGA_WIDTH, cursor / VGA_WIDTH); 
		cursor++;
		
		if (cursor> 2000){
			shift_window((volatile unsigned short *)VGA_MEMORY);

			unsigned short last_line = VGA_WIDTH * (VGA_HEIGHT - 1); 
			cursor = last_line;
	   }
	}


}
