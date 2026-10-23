#include "isr.h"
#include <stdio.h>
#include <stdlib.h>

__attribute__((interrupt, force_align_arg_pointer)) void __div_error(struct interrupt_frame *frame)
{
    printf("DIV or IDIV instruction error. #DE\n");
    abort();
}
