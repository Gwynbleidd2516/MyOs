#include <stdio.h>

#include <kernel/tty.h>

void kernel_main(void)
{
	terminal_initialize();
	printf("Hello, kernel World! (row 1)\n");
	printf("Hello, kernel World! (row 2)\n");
	printf("Hello, kernel World! (row 3)\n");
}
