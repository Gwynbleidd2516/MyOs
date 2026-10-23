#ifndef PIC
#define PIC

#include <stdint.h>

static inline void outb(uint16_t port, uint8_t val)
{
    __asm__ volatile("outb %b0, %w1" : : "a"(val), "Nd"(port));
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t res;
    __asm__ volatile("inb %w1, %b0" : "=a"(res) : "Nd"(port));
    return res;
}

static inline void io_wait()
{
    outb(0x80, 0);
}

void pic_remap(uint8_t offset1, uint8_t offset2);

#endif