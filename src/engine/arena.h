#pragma once
#include "base.h"

typedef struct {
  u8 *base;
  usize capacity;
  usize offset;

} mem_arena;

mem_arena *mem_arena_create(usize);
u8 *mem_arena_push(mem_arena *, usize size);
void mem_arena_clear(mem_arena *);
void mem_arena_destroy(mem_arena *);
usize mem_arena_align_f(usize, usize);

#define MEM_ARENA_PUSH_STRUCT(ARENA, T)                                        \
  (T *)mem_arena_push((ARENA), (sizeof(T)))
#define MEM_ARENA_PUSH_ARRAY(ARENA, T, N)                                      \
  (T *)mem_arena_push((ARENA), sizeof(T) * N)
