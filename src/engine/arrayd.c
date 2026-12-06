#include "arrayd.h"
#include <string.h> // для memcpy

void *arrayd_grow_f(void *arr, mem_arena *arena, usize item_size,
                    usize add_count) {
  usize cur_len = arrayd_len(arr);
  usize cur_cap = arrayd_cap(arr);
  usize req_cap = cur_len + add_count;

  if (req_cap <= cur_cap) {
    return arr;
  }

  usize new_cap = cur_cap ? cur_cap * 2 : 8;
  if (new_cap < req_cap) {
    new_cap = req_cap;
  }

  usize total_bytes = sizeof(arrayd_header) + new_cap * item_size;
  arrayd_header *new_hdr = (arrayd_header *)mem_arena_push(arena, total_bytes);

  if (new_hdr == NULL) {
    return NULL;
  }

  new_hdr->len = cur_len;
  new_hdr->cap = new_cap;

  void *new_arr = new_hdr + 1;

  if (arr != NULL && cur_len > 0) {
    memcpy(new_arr, arr, cur_len * item_size);
  }

  return new_arr;
}
