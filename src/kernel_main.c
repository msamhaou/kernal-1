#include <vga.h>
#include <utils.h>
#include <pic.h>
#include <idt.h>
#include <window.h>
#include <gdt.h>

static void clear_screen(void) {
    volatile unsigned short *vga = (unsigned short *)VGA_MEMORY;
    for (unsigned int y = 0; y < VGA_HEIGHT; y++) {
		for (unsigned int x = 0; x < VGA_WIDTH; x++) {
			const unsigned int index = y * VGA_WIDTH + x;
            unsigned char color = set_color(DEFAULT_BG, BLACK);
            char c = ' ';
			vga[index] = c | color << 8;
		}
	}
}


int main(void) {
	init_gdt();
    clear_screen();
	pic_remap();
	idt_init();
	init_windows(windows);
	put_string("42");
	return 0;
}
