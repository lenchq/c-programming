#include "stack.h"

#include <inttypes.h>
#include <stdio.h>

struct SStack stack_create(size_t size) {
  struct SStack stack = {.count = 0, .data = array_create(size)};
  return stack;
}

void stack_destroy(struct SStack *s) {
  if (s == NULL) {
    return;
  }
  array_destroy(&s->data);
  s->count = 0;
}

bool stack_full(struct SStack s) {
  return s.data.data == NULL || s.count >= s.data.len;
}

bool stack_empty(struct SStack s) { return s.count == 0; }

bool stack_push(struct SStack *s, int64_t value) {
  if (s == NULL || stack_full(*s)) {
    return false;
  }

  s->data.data[s->count] = value;
  s->count += 1;
  return true;
}

struct SValidInt64 stack_pop(struct SStack *s) {
  if (s == NULL || s->data.data == NULL || stack_empty(*s)) {
    return none_int64;
  }

  s->count -= 1;
  return some_int64(s->data.data[s->count]);
}

void stack_print(struct SStack s) {
  if (s.data.data == NULL || stack_empty(s)) {
    printf("(empty)");
    return;
  }

  for (size_t i = 0; i < s.count; i++) {
    printf("%" PRId64, s.data.data[i]);
    if (i + 1 < s.count) {
      printf(" -> ");
    }
  }
  printf("\n");
}
