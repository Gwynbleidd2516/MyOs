#ifndef IDT32
#define IDT32

#include <stdint.h>

struct IDT_Descriptor32
{
    uint16_t size;
    uint32_t offset;
} __attribute__((packed));

struct InterruptDescriptor32
{
    uint16_t offset_low; // offset bits 0..15
    uint16_t selector; // a code segment selector in GDT or LDT
    uint8_t zero;      // unused, set to 0
    struct
    {
        uint8_t gateType : 4; // defines the type of gate this Interrupt Descriptor represents
        uint8_t zero2 : 1;
        uint8_t dpl : 2; // defines the CPU Privilege Levels which are allowed to access this interrupt via the INT instruction. Hardware interrupts ignore this mechanism.
        uint8_t p : 1;      // Present bit. Must be set (1) for the descriptor to be valid.
    };
    uint16_t offset_high; // offset bits 16..31
} __attribute__((packed));

static struct IDT_Descriptor32 idt_ptr;
static struct InterruptDescriptor32 idt[256];

void idt32_install();

#endif