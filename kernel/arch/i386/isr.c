#include "isr.h"
#include <stdio.h>
#include <stdlib.h>

static void exception_halt(struct interrupt_frame *frame, uint32_t error_code)
{
    (void)frame;
    (void)error_code;
    for (;;)
    {
        __asm__ volatile("cli; hlt");
    }
}

__attribute__((interrupt, force_align_arg_pointer)) void __div_error(struct interrupt_frame *frame)
{
    printf("DIV or IDIV instruction error. #DE\n");
    exception_halt(frame, 0);
}

__attribute__((interrupt, force_align_arg_pointer)) void __nmi(struct interrupt_frame *frame)
{
    printf("NMI panic. NMI\n");
    exception_halt(frame, 0);
}
