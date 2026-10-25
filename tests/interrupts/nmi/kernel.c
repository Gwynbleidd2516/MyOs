#include <stdio.h>
#include <kernel/tty.h>
#include <kernel/gdt.h>
#include <kernel/paging32.h>
#include <kernel/idt32.h>
#include <kernel/pic.h>

void kernel_main(void)
{
    __asm__ volatile("cli");
	pic_remap(0x20, 0x28);
	idt32_install();
    __asm__ volatile("sti");
	gdt_install();
	paging_init();
	terminal_initialize();
	printf("Program start!\n");
	__asm__ volatile("int $2");
	printf("Program end!\n");
}
