// #include "core/linked_list.c"
#include "base.h"
#include "core/linked_list.h"
#include "test.h"

void test_list_push_and_get(void) {
  linked_list list = linked_list_create(20);
  ASSERT(list.size == 1);
  ASSERT(linked_list_get_node(&list, 0)->value == 20);

  linked_list_pushb(&list, 30); // [20, 30]
  linked_list_pushf(&list, 10); // [10, 20, 30]

  ASSERT(list.size == 3);
  ASSERT(linked_list_get_node(&list, 0)->value == 10);
  ASSERT(linked_list_get_node(&list, 1)->value == 20);
  ASSERT(linked_list_get_node(&list, 2)->value == 30);

  ASSERT(linked_list_get_node(&list, -1)->value == 30);

  while (list.size > 0) {
    linked_list_popb(&list);
  }
  ASSERT(list.entry_node == NULL);
}

void test_list_insert_and_remove(void) {
  linked_list list = linked_list_create(10);
  linked_list_pushb(&list, 30); // [10, 30]

  // Вставляем 20 на индекс 1 -> [10, 20, 30]
  linked_list_insert(&list, 1, 20);
  ASSERT(list.size == 3);

  struct {
    isize index;
    i32 expected;
  } cases[] = {
      {0, 10}, {1, 20}, {2, 30}, {-1, 30}, {-2, 20},
  };

  for (usize i = 0; i < ARRAY_COUNT(cases); i++) {
    linked_list_node *node = linked_list_get_node(&list, cases[i].index);
    ASSERT(node != NULL);
    ASSERT(node->value == cases[i].expected);
  }

  // Удаляем индекс 1 -> должен вернуться 20, остаться [10, 30]
  i32 removed = linked_list_remove(&list, 1);
  ASSERT(removed == 20);
  ASSERT(list.size == 2);
  ASSERT(linked_list_get_node(&list, 0)->value == 10);
  ASSERT(linked_list_get_node(&list, 1)->value == 30);

  while (list.size > 0) {
    linked_list_popf(&list);
  }
}

// Тест 3: Граничные случаи (пустой список)
void test_list_empty_edge_cases(void) {
  linked_list empty = {0}; // size = 0, entry_node = NULL

  ASSERT(linked_list_get_node(&empty, 0) == NULL);
  ASSERT(linked_list_popb(&empty) == 0);
  ASSERT(linked_list_popf(&empty) == 0);
  ASSERT(linked_list_remove(&empty, 0) == -1);
}
