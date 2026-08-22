#include <vga.h>
#include <utils.h>
void put_string(char * str){
	
	int i = 0;
	while (*str){
		put_char(*str, cursor % VGA_WIDTH, cursor / VGA_WIDTH );
		str++;
		cursor++;
	}
}


void * memset(void * s, int c, unsigned int n){
	unsigned int i = 0;
	char * byte = s;
	while(i < n)
		*(byte + i++) = c;
	return s;
}