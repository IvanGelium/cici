#include "engine/arena.h"
#include "base.h"
#include <stdlib.h>
#include <string.h>

usize mem_arena_align_f(usize ptr, usize align) {
  usize modulo = ptr & (align - 1);
  if (modulo != 0) {
    ptr += align - modulo;
  }
  return ptr;
}

mem_arena *mem_arena_create(usize size) {
  usize hs = sizeof(mem_arena);
  if (size < hs) {
    return NULL;
  }
  mem_arena *mac = malloc(size);
  if (mac == NULL) {
    return NULL;
  }

  mac->offset = 0;
  mac->capacity = size - hs;
  mac->base = (u8 *)mac + hs;
  return mac;
}

u8 *mem_arena_push(mem_arena *mac, usize size) {
  usize alligned_offset = mem_arena_align_f(mac->offset, 8);

  if (alligned_offset > mac->capacity ||
      size > mac->capacity - alligned_offset) {
    return NULL;
  }

  void *ptr = mac->base + alligned_offset;
  mac->offset = alligned_offset + size;
  memset(ptr, 0, size);
  return ptr;
}

void mem_arena_clear(mem_arena *mac) {
  if (mac == NULL) {
    return;
  }
  mac->offset = 0;
}

void mem_arena_destroy(mem_arena *mac) { free(mac); }