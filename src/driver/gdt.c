#include "gdt.h"
#include <utils.h>

extern void reload_cs();
struct gdt_entry_t	gdt[5];
struct gdt_ptr_t	gdt_ptr;

void init_gdt(){
	gdt[0] = setGdtEntry(0, 0, 0, 0); 
	gdt[1] = setGdtEntry(0xFFFFF, 0, 0x9A, 0xC);// k cs
	gdt[2] = setGdtEntry(0xFFFFF, 0, 0x92, 0xC);// k ds
	gdt[3] = setGdtEntry(0xFFFFF, 0, 0xFA, 0xC);// u cs
	gdt[4] = setGdtEntry(0xFFFFF, 0, 0xF2, 0xC);// u ds
	unsigned int gdt_physical_memo = GDT_PHYS_ADDR;
	memcpy((void *)gdt_physical_memo, gdt, sizeof(gdt));

	gdt_ptr.limit = (sizeof(struct gdt_entry_t) * 5) - 1;
	gdt_ptr.base = GDT_PHYS_ADDR;

	__asm__("lgdt %0" : : "m"(gdt_ptr));
	reload_cs();
	return;
}

struct gdt_entry_t setGdtEntry(unsigned int limit,\
	unsigned int base,\
	unsigned char access,\
	unsigned char flags
)
{
	struct gdt_entry_t entry = {
		.limit = (limit & 0xFFFF),
		.base_low = (base & 0xFFFF),
		.base_middle = (base >> 16) & 0xFF,
		.access = access,
		.flags = ((flags & 0x0F) << 4) | ((limit >> 16) & 0x0F),
		.base_high = (base >> 24) & 0xFF
	};

	return entry;
}