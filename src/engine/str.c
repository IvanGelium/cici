#include "engine/str.h"
#include "base.h"
#include "engine/arena.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

str8 str8_from_cstr(const char *cstr) {
  if (cstr == NULL) {
    return (str8){0};
  }
  str8 s = {.data = (u8 *)cstr, .len = strlen(cstr)};
  return s;
}

bool str8_eq(str8 a, str8 b) {
  if (a.len != b.len) {
    return false;
  }
  if (a.len == 0) {
    return true;
  }

  if (a.data == NULL || b.data == NULL) {
    return false;
  }

  return memcmp(a.data, b.data, a.len) == 0;
}

str8 str8_substr(str8 s, usize start, usize end) {
  if (s.data == NULL || start >= s.len || start >= end) {
    return (str8){0};
  }
  if (end > s.len) {
    end = s.len;
  }
  return (str8){.data = s.data + start, .len = end - start};
}

str8 str8_concat(mem_arena *mac, str8 a, str8 b) {
  usize total_len = a.len + b.len;
  u8 *p = mem_arena_push(mac, total_len + 1);
  if (p == NULL) {
    return (str8){0};
  }

  if (a.len > 0) {
    memcpy(p, a.data, a.len);
  }
  if (b.len > 0) {
    memcpy(p + a.len, b.data, b.len);
  }

  p[total_len] = '\0';
  return (str8){.data = p, .len = total_len};
}

str8 str8_pushf(mem_arena *mac, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);

  va_list args_copy;
  va_copy(args_copy, args);
  int needed = vsnprintf(NULL, 0, fmt, args_copy);
  va_end(args_copy);

  if (needed < 0) {
    va_end(args);
    return (str8){0};
  }

  usize len = (usize)needed;
  u8 *buf = mem_arena_push(mac, len + 1);
  if (buf == NULL) {
    va_end(args);
    return (str8){0};
  }

  vsnprintf((char *)buf, len + 1, fmt, args);
  va_end(args);

  return (str8){.data = buf, .len = len};
}
