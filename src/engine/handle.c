// #include "handle.h"

// #define INVALID_INDEX 0xFFFFFFFFu

// handle_pool handle_pool_create(mem_arena *arena, u32 max_items) {
//   handle_pool pool = {0};
//   handle_slot *slots =
//       (handle_slot *)mem_arena_push(arena, sizeof(handle_slot) * max_items);
//   if (slots != NULL) {
//     pool.slots = slots;
//     pool.cap = max_items;
//     handle_pool_clear(&pool);
//   }
//   return pool;
// }

// void handle_pool_clear(handle_pool *pool) {
//   if (pool == NULL || pool->slots == NULL) {
//     return;
//   }
//   for (u32 i = 0; i < pool->cap; i++) {
//     pool->slots[i].gen =
//         1; // поколение 0 зарезервировано для пустого хендла {0, 0}
//     pool->slots[i].alive = false;
//     pool->slots[i].next_free = (i + 1 < pool->cap) ? (i + 1) : INVALID_INDEX;
//   }
//   pool->first_free = (pool->cap > 0) ? 0 : INVALID_INDEX;
// }

// handle_t handle_alloc(handle_pool *pool) {
//   if (pool == NULL || pool->first_free == INVALID_INDEX) {
//     return (handle_t){0}; // Пул переполнен
//   }

//   // Берем первый свободный слот за O(1)
//   u32 idx = pool->first_free;
//   handle_slot *slot = &pool->slots[idx];

//   // Сдвигаем голову списка свободных слотов на следующий
//   pool->first_free = slot->next_free;
//   slot->alive = true;

//   return (handle_t){.index = idx, .gen = slot->gen};
// }

// void handle_free(handle_pool *pool, handle_t h) {
//   if (!handle_is_valid(pool, h)) {
//     return; // Защита от двойного удаления (double-free)!
//   }

//   handle_slot *slot = &pool->slots[h.index];
//   slot->alive = false;
//   slot->gen++; // Инвалидируем все старые хендлы, указывавшие на этот слот

//   // Защита от переполнения u32 (на всякий случай, если слот переиспользуют 4
//   // млрд раз)
//   if (slot->gen == 0) {
//     slot->gen = 1;
//   }

//   // Возвращаем слот в начало списка свободных за O(1)
//   slot->next_free = pool->first_free;
//   pool->first_free = h.index;
// }

// bool handle_is_valid(const handle_pool *pool, handle_t h) {
//   if (pool == NULL || h.gen == 0 || h.index >= pool->cap) {
//     return false;
//   }
//   const handle_slot *slot = &pool->slots[h.index];
//   return slot->alive && (slot->gen == h.gen);
// }
