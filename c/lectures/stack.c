#include <cstdio>
#include <inttypes.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "array_int.h"
#include "stack.h"
#include "valid_int.h"


struct SStack stack_create(size_t size) {
  struct SStack stack = {.count = 0, .data = array_create(size)};
  return stack;
}

void stack_destroy(struct SStack *s) { array_destroy(&s->data); }

bool stack_full(struct SStack s) { return s.count >= s.data.len; }

bool stack_empty(struct SStack s) { return s.count == 0; }

bool stack_push(struct SStack *s, int64_t value) {
  if (stack_full(*s)) {
    return false;
  }

  s->data.data[s->count] = value;
  s->count += 1;
  return true;
}

struct SValidInt64 stack_pop(struct SStack *s) {
  if (stack_empty(*s)) {
    return none_int64;
  }

  struct SValidInt64 value = some_int64(s->data.data[s->count]);
  s->count -= 1;
  return value;
}

void stack_print(struct SStack s) {
  if (stack_empty(s)) {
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
