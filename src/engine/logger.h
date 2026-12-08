#pragma once
#include <stdbool.h>
#include <stddef.h>

// Базовые функции
void log_print(const char *fmt, ...);
void log_clear(void);
int log_get_count(void);
const char *log_get_line(int index);

typedef enum {
  LOG_ARG_INT,
  LOG_ARG_UINT,
  LOG_ARG_FLOAT,
  LOG_ARG_BOOL,
  LOG_ARG_STR,
  LOG_ARG_PTR,
  LOG_ARG_ARRAY,
  LOG_ARG_UNKNOWN
} LogArgType;

typedef enum {
  LOG_ELEM_INT,
  LOG_ELEM_UINT,
  LOG_ELEM_FLOAT,
  LOG_ELEM_BOOL
} LogElemType;

typedef struct {
  LogArgType type;
  union {
    long long i;
    unsigned long long u;
    double f;
    bool b;
    const char *s;
    const void *p;
    struct {
      const void *ptr;
      size_t len;
      LogElemType elem_type;
      size_t elem_size;
    } arr;
  } val;
} LogArg;

static inline LogArg _log_arg_i(long long v) {
  return (LogArg){.type = LOG_ARG_INT, .val.i = v};
}
static inline LogArg _log_arg_u(unsigned long long v) {
  return (LogArg){.type = LOG_ARG_UINT, .val.u = v};
}
static inline LogArg _log_arg_f32(float v) {
  return (LogArg){.type = LOG_ARG_FLOAT, .val.f = (double)v};
}
static inline LogArg _log_arg_f64(double v) {
  return (LogArg){.type = LOG_ARG_FLOAT, .val.f = v};
}
static inline LogArg _log_arg_b(bool v) {
  return (LogArg){.type = LOG_ARG_BOOL, .val.b = v};
}
static inline LogArg _log_arg_s(const char *v) {
  return (LogArg){.type = LOG_ARG_STR, .val.s = v};
}
static inline LogArg _log_arg_p(const void *v) {
  return (LogArg){.type = LOG_ARG_PTR, .val.p = v};
}
static inline LogArg _log_arg_unk(void) {
  return (LogArg){.type = LOG_ARG_UNKNOWN};
}
static inline LogArg _log_arg_pass(LogArg v) { return v; }

static inline LogArg _log_make_arr(const void *ptr, size_t len, LogElemType et,
                                   size_t es) {
  LogArg a = {.type = LOG_ARG_ARRAY};
  a.val.arr.ptr = ptr;
  a.val.arr.len = len;
  a.val.arr.elem_type = et;
  a.val.arr.elem_size = es;
  return a;
}

#define _LOG_ELEM_TYPE(x)                                                      \
  _Generic((x),                                                                \
      bool: LOG_ELEM_BOOL,                                                     \
      char: LOG_ELEM_INT,                                                      \
      signed char: LOG_ELEM_INT,                                               \
      short: LOG_ELEM_INT,                                                     \
      int: LOG_ELEM_INT,                                                       \
      long: LOG_ELEM_INT,                                                      \
      long long: LOG_ELEM_INT,                                                 \
      unsigned char: LOG_ELEM_UINT,                                            \
      unsigned short: LOG_ELEM_UINT,                                           \
      unsigned int: LOG_ELEM_UINT,                                             \
      unsigned long: LOG_ELEM_UINT,                                            \
      unsigned long long: LOG_ELEM_UINT,                                       \
      float: LOG_ELEM_FLOAT,                                                   \
      double: LOG_ELEM_FLOAT,                                                  \
      default: LOG_ELEM_INT)

#define _LOG_PACK_ONE(x)                                                       \
  _Generic((x),                                                                \
      LogArg: _log_arg_pass,                                                   \
      bool: _log_arg_b,                                                        \
      char: _log_arg_i,                                                        \
      signed char: _log_arg_i,                                                 \
      short: _log_arg_i,                                                       \
      int: _log_arg_i,                                                         \
      long: _log_arg_i,                                                        \
      long long: _log_arg_i,                                                   \
      unsigned char: _log_arg_u,                                               \
      unsigned short: _log_arg_u,                                              \
      unsigned int: _log_arg_u,                                                \
      unsigned long: _log_arg_u,                                               \
      unsigned long long: _log_arg_u,                                          \
      float: _log_arg_f32,                                                     \
      double: _log_arg_f64,                                                    \
      char *: _log_arg_s,                                                      \
      const char *: _log_arg_s,                                                \
      void *: _log_arg_p,                                                      \
      const void *: _log_arg_p,                                                \
      default: _log_arg_unk)(x)

#define log_arr(ptr, count)                                                    \
  _log_make_arr((ptr), (count), _LOG_ELEM_TYPE(*(ptr)), sizeof(*(ptr)))

#define log_c_arr(arr) log_arr((arr), sizeof(arr) / sizeof((arr)[0]))

#define _LOG_FE_1(M, x) M(x)
#define _LOG_FE_2(M, x, ...) M(x), _LOG_FE_1(M, __VA_ARGS__)
#define _LOG_FE_3(M, x, ...) M(x), _LOG_FE_2(M, __VA_ARGS__)
#define _LOG_FE_4(M, x, ...) M(x), _LOG_FE_3(M, __VA_ARGS__)
#define _LOG_FE_5(M, x, ...) M(x), _LOG_FE_4(M, __VA_ARGS__)
#define _LOG_FE_6(M, x, ...) M(x), _LOG_FE_5(M, __VA_ARGS__)
#define _LOG_FE_7(M, x, ...) M(x), _LOG_FE_6(M, __VA_ARGS__)
#define _LOG_FE_8(M, x, ...) M(x), _LOG_FE_7(M, __VA_ARGS__)
#define _LOG_FE_9(M, x, ...) M(x), _LOG_FE_8(M, __VA_ARGS__)
#define _LOG_FE_10(M, x, ...) M(x), _LOG_FE_9(M, __VA_ARGS__)
#define _LOG_FE_11(M, x, ...) M(x), _LOG_FE_10(M, __VA_ARGS__)
#define _LOG_FE_12(M, x, ...) M(x), _LOG_FE_11(M, __VA_ARGS__)

#define _LOG_GET_MACRO(_1, _2, _3, _4, _5, _6, _7, _8, _9, _10, _11, _12,      \
                       NAME, ...)                                              \
  NAME
#define _LOG_FOR_EACH(M, ...)                                                  \
  _LOG_GET_MACRO(__VA_ARGS__, _LOG_FE_12, _LOG_FE_11, _LOG_FE_10, _LOG_FE_9,   \
                 _LOG_FE_8, _LOG_FE_7, _LOG_FE_6, _LOG_FE_5, _LOG_FE_4,        \
                 _LOG_FE_3, _LOG_FE_2, _LOG_FE_1)(M, __VA_ARGS__)

void _log_lazy_impl(const LogArg *args, size_t count);

#define log_lazy(...)                                                          \
  do {                                                                         \
    LogArg _args[] = {_LOG_FOR_EACH(_LOG_PACK_ONE, __VA_ARGS__)};              \
    _log_lazy_impl(_args, sizeof(_args) / sizeof(_args[0]));                   \
  } while (0)
