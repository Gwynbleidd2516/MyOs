#ifndef GDT
#define GDT

#include <stdint.h>

struct gdt_entry
{
    unsigned short limit_low;
    unsigned short base_low;
    uint8_t base_middle;
    struct Access
    {
        uint8_t accessed : 1;
        uint8_t rw : 1;
        uint8_t direction : 1;
        uint8_t executable : 1;
        uint8_t type : 1;
        uint8_t dpl : 2;
        uint8_t present : 1;
    } __attribute__((packed));
    struct Access access;
    struct Granularity
    {
        uint8_t limit_high : 4;
        uint8_t avl : 1;
        uint8_t l : 1;
        uint8_t db : 1;
        uint8_t g : 1;
    };
    struct Granularity granularity;
    uint8_t base_high;
}
__attribute__((packed));

struct gdt_ptr
{
    unsigned short limit;
    unsigned int base;
} __attribute__((packed));

extern struct gdt_entry gdt[3];
extern struct gdt_ptr gp;

void create_global_descriptor(int i, uint32_t base, uint32_t limit,
                                          struct Access access, struct Granularity gran);
                                          
void gdt_install();

extern void gdt_flush();

#endif