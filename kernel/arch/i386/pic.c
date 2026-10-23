#include <kernel/pic.h>

#define PIC1_COMMAND 0x20 // Порт команд Master PIC
#define PIC1_DATA 0x21    // Порт данных Master PIC
#define PIC2_COMMAND 0xA0 // Порт команд Slave PIC
#define PIC2_DATA 0xA1    // Порт данных Slave PIC

#define ICW1_INIT 0x10 // Флаг инициализации
#define ICW1_ICW4 0x01 // Флаг того, что будет посылаться ICW4
#define ICW4_8086 0x01 // Режим работы 8086/88

void pic_remap(uint8_t offset1, uint8_t offset2)
{
    uint8_t mask1 = inb(PIC1_DATA);
    uint8_t mask2 = inb(PIC2_DATA);

    outb(PIC1_COMMAND, ICW1_INIT | ICW1_ICW4);
    io_wait();
    outb(PIC2_COMMAND, ICW1_INIT | ICW1_ICW4);
    io_wait();

    outb(PIC1_DATA, offset1);
    io_wait();
    outb(PIC2_DATA, offset2);
    io_wait();

    outb(PIC1_DATA, 4);
    io_wait();
    outb(PIC2_DATA, 2);
    io_wait();

    outb(PIC1_DATA, ICW4_8086);
    io_wait();
    outb(PIC2_DATA, ICW4_8086);
    io_wait();

    outb(PIC1_DATA, mask1);
    outb(PIC2_DATA, mask2);
}