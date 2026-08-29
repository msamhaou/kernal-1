#ifndef GDT_H
#define GDT_H

#define GDT_PHYS_ADDR 0x800

struct gdt_entry_t
{
    unsigned short limit;
    unsigned short base_low;
    unsigned char base_middle;
    unsigned char access;
    unsigned char flags;
    unsigned char base_high;
}__attribute__((packed));


struct gdt_ptr_t
{
    unsigned short limit;
    unsigned int base;
}__attribute__((packed));

void init_gdt();
struct gdt_entry_t setGdtEntry(unsigned int limit, unsigned int base, unsigned char access, unsigned char flags);

#endif