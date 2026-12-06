#include "engine/arena.c"
#include "engine/linked_list.c"
#include "test.h"
#include "test_arena.c"
#include "test_linked_list.c"

int main(void) {
  printf("=== Running Unit Tests ===\n");

  RUN_TEST(test_list_push_and_get);
  RUN_TEST(test_list_insert_and_remove);
  RUN_TEST(test_list_empty_edge_cases);

  RUN_TEST(test_mem_arena_create);
  RUN_TEST(test_mem_arena_align);

  printf("--------------------------\n");
  printf("Total: %d | Passed: %d | Failed: %d\n", g_tests_run,
         g_tests_run - g_tests_failed, g_tests_failed);

  return g_tests_failed > 0 ? 1 : 0;
}
