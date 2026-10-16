#include <kernel/tty.h>
#include <kernel/gdt.h>
#include <kernel/paging32.h>

void kernel_main(void)
{
	gdt_install();
	paging_init();
	terminal_initialize();
}
