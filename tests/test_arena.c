#include "base.h"
#include "core/arena.h"
#include "test.h"
#include <stdio.h>

void test_mem_arena_create(void) {
  mem_arena *mac = mem_arena_create(1024 * 1024);
  ASSERT(mac != NULL);
  ASSERT(mac->capacity == (1024 * 1024) - sizeof(mem_arena));
  ASSERT(mac->offset == 0);
  ASSERT(mac->base - sizeof(mem_arena) == (u8 *)mac);
  mem_arena_destroy(mac);
}
void test_mem_arena_align(void) {
  mem_arena *mac = mem_arena_create(1024 * 1024);
  u8 *a = MEM_ARENA_PUSH_STRUCT(mac, u8);

  ASSERT(mac->offset == 1);
  MEM_ARENA_PUSH_STRUCT(mac, usize);
  ASSERT(mac->offset == 16);
  MEM_ARENA_PUSH_ARRAY(mac, u8, 12);
  MEM_ARENA_PUSH_ARRAY(mac, u8, 1);
  // printf("\noffset: %zu\n\n", mac->offset);
  ASSERT(mac->offset == 33);
  void *too_much = mem_arena_push(mac, mac->capacity + 1);
  ASSERT(too_much == NULL);
  ASSERT(mac->offset == 33);
  mem_arena_clear(mac);
  ASSERT(mac->offset == 0);
  ASSERT(mac->base - sizeof(mem_arena) == (u8 *)mac);
  u8 *c = MEM_ARENA_PUSH_STRUCT(mac, u8);
  ASSERT(a == c);
  mem_arena_destroy(mac);
}
