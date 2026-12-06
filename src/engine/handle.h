// #ifndef HANDLE_H
// #define HANDLE_H

// #include "base.h"
// #include "core/arena.h"

// #define MAX_ENTITIES 1024

// typedef struct {
//   u32 index;
//   u32 gen;
// } handle_t;

// typedef struct {
//   u32 gen;
//   u32 next_free;
//   bool alive;
// } handle_slot;

// typedef struct {
//   handle_slot *slots;
//   u32 cap;
//   u32 first_free;
// } handle_pool;

// handle_pool handle_pool_create(mem_arena *arena, u32 max_items);

// handle_t handle_alloc(handle_pool *pool);

// void handle_free(handle_pool *pool, handle_t h);

// bool handle_is_valid(const handle_pool *pool, handle_t h);

// void handle_pool_clear(handle_pool *pool);

// #endif // HANDLE_H
