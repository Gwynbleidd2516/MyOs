#include <kernel/idt32.h>
#include <string.h>
#include "isr.h"
#include <stdlib.h>

__attribute__((interrupt, force_align_arg_pointer)) void __temp(struct interrupt_frame *frame)
{
    abort();
}

void set_idt32_offset(struct InterruptDescriptor32 *id32, uint32_t offset, uint16_t selector)
{
    id32->offset_low = (uint16_t)(offset & 0xFFFF);
    id32->offset_high = (uint16_t)((offset >> 16) & 0xFFFF);
    id32->selector = selector * 0x8;
}

void idt32_set_entries()
{
    set_idt32_offset(&idt[0], (uint32_t)__temp, 1);
    idt[0].gateType = 0xE;
    idt[0].dpl = 0;
    idt[0].p = 1;
}

void idt32_install()
{
    idt_ptr.size = sizeof(idt) - 1;
    idt_ptr.offset = (uint32_t)&idt;

    memset(idt, 0x0, sizeof(idt));

    idt32_set_entries();

    __asm__ volatile("lidt %0" : : "m"(idt_ptr));
}