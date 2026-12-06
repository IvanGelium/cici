#pragma once
#include "base.h"
#include "engine/arena.h"

typedef struct {
  u8 *data;
  usize len;
} str8;

#define STR8(lit) (Str8){.data = (u8 *)(lit), .len = sizeof(lit) - 1}

str8 str8_from_cstr(const char *cstr);
bool str8_eq(str8 a, str8 b);
str8 str8_substr(str8 s, usize start, usize end);
str8 str8_concat(mem_arena *mac, str8 a, str8 b);
str8 str8_pushf(mem_arena *mac, const char *fmt, ...);