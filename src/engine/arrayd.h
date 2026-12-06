#ifndef ARRAYD_H
#define ARRAYD_H

#include "base.h"
#include "engine/arena.h"

typedef struct {
  usize len;
  usize cap;
} arrayd_header;

// Внутренняя функция выделения и роста (реализована в arrayd.c)
void *arrayd_grow_f(void *arr, mem_arena *arena, usize item_size,
                    usize add_count);

// Получить указатель на скрытый заголовок перед массивом
#define arrayd_hdr(arr) ((arrayd_header *)(arr) - 1)

// Безопасное получение текущей длины и емкости (работает даже для NULL)
#define arrayd_len(arr) ((arr) ? arrayd_hdr(arr)->len : 0)
#define arrayd_cap(arr) ((arr) ? arrayd_hdr(arr)->cap : 0)

// Добавить элемент в конец
#define arrayd_push(arr, arena, val)                                           \
  ((arr) = arrayd_grow_f((arr), (arena), sizeof(*(arr)), 1),                   \
   (arr)[arrayd_hdr(arr)->len++] = (val))

// Зарезервировать память заранее (если знаете примерное количество)
#define arrayd_reserve(arr, arena, count)                                      \
  ((arr) = arrayd_grow_f((arr), (arena), sizeof(*(arr)), (count)))

// Быстро очистить массив без освобождения памяти (сбрасывает len в 0)
#define arrayd_clear(arr)                                                      \
  do {                                                                         \
    if (arr)                                                                   \
      arrayd_hdr(arr)->len = 0;                                                \
  } while (0)

// Удалить последний элемент
#define arrayd_pop(arr) ((arr)[--arrayd_hdr(arr)->len])

#endif // ARRAYD_H
