#include <kernel/tty.h>
#include <kernel/gdt.h>
#include <kernel/paging32.h>

void kernel_main(void)
{
    __asm__ volatile("cli");
	pic_remap(0x20, 0x28);
    __asm__ volatile("sti");
	gdt_install();
	paging_init();
	terminal_initialize();
}
