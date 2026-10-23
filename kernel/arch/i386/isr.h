#ifndef ISR
#define ISR

#include "stdint.h"

struct interrupt_frame
{
    uint8_t ip;
    uint8_t cs;
    uint8_t flags;
};

__attribute__((interrupt, force_align_arg_pointer)) void __div_error(struct interrupt_frame *frame);

#endif