#include "list.h"

#include <assert.h>
#include <stdint.h>

static void test_add_front_to_empty_list(void) {
  struct SList *list = NULL;

  list_add_front(&list, 42);

  assert(list != NULL);
  assert(list->value == 42);
  assert(list->next == NULL);
  list_destroy(list);
}

static void test_add_front_to_non_empty_list(void) {
  struct SList *list = node_create(2);
  assert(list != NULL);
  list->next = node_create(3);
  assert(list->next != NULL);

  struct SList *old_head = list;
  list_add_front(&list, 1);

  assert(list != old_head);
  assert(list->value == 1);
  assert(list->next == old_head);
  assert(list->next->value == 2);
  assert(list->next->next->value == 3);
  assert(list->next->next->next == NULL);
  list_destroy(list);
}

int main(void) {
  test_add_front_to_empty_list();
  test_add_front_to_non_empty_list();
  list_add_front(NULL, 1);
  return 0;
}
