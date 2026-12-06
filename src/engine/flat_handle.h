#ifndef FLAT_HANDLE_H
#define FLAT_HANDLE_H

#include "base.h" // u32, bool

// Задаем максимальное количество одновременных сущностей (враги + пули +
// частицы)
#define MAX_ENTITIES 4096

typedef struct {
  u32 index;
  u32 gen;
} handle_t;

typedef struct {
  u32 gen;
  u32 next_free;
  bool alive;
} handle_slot;

// Никаких указателей! Вся память лежит прямо внутри этой структуры.
typedef struct {
  handle_slot slots[MAX_ENTITIES];
  u32 first_free;
  u32 active_count; // удобно знать, сколько всего сущностей сейчас живо
} flat_handle_pool;

void flat_handle_pool_init(flat_handle_pool *pool);
handle_t flat_handle_alloc(flat_handle_pool *pool);
void flat_handle_free(flat_handle_pool *pool, handle_t h);
bool flat_handle_is_valid(const flat_handle_pool *pool, handle_t h);

#endif // FLAT_HANDLE_H
