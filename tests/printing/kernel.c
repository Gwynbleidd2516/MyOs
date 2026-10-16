#include <stdio.h>
#include <kernel/tty.h>
#include <kernel/gdt.h>
#include <kernel/paging32.h>

void kernel_main(void)
{
	gdt_install();
	paging_init();

	int a = 5;
	float b = 3.140654480465844719489;
	terminal_initialize();
	for (int i = 0; i < 6; i++)
	{
		printf("Hello, kernel World! (row %d)\n", i);
	}
	printf("%%\t decimal: %d + %d = %d\n", 10, 7, 10 + 7);
	printf("%%\t decimal: %d - %d = %d\n", 243, 1127, 243 - 1127);
	printf("%%\t hex: %X + %x = %X\n", 453, 128, 453 + 128);
	printf("%%\t oct: %o + %o = %o\n", 453, 128, 453 + 128);
	printf("%%\t int &a = %p\n", &a);
	printf("%%\t float &b = %p\n", &b);
	printf("%%\t string %d: \"%s\" \n%%\t string %d: \"%s\"\n", 1, "Hi, there", 2, "I'm here");
	printf("%%\t %f = %e\n", b, b);
}
