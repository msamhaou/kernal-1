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

void *memcpy(void * dest, void * src, unsigned int n){

	int i = 0;
	char * d_ptr = (char *)dest;
	char * s_ptr = (char *)src;
	while (i < n){
		*(d_ptr + i) = *(s_ptr + i);
		i++;
	}
	return dest;
}