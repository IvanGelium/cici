#include "flat_handle.h"

#define INVALID_INDEX 0xFFFFFFFFu

void flat_handle_pool_init(flat_handle_pool *pool) {
  for (u32 i = 0; i < MAX_ENTITIES; i++) {
    pool->slots[i].gen = 1;
    pool->slots[i].alive = false;
    pool->slots[i].next_free = (i + 1 < MAX_ENTITIES) ? (i + 1) : INVALID_INDEX;
  }
  pool->first_free = 0;
  pool->active_count = 0;
}

handle_t flat_handle_alloc(flat_handle_pool *pool) {
  if (pool->first_free == INVALID_INDEX) {
    return (handle_t){0}; // Достигнут лимит MAX_ENTITIES
  }

  u32 idx = pool->first_free;
  handle_slot *slot = &pool->slots[idx];

  pool->first_free = slot->next_free;
  slot->alive = true;
  pool->active_count++;

  return (handle_t){.index = idx, .gen = slot->gen};
}

void flat_handle_free(flat_handle_pool *pool, handle_t h) {
  if (!flat_handle_is_valid(pool, h)) {
    return;
  }

  handle_slot *slot = &pool->slots[h.index];
  slot->alive = false;
  slot->gen++;
  if (slot->gen == 0) {
    slot->gen = 1;
  }

  slot->next_free = pool->first_free;
  pool->first_free = h.index;
  pool->active_count--;
}

bool flat_handle_is_valid(const flat_handle_pool *pool, handle_t h) {
  if (h.gen == 0 || h.index >= MAX_ENTITIES) {
    return false;
  }
  const handle_slot *slot = &pool->slots[h.index];
  return slot->alive && (slot->gen == h.gen);
}
