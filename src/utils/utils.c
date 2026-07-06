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


void * memmove (void *dest, const void *src, unsigned int len)
{
  unsigned char *d = dest;
  const unsigned char *s = src;
  if (d < s)
    while (len--)
      *d++ = *s++;
  else
    {
      const unsigned char *lasts = s + (len-1);
      unsigned char *lastd = d + (len-1);
      while (len--)
        *lastd-- = *lasts--;
    }
  return dest;
}

void * memset(void * s, int c, unsigned int n){
	unsigned char val = (unsigned char)c;
	unsigned char * p = (unsigned char *)s;
	while (n > 0){
		*p = (unsigned char)c;
		p++;
		n--;
	}
	return s;
}
