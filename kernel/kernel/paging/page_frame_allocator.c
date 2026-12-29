#include "kernel/paging/page_frame_allocator.h"

// Макросы для работы с битами
#define INDEX_FROM_BIT(a) (a / (8 * 4))
#define OFFSET_FROM_BIT(a) (a % (8 * 4))

#define BITMAP_WORDS PAGE_ENTRIES *PAGE_ENTRIES / 32

// frames — указатель на битовую карту
uint32_t frames[BITMAP_WORDS];
uint32_t nframes = PAGE_ENTRIES * PAGE_ENTRIES; // Общее количество фреймов в системе

static void set_frame(uint32_t frame_addr)
{
    uint32_t frame = frame_addr / 0x1000;
    if (frame >= nframes)
        return;
    uint32_t idx = INDEX_FROM_BIT(frame);
    uint32_t off = OFFSET_FROM_BIT(frame);
    frames[idx] |= (0x1 << off);
}

static void clear_frame(uint32_t frame_addr)
{
    uint32_t frame = frame_addr / 0x1000;
    if (frame >= nframes)
        return;
    uint32_t idx = INDEX_FROM_BIT(frame);
    uint32_t off = OFFSET_FROM_BIT(frame);
    frames[idx] &= ~(0x1 << off);
}

static uint32_t test_frame(uint32_t frame_addr)
{
    uint32_t frame = frame_addr / 0x1000;
    if (frame >= nframes)
        return 1;
    uint32_t idx = INDEX_FROM_BIT(frame);
    uint32_t off = OFFSET_FROM_BIT(frame);
    return (frames[idx] & (0x1 << off));
}

static uint32_t first_frame()
{
    for (uint32_t i = 0; i < BITMAP_WORDS; i++)
    {
        if (frames[i] != 0xFFFFFFFF)
        { 
            // Если есть хотя бы один свободный бит
            for (uint32_t j = 0; j < 32; j++)
            {
                uint32_t toTest = 0x1 << j;
                if (!(frames[i] & toTest))
                {
                    return i * 4 * 8 + j; // Возвращаем номер свободного фрейма
                }
            }
        }
    }
    return (uint32_t)-1; // Свободных фреймов нет
}

uint32_t alloc_frame()
{
    uint32_t idx = first_frame();
    if (idx == (uint32_t)-1)
    {
        // Ошибка: нет свободной памяти! Нужен обработчик.
        return 0;
    }
    set_frame(idx * 0x1000); // Помечаем фрейм как занятый
    return idx * 0x1000;     // Возвращаем его физический адрес
}
