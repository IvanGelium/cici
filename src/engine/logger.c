#include "logger.h"
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define LOG_MAX_LINES 256
#define LOG_MAX_LEN 256

static struct {
  char lines[LOG_MAX_LINES][LOG_MAX_LEN];
  int head;  // Индекс самой старой записи
  int count; // Текущее количество строк
} state = {0};

void log_print(const char *fmt, ...) {
  int write_idx = (state.head + state.count) % LOG_MAX_LINES;

  va_list args;
  va_start(args, fmt);
  vsnprintf(state.lines[write_idx], LOG_MAX_LEN, fmt, args);
  va_end(args);

  // Дублируем в системный терминал для удобства при отладке
  printf("%s\n", state.lines[write_idx]);

  if (state.count < LOG_MAX_LINES) {
    state.count++;
  } else {
    state.head = (state.head + 1) % LOG_MAX_LINES;
  }
}

void log_clear(void) {
  state.head = 0;
  state.count = 0;
}

int log_get_count(void) { return state.count; }

const char *log_get_line(int index) {
  if (index < 0 || index >= state.count) {
    return "";
  }
  int actual_idx = (state.head + index) % LOG_MAX_LINES;
  return state.lines[actual_idx];
}

void _log_lazy_impl(const LogArg *args, size_t count) {
  char buffer[LOG_MAX_LEN];
  size_t offset = 0;

  for (size_t i = 0; i < count; i++) {
    if (offset >= LOG_MAX_LEN - 1)
      break;

    // Добавляем пробел между аргументами
    if (i > 0 && offset < LOG_MAX_LEN - 1) {
      buffer[offset++] = ' ';
    }

    int written = 0;
    char *dst = buffer + offset;
    size_t rem = LOG_MAX_LEN - offset;

    switch (args[i].type) {
    case LOG_ARG_INT:
      written = snprintf(dst, rem, "%lld", args[i].val.i);
      break;
    case LOG_ARG_UINT:
      written = snprintf(dst, rem, "%llu", args[i].val.u);
      break;
    case LOG_ARG_FLOAT:
      written = snprintf(dst, rem, "%.2f", args[i].val.f);
      break;
    case LOG_ARG_BOOL:
      written = snprintf(dst, rem, "%s", args[i].val.b ? "true" : "false");
      break;
    case LOG_ARG_STR:
      written =
          snprintf(dst, rem, "%s", args[i].val.s ? args[i].val.s : "(null)");
      break;
    case LOG_ARG_PTR:
      written = snprintf(dst, rem, "%p", args[i].val.p);
      break;
    case LOG_ARG_UNKNOWN:
      written = snprintf(dst, rem, "[?]");
      break;

    case LOG_ARG_ARRAY: {
      const uint8_t *base = (const uint8_t *)args[i].val.arr.ptr;
      size_t len = args[i].val.arr.len;
      size_t es = args[i].val.arr.elem_size;
      LogElemType et = args[i].val.arr.elem_type;

      if (!base) {
        written = snprintf(dst, rem, "(null)");
        break;
      }

      int w = snprintf(dst, rem, "[");
      if (w > 0) {
        offset += (size_t)w;
        dst += w;
        rem = LOG_MAX_LEN - offset;
      }

      for (size_t j = 0; j < len && rem > 1; j++) {
        if (j > 0) {
          w = snprintf(dst, rem, ", ");
          if (w > 0) {
            offset += (size_t)w;
            dst += w;
            rem = LOG_MAX_LEN - offset;
          }
        }

        const void *elem_ptr = base + j * es;
        w = 0;

        if (et == LOG_ELEM_BOOL) {
          bool v = *(const bool *)elem_ptr;
          w = snprintf(dst, rem, "%s", v ? "true" : "false");
        } else if (et == LOG_ELEM_INT) {
          long long v = 0;
          if (es == 1)
            v = *(const int8_t *)elem_ptr;
          else if (es == 2)
            v = *(const int16_t *)elem_ptr;
          else if (es == 4)
            v = *(const int32_t *)elem_ptr;
          else if (es == 8)
            v = *(const int64_t *)elem_ptr;
          w = snprintf(dst, rem, "%lld", v);
        } else if (et == LOG_ELEM_UINT) {
          unsigned long long v = 0;
          if (es == 1)
            v = *(const uint8_t *)elem_ptr;
          else if (es == 2)
            v = *(const uint16_t *)elem_ptr;
          else if (es == 4)
            v = *(const uint32_t *)elem_ptr;
          else if (es == 8)
            v = *(const uint64_t *)elem_ptr;
          w = snprintf(dst, rem, "%llu", v);
        } else if (et == LOG_ELEM_FLOAT) {
          double v = (es == 4) ? (double)(*(const float *)elem_ptr)
                               : *(const double *)elem_ptr;
          w = snprintf(dst, rem, "%.2f", v);
        }

        if (w > 0) {
          offset += (size_t)w;
          dst += w;
          rem = LOG_MAX_LEN - offset;
        }
      }

      written = snprintf(dst, rem, "]");
      break;
    }
    }

    if (written > 0) {
      offset += (size_t)written;
    }
  }

  buffer[offset < LOG_MAX_LEN ? offset : LOG_MAX_LEN - 1] = '\0';
  log_print("%s", buffer);
}