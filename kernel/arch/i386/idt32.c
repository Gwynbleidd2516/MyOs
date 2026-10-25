#include <kernel/idt32.h>
#include <string.h>
#include "isr.h"
#include <stdlib.h>

void set_idt32_offset(struct InterruptDescriptor32 *id32, uint32_t offset, uint16_t selector)
{
    id32->offset_low = (uint16_t)(offset & 0xFFFF);
    id32->offset_high = (uint16_t)((offset >> 16) & 0xFFFF);
    id32->selector = selector * 0x8;
}

void idt32_set_entries()
{
    void set_entry(int index, uint32_t offset)
    {
        set_idt32_offset(&idt[index], offset, 1);
        idt[index].gateType = 0xE;
        idt[index].dpl = 0;
        idt[index].p = 1;
    }

    set_entry(0, (uint32_t)__div_error);
    set_entry(2, (uint32_t)__nmi);
}

void idt32_install()
{
    idt_ptr.size = sizeof(idt) - 1;
    idt_ptr.offset = (uint32_t)&idt;

    memset(idt, 0x0, sizeof(idt));

    idt32_set_entries();

    __asm__ volatile("lidt %0" : : "m"(idt_ptr));
}