#include "kernel/paging32.h"
#include "string.h"

static page_directory_t kernel_pd __attribute__((aligned(PAGE_SIZE)));
static page_table_t kernel_pt0 __attribute__((aligned(PAGE_SIZE)));

static page_directory_t *current_pd = &kernel_pd;

/* ===== Инициализация базового identity-mapping первых 4 МиБ ===== */
void paging_init(void)
{
    /* 1. Обнуляем структуры */
    memset(&kernel_pd, 0, sizeof(kernel_pd));
    memset(&kernel_pt0, 0, sizeof(kernel_pt0));

    /* 2. Заполняем первую таблицу страниц: virt == phys для 0..4 МиБ */
    for (uint32_t i = 0; i < PAGE_ENTRIES; i++)
    {
        kernel_pt0.entries[i].frame = (i * PAGE_SIZE) >> 12;
        kernel_pt0.entries[i].present = 1;
        kernel_pt0.entries[i].rw = 1;
        kernel_pt0.entries[i].user = 0;
    }

    /* 3. PDE[0] ссылается на kernel_pt0 */
    kernel_pd.entries[0].frame = ((uint32_t)&kernel_pt0) >> 12;
    kernel_pd.entries[0].present = 1;
    kernel_pd.entries[0].rw = 1;
    kernel_pd.entries[0].user = 0;

    /* 4. Загружаем CR3 и включаем пейджинг через ассемблер */
    load_cr3((uint32_t)&kernel_pd);
    enable_paging();
}

/* ===== Получить указатель на PDE для виртуального адреса ===== */
pde_t *paging_get_pde(uint32_t virt)
{
    return &current_pd->entries[PD_INDEX(virt)];
}

/* ===== Получить указатель на PTE (без создания таблицы) ===== */
pte_t *paging_get_pte(uint32_t virt)
{
    pde_t *pde = paging_get_pde(virt);
    if (!pde->present)
        return NULL;
    /* Физический адрес таблицы страниц берём из PDE */
    page_table_t *pt = (page_table_t *)(pde->frame << 12);
    return &pt->entries[PT_INDEX(virt)];
}

/* ===== Отобразить одну страницу =====
 * Возвращает 0 при успехе, -1 при ошибке.
 */
int paging_map_page(uint32_t virt, uint32_t phys, uint32_t flags)
{
    pde_t *pde = paging_get_pde(virt);

    /* Если таблицы страниц ещё нет — нужно создать.
     * Здесь предполагаем, что она уже существует (identity-mapped),
     * либо вызов возвращает ошибку.
     */
    if (!pde->present)
    {
        /* Пример: ленивое создание таблицы. В реальной ОС вызов
         * аллокатора физических кадров. Здесь оставляем заглушку. */
        return -1;
    }

    page_table_t *pt = (page_table_t *)(pde->frame << 12);
    pte_t *pte = &pt->entries[PT_INDEX(virt)];

    pte->frame = phys >> 12;
    pte->present = (flags & PAGE_PRESENT) ? 1 : 0;
    pte->rw = (flags & PAGE_WRITABLE) ? 1 : 0;
    pte->user = (flags & PAGE_USER) ? 1 : 0;
    pte->pwt = (flags & PAGE_PWT) ? 1 : 0;
    pte->pcd = (flags & PAGE_PCD) ? 1 : 0;

    /* Сбросить кэш TLB для этой страницы */
    invlpg(virt);
    return 0;
}

/* ===== Снять отображение ===== */
void paging_unmap_page(uint32_t virt)
{
    pte_t *pte = paging_get_pte(virt);
    if (pte)
    {
        pte->present = 0;
        invlpg(virt);
    }
}