#include "list.h"
#include "valid_int.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

struct SList *node_create(int64_t value) {
  struct SList *l = malloc(sizeof(*l));
  if (l == NULL) {
    return NULL;
  }
  l->value = value;
  l->next = NULL;
  return l;
}

void list_destroy(struct SList *list) {
  while (list != NULL) {
    struct SList *next = list->next;
    free(list);
    list = next;
  }
}

void list_add_front(struct SList **list, int64_t value) {
  if (list == NULL) {
    return;
  }

  struct SList *node = node_create(value);
  if (node == NULL) {
    return;
  }
  node->next = *list;
  *list = node;
}

struct SList *list_last(struct SList *list) {
  while (list != NULL && list->next != NULL) {
    list = list->next;
  }
  return list;
}

void list_add_back(struct SList **list, int64_t value) {
  if (list == NULL) {
    return;
  }
  while (*list != NULL) {
    list = &(*list)->next;
  }
  *list = node_create(value);
}

size_t list_length(struct SList const *list) {
  size_t length = 0;
  while (list != NULL) {
    length += 1;
    list = list->next;
  }
  return length;
}

struct SList *list_node_at(struct SList *list, size_t idx) {
  while (list != NULL && idx > 0) {
    list = list->next;
    idx -= 1;
  }
  return list;
}

struct SValidInt64 list_at(struct SList *list, size_t idx) {
  struct SList *node = list_node_at(list, idx);
  if (node == NULL) {
    return none_int64;
  } else {
    return some_int64(node->value);
  }
}

struct SList *list_reverse(const struct SList *list) {
  struct SList *reversed = NULL;
  while (list != NULL) {
    struct SList *node = node_create(list->value);
    if (node == NULL) {
      list_destroy(reversed);
      return NULL;
    }
    node->next = reversed;
    reversed = node;
    list = list->next;
  }
  return reversed;
}

void list_print(const struct SList *list) {
  if (list == NULL) {
    puts("(empty)");
    return;
  }

  while (list != NULL) {
    printf("%" PRId64, list->value);
    list = list->next;
    if (list != NULL) {
      printf(" -> ");
    }
  }
  putchar('\n');
}

#ifdef LIST_TEST
#include <assert.h>

static void test_node_create_and_destroy(void) {
  struct SList *node = node_create(42);
  assert(node != NULL);
  assert(node->value == 42);
  assert(node->next == NULL);
  list_destroy(node);
  list_destroy(NULL);
}

static void test_add_front_and_back(void) {
  struct SList *list = NULL;
  list_add_front(&list, 2);
  list_add_front(&list, 1);
  list_add_back(&list, 3);
  list_add_back(&list, 4);

  assert(list_length(list) == 4);
  assert(list->value == 1);
  assert(list->next->value == 2);
  assert(list->next->next->value == 3);
  assert(list_last(list)->value == 4);
  assert(list_last(NULL) == NULL);

  list_add_front(NULL, 0);
  list_add_back(NULL, 0);
  list_destroy(list);
}

static void test_length_and_indexing(void) {
  struct SList *list = NULL;
  assert(list_length(NULL) == 0);
  assert(list_node_at(NULL, 0) == NULL);
  assert(!list_at(NULL, 0).valid);

  list_add_back(&list, 10);
  list_add_back(&list, 20);
  list_add_back(&list, 30);
  assert(list_length(list) == 3);
  assert(list_node_at(list, 1)->value == 20);
  assert(list_node_at(list, 3) == NULL);
  assert(list_at(list, 0).valid && list_at(list, 0).value == 10);
  assert(list_at(list, 2).valid && list_at(list, 2).value == 30);
  assert(!list_at(list, 3).valid);
  list_destroy(list);
}

static void test_reverse_and_print(void) {
  struct SList *list = NULL;
  list_add_back(&list, 1);
  list_add_back(&list, 2);
  list_add_back(&list, 3);

  struct SList *reversed = list_reverse(list);
  assert(reversed != NULL);
  assert(reversed->value == 3);
  assert(reversed->next->value == 2);
  assert(reversed->next->next->value == 1);
  assert(reversed->next->next->next == NULL);
  assert(list->value == 1); /* Reverse leaves the original unchanged. */

  list_print(reversed);
  list_print(NULL);
  list_destroy(reversed);
  list_destroy(list);
}

int main(void) {
  test_node_create_and_destroy();
  test_add_front_and_back();
  test_length_and_indexing();
  test_reverse_and_print();
  puts("All list tests passed.");
  return 0;
}
#endif
