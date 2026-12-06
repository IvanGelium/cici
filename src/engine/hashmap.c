#include "hashmap.h"
#include <string.h> // memcpy, memcmp

// Алгоритм хеширования FNV-1a (64-bit)
static u64 hash_str8_fnv1a(str8 s) {
  u64 hash = 14695981039346656037ULL;
  for (usize i = 0; i < s.len; i++) {
    hash ^= (u64)s.data[i];
    hash *= 1099511628211ULL;
  }
  return hash;
}

// Округление вверх до ближайшей степени двойки
static usize next_power_of_two(usize v) {
  if (v < 16) {
    return 16;
  }
  v--;
  v |= v >> 1;
  v |= v >> 2;
  v |= v >> 4;
  v |= v >> 8;
  v |= v >> 16;
  v |= v >> 32;
  return v + 1;
}

hash_map hash_map_create(mem_arena *arena, usize min_cap) {
  hash_map map = {0};
  usize cap = next_power_of_two(min_cap);

  // mem_arena_push уже зануляет память через memset,
  // поэтому все occupied автоматически равны false
  hash_entry *entries =
      (hash_entry *)mem_arena_push(arena, sizeof(hash_entry) * cap);
  if (entries != NULL) {
    map.entries = entries;
    map.cap = cap;
    map.count = 0;
  }
  return map;
}

bool hash_map_set(hash_map *map, mem_arena *arena, str8 key, u64 value) {
  if (map == NULL || map->entries == NULL || key.len == 0) {
    return false;
  }

  // Не даем таблице заполниться больше чем на 75%, чтобы поиск оставался за
  // O(1)
  if ((map->count + 1) * 4 > map->cap * 3) {
    return false;
  }

  // Так как cap — степень двойки, быстрый остаток от деления делается через
  // битовое И (&)
  usize mask = map->cap - 1;
  usize idx = (usize)hash_str8_fnv1a(key) & mask;

  while (map->entries[idx].occupied) {
    // Если ключ уже есть — просто обновляем значение
    if (str8_eq(map->entries[idx].key, key)) {
      map->entries[idx].value = value;
      return true;
    }
    idx = (idx + 1) & mask;
  }

  // Копируем саму строку ключа в арену, чтобы таблица владела ею безопасно
  u8 *key_copy = mem_arena_push(arena, key.len);
  if (key_copy == NULL) {
    return false;
  }
  memcpy(key_copy, key.data, key.len);

  map->entries[idx].key = (str8){.data = key_copy, .len = key.len};
  map->entries[idx].value = value;
  map->entries[idx].occupied = true;
  map->count++;

  return true;
}

bool hash_map_get(const hash_map *map, str8 key, u64 *out_value) {
  if (map == NULL || map->entries == NULL || key.len == 0) {
    return false;
  }

  usize mask = map->cap - 1;
  usize idx = (usize)hash_str8_fnv1a(key) & mask;
  usize start_idx = idx;

  while (map->entries[idx].occupied) {
    if (str8_eq(map->entries[idx].key, key)) {
      if (out_value != NULL) {
        *out_value = map->entries[idx].value;
      }
      return true;
    }
    idx = (idx + 1) & mask;
    if (idx == start_idx) {
      break; // защита от бесконечного цикла, если таблица забита на 100%
    }
  }

  return false;
}

void hash_map_clear(hash_map *map) {
  if (map == NULL || map->entries == NULL) {
    return;
  }
  memset(map->entries, 0, sizeof(hash_entry) * map->cap);
  map->count = 0;
}
