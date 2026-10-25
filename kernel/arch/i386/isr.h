#ifndef ISR
#define ISR

#include "stdint.h"

struct interrupt_frame
{
    uint8_t ip;
    uint8_t cs;
    uint8_t flags;
};

__attribute__((interrupt)) void __div_error(struct interrupt_frame *frame);                   /* 0  Divide Error */
__attribute__((interrupt)) void __debug_exception(struct interrupt_frame *frame);                /* 1  Debug */
__attribute__((interrupt)) void __nmi(struct interrupt_frame *frame);                            /* 2  NMI */
__attribute__((interrupt)) void __breakpoint(struct interrupt_frame *frame);                     /* 3  Breakpoint */
__attribute__((interrupt)) void __overflow(struct interrupt_frame *frame);                       /* 4  Overflow */
__attribute__((interrupt)) void __bound_range_exceeded(struct interrupt_frame *frame);           /* 5  BOUND Range Exceeded */
__attribute__((interrupt)) void __invalid_opcode(struct interrupt_frame *frame);                 /* 6  Invalid Opcode */
__attribute__((interrupt)) void __device_not_available(struct interrupt_frame *frame);           /* 7  Device Not Available */
__attribute__((interrupt)) void __coprocessor_segment_overrun(struct interrupt_frame *frame);    /* 9  Coprocessor Segment Overrun */
__attribute__((interrupt)) void __reserved_15(struct interrupt_frame *frame);                    /* 15 Reserved */
__attribute__((interrupt)) void __x87_fpu_error(struct interrupt_frame *frame);                  /* 16 x87 FPU Error */
__attribute__((interrupt)) void __machine_check(struct interrupt_frame *frame);                  /* 18 Machine Check */
__attribute__((interrupt)) void __simd_floating_point_exception(struct interrupt_frame *frame);  /* 19 SIMD Floating-Point Exception */
__attribute__((interrupt)) void __virtualization_exception(struct interrupt_frame *frame);       /* 20 Virtualization Exception */
__attribute__((interrupt)) void __control_protection_exception(struct interrupt_frame *frame);   /* 21 Control Protection Exception */
__attribute__((interrupt)) void __reserved_22(struct interrupt_frame *frame);                    /* 22 Reserved */
__attribute__((interrupt)) void __reserved_23(struct interrupt_frame *frame);                    /* 23 Reserved */
__attribute__((interrupt)) void __reserved_24(struct interrupt_frame *frame);                    /* 24 Reserved */
__attribute__((interrupt)) void __reserved_25(struct interrupt_frame *frame);                    /* 25 Reserved */
__attribute__((interrupt)) void __reserved_26(struct interrupt_frame *frame);                    /* 26 Reserved */
__attribute__((interrupt)) void __reserved_27(struct interrupt_frame *frame);                    /* 27 Reserved */
__attribute__((interrupt)) void __hypervisor_injection_exception(struct interrupt_frame *frame); /* 28 Hypervisor Injection Exception */
__attribute__((interrupt)) void __vmm_communication_exception(struct interrupt_frame *frame);    /* 29 VMM Communication Exception */
__attribute__((interrupt)) void __security_exception(struct interrupt_frame *frame);             /* 30 Security Exception */
__attribute__((interrupt)) void __reserved_31(struct interrupt_frame *frame);                    /* 31 Reserved */

/* ========================================================================= */
/* Исключения с кодом ошибки                                                 */
/* ========================================================================= */

__attribute__((interrupt)) void __double_fault(struct interrupt_frame *frame, uint32_t error_code);             /* 8  Double Fault */
__attribute__((interrupt)) void __invalid_tss(struct interrupt_frame *frame, uint32_t error_code);              /* 10 Invalid TSS */
__attribute__((interrupt)) void __segment_not_present(struct interrupt_frame *frame, uint32_t error_code);      /* 11 Segment Not Present */
__attribute__((interrupt)) void __stack_segment_fault(struct interrupt_frame *frame, uint32_t error_code);      /* 12 Stack-Segment Fault */
__attribute__((interrupt)) void __general_protection_fault(struct interrupt_frame *frame, uint32_t error_code); /* 13 General Protection Fault */
__attribute__((interrupt)) void __page_fault(struct interrupt_frame *frame, uint32_t error_code);               /* 14 Page Fault */
__attribute__((interrupt)) void __alignment_check(struct interrupt_frame *frame, uint32_t error_code);          /* 17 Alignment Check */

/* ========================================================================= */
/* Аппаратные прерывания IRQ 0–15 (обычно векторы 32–47)                     */
/* ========================================================================= */

__attribute__((interrupt)) void __timer_interrupt(struct interrupt_frame *frame);            /* IRQ 0  Timer */
__attribute__((interrupt)) void __keyboard_interrupt(struct interrupt_frame *frame);         /* IRQ 1  Keyboard */
__attribute__((interrupt)) void __cascade_interrupt(struct interrupt_frame *frame);          /* IRQ 2  Cascade */
__attribute__((interrupt)) void __com2_interrupt(struct interrupt_frame *frame);             /* IRQ 3  COM2 */
__attribute__((interrupt)) void __com1_interrupt(struct interrupt_frame *frame);             /* IRQ 4  COM1 */
__attribute__((interrupt)) void __lpt2_interrupt(struct interrupt_frame *frame);             /* IRQ 5  LPT2 */
__attribute__((interrupt)) void __floppy_disk_interrupt(struct interrupt_frame *frame);      /* IRQ 6  Floppy Disk */
__attribute__((interrupt)) void __lpt1_spurious_interrupt(struct interrupt_frame *frame);    /* IRQ 7  LPT1 / Spurious */
__attribute__((interrupt)) void __cmos_rtc_interrupt(struct interrupt_frame *frame);         /* IRQ 8  CMOS RTC */
__attribute__((interrupt)) void __free_scsi_interrupt(struct interrupt_frame *frame);        /* IRQ 9  Free / SCSI */
__attribute__((interrupt)) void __free_scsi_nic_10_interrupt(struct interrupt_frame *frame); /* IRQ 10 Free / SCSI / NIC */
__attribute__((interrupt)) void __free_scsi_nic_11_interrupt(struct interrupt_frame *frame); /* IRQ 11 Free / SCSI / NIC */
__attribute__((interrupt)) void __ps2_mouse_interrupt(struct interrupt_frame *frame);        /* IRQ 12 PS/2 Mouse */
__attribute__((interrupt)) void __fpu_interrupt(struct interrupt_frame *frame);              /* IRQ 13 FPU */
__attribute__((interrupt)) void __primary_ata_interrupt(struct interrupt_frame *frame);      /* IRQ 14 Primary ATA */
__attribute__((interrupt)) void __secondary_ata_interrupt(struct interrupt_frame *frame);    /* IRQ 15 Secondary ATA */

#endif