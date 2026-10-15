.section .text

/* ---------------------------------------------------------------------
 * void load_cr3(uint32_t pd_phys)
 *   Загрузить физический адрес каталога страниц в CR3.
 *   Аргумент: 4(%esp)
 *
 * AT&T-синтаксис:  mov src, dst
 * Управляющие регистры доступны напрямую: %cr0, %cr2, %cr3, %cr4.
 * --------------------------------------------------------------------- */
.global load_cr3
.type   load_cr3, @function
load_cr3:
    movl    4(%esp), %eax       /* eax = первый аргумент */
    movl    %eax, %cr3          /* загрузить в CR3 */
    ret
.size load_cr3, . - load_cr3

/* ---------------------------------------------------------------------
 * uint32_t read_cr3(void)
 *   Прочитать текущее значение CR3.
 * --------------------------------------------------------------------- */
.global read_cr3
.type   read_cr3, @function
read_cr3:
    movl    %cr3, %eax
    ret
.size read_cr3, . - read_cr3

/* ---------------------------------------------------------------------
 * void enable_paging(void)
 *   Установить бит PG (31) в CR0.
 * --------------------------------------------------------------------- */
.global enable_paging
.type   enable_paging, @function
enable_paging:
    movl    %cr0, %eax
    orl     $0x80000000, %eax   /* установить бит PG */
    movl    %eax, %cr0
    ret
.size enable_paging, . - enable_paging

/* ---------------------------------------------------------------------
 * void disable_paging(void)
 *   Сбросить бит PG в CR0.
 * --------------------------------------------------------------------- */
.global disable_paging
.type   disable_paging, @function
disable_paging:
    movl    %cr0, %eax
    andl    $0x7FFFFFFF, %eax   /* сбросить бит PG */
    movl    %eax, %cr0
    ret
.size disable_paging, . - disable_paging

/* ---------------------------------------------------------------------
 * void invlpg(uint32_t virt)
 *   Инвалидировать TLB-запись для указанного виртуального адреса.
 *
 * В AT&T-синтаксисе invlpg принимает операнд-память: invlpg (%eax)
 * --------------------------------------------------------------------- */
.global invlpg
.type   invlpg, @function
invlpg:
    movl    4(%esp), %eax
    invlpg  (%eax)
    ret
.size invlpg, . - invlpg

/* ---------------------------------------------------------------------
 * uint32_t read_cr2(void)
 *   Прочитать адрес, вызвавший последний Page Fault.
 * --------------------------------------------------------------------- */
.global read_cr2
.type   read_cr2, @function
read_cr2:
    movl    %cr2, %eax
    ret
.size read_cr2, . - read_cr2