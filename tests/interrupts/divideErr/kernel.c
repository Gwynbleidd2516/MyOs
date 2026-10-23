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
	int a = 5;
	int b = 0;
	a = a / b;
	printf("Result is %d\n", a);
}
