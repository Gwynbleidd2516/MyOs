#include "kernel/gdt.h"

struct gdt_entry gdt[3];
struct gdt_ptr gp;

void gdt_install()
{
    /* Setup the GDT pointer and limit */
    gp.limit = (sizeof(struct gdt_entry) * 3) - 1;
    gp.base = (unsigned)&gdt;

    // /* Our NULL descriptor */
    // gdt_set_gate(0, 0, 0, 0, 0);
    struct Access access = {0};
    struct Granularity granularity = {0};
    create_global_descriptor(0, 0, 0, access, granularity);

    struct Access code_access = {
        .present = 1,
        .type = 1,
        .executable = 1,
        .rw = 1};

    struct Granularity code_gran = {
        .db = 1,
        .g = 1};

    create_global_descriptor(1, 0, 0xFFFFF, code_access, code_gran);

    struct Access data_access = {
        .present = 1,
        .type = 1,
        .rw = 1};

    struct Granularity data_gran = {
        .db = 1,
        .g = 1};

    create_global_descriptor(2, 0, 0xFFFFF, data_access, data_gran);

    gdt_flush();
}

void create_global_descriptor(int i, uint32_t base, uint32_t limit, struct Access access, struct Granularity gran)
{
    gdt[i].base_low = (base & 0xFFFF);
    gdt[i].base_middle = (base >> 16) & 0xFF;
    gdt[i].base_high = (base >> 24) & 0xFF;

    gdt[i].limit_low = (limit & 0xFFFF);
    gdt[i].granularity = gran;
    gdt[i].granularity.limit_high = (limit >> 16) & 0x0F;

    gdt[i].access = access;
}