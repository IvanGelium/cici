#pragma once
#include <stdbool.h>
#include <stdio.h>

static int g_tests_run = 0;
static int g_tests_failed = 0;
static bool g_current_test_failed = false;

#define ASSERT(cond)                                                           \
  do {                                                                         \
    if (!(cond)) {                                                             \
      printf("  [FAIL] %s:%d: %s\n", __FILE__, __LINE__, #cond);               \
      g_current_test_failed = true;                                            \
      return;                                                                  \
    }                                                                          \
  } while (0)

#define RUN_TEST(fn)                                                           \
  do {                                                                         \
    g_current_test_failed = false;                                             \
    g_tests_run++;                                                             \
    fn();                                                                      \
    if (g_current_test_failed) {                                               \
      g_tests_failed++;                                                        \
    } else {                                                                   \
      printf("  [PASS] %s\n", #fn);                                            \
    }                                                                          \
  } while (0)
