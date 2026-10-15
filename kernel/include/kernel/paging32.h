#ifndef PAGING
#define PAGING

#include <stdint.h>
#include <stddef.h>

#define PAGE_SIZE 4096
#define PAGE_ENTRIES 1024
#define PAGE_MASK 0xFFFFF000

#define PAGE_PRESENT (1 << 0)  /* P  */
#define PAGE_WRITABLE (1 << 1) /* R/W */
#define PAGE_USER (1 << 2)     /* U/S */
#define PAGE_PWT (1 << 3)
#define PAGE_PCD (1 << 4)
#define PAGE_ACCESSED (1 << 5)
#define PAGE_DIRTY (1 << 6)
#define PAGE_4MB (1 << 7) /* PS (только для PDE) */
#define PAGE_GLOBAL (1 << 8)

/* ===== Индексы полей виртуального адреса ===== */
#define PD_INDEX(va) (((uint32_t)(va) >> 22) & 0x3FF)
#define PT_INDEX(va) (((uint32_t)(va) >> 12) & 0x3FF)

/* ===== Структуры записей =====
 * Используем битовые поля строго по спецификации Intel.
 */
typedef struct
{
    uint32_t present : 1;
    uint32_t rw : 1;
    uint32_t user : 1;
    uint32_t pwt : 1;
    uint32_t pcd : 1;
    uint32_t accessed : 1;
    uint32_t dirty : 1; /* Только для PTE */
    uint32_t ps : 1;    /* Page Size: 1 = 4 MiB (только для PDE) */
    uint32_t global : 1;
    uint32_t available : 3; /* Свободно для ОС */
    uint32_t frame : 20;    /* Физический адрес кадра / таблицы >> 12 */
} __attribute__((packed)) pde_t;

typedef struct
{
    uint32_t present : 1;
    uint32_t rw : 1;
    uint32_t user : 1;
    uint32_t pwt : 1;
    uint32_t pcd : 1;
    uint32_t accessed : 1;
    uint32_t dirty : 1;
    uint32_t pat : 1; /* Page Attribute Table */
    uint32_t global : 1;
    uint32_t available : 3;
    uint32_t frame : 20;
} __attribute__((packed)) pte_t;

typedef struct
{
    pde_t entries[PAGE_ENTRIES];
} __attribute__((aligned(PAGE_SIZE))) page_directory_t;

typedef struct
{
    pte_t entries[PAGE_ENTRIES];
} __attribute__((aligned(PAGE_SIZE))) page_table_t;

void paging_init(void);
pde_t *paging_get_pde(uint32_t virt);
pte_t *paging_get_pte(uint32_t virt);
int paging_map_page(uint32_t virt, uint32_t phys, uint32_t flags);
void paging_unmap_page(uint32_t virt);

extern void load_cr3(uint32_t pd_phys);
extern uint32_t read_cr3(void);
extern void enable_paging(void);
extern void disable_paging(void);
extern void invlpg(uint32_t virt);
extern uint32_t read_cr2(void);

#endif /* PAGING_H */