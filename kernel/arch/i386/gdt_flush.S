.section .text
.global gdt_flush     
.extern gp            
gdt_flush:
    lgdt [gp]
    movw $0x10, %ax       # селектор сегмента данных (индекс 2 * 8 = 0x10)
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %fs
    movw %ax, %gs
    movw %ax, %ss
    ljmp $0x08, $flush    # селектор сегмента кода (индекс 1 * 8 = 0x08)
flush:
    ret              