#ifndef HASHMAP_H
#define HASHMAP_H

#include "base.h"
#include "engine/arena.h"
#include "engine/str.h"

typedef struct {
  str8 key;
  u64 value;
  bool occupied;
} hash_entry;

typedef struct {
  hash_entry *entries;
  usize cap;   // всегда степень двойки (например, 64, 256, 1024)
  usize count; // сколько элементов уже занято
} hash_map;

// Создать таблицу в арене.
// min_cap автоматически округлится вверх до степени двойки (минимум 16).

hash_map hash_map_create(mem_arena *arena, usize min_cap);

// Добавить или обновить значение по ключу.
// Возвращает false, если таблица заполнена (превышен порог 75%) или кончилась
// арена.
bool hash_map_set(hash_map *map, mem_arena *arena, str8 key, u64 value);

// Найти значение по ключу.
// Если ключ найден, записывает результат в *out_value и возвращает true.
bool hash_map_get(const hash_map *map, str8 key, u64 *out_value);

// Быстро очистить таблицу (память в арене не освобождается, слоты помечаются
// свободными)
void hash_map_clear(hash_map *map);

#endif // HASHMAP_H
