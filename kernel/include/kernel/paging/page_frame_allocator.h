#ifndef PAGE_FRAME_ALLOCATOR
#define PAGE_FRAME_ALLOCATOR

#include <stdint.h>
#include "kernel/paging32.h"

// Установить бит (пометить фрейм как занятый)
static void set_frame(uint32_t frame_addr);

// Очистить бит (пометить фрейм как свободный)
static void clear_frame(uint32_t frame_addr);

// Проверить, занят ли фрейм
static uint32_t test_frame(uint32_t frame_addr);

// Найти первый свободный фрейм
static uint32_t first_frame();

// Выделить фрейм
uint32_t alloc_frame();

#endif