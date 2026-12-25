#include <stdio.h>

// === ITERATOR GENERICS

typedef struct Iterator {
  int current;
  int (*next)(struct Iterator *, int *);
} Iterator;

int next(Iterator *iter, int *value) {
  Iterator *i = iter;
  return i->next(i, value);
}

// === RANGE ===

typedef struct RangeIterator {
  Iterator super;
  int end;
  int step;
} RangeIterator;

int _range_next(Iterator *iter, int *value) {
  RangeIterator *range_iter = (RangeIterator *)iter;

  range_iter->super.current += range_iter->step;
  *value = range_iter->super.current;

  return range_iter->super.current < range_iter->end;
}

RangeIterator make_range(int start, int end, int step) {
  RangeIterator iter = {
      .super.current = start,
      .super.next = _range_next,
      .end = end,
      .step = step,
  };

  return iter;
}

// === REPEAT ===
typedef struct RepeatIterator {
  Iterator super;
  int count;
  int total;
} RepeatIterator;

int _repeat_next(Iterator *iter, int *value) {
  RepeatIterator *repeat_iter = (RepeatIterator *)iter;

  repeat_iter->count += 1;
  *value = repeat_iter->super.current;

  return repeat_iter->count <= repeat_iter->total;
}

RepeatIterator make_repeat(int value, int count) {
  RepeatIterator iter = {
      .super.current = value,
      .super.next = _repeat_next,
      .count = 0,
      .total = count,
  };

  return iter;
}

// === MAIN ===

int main(void) {
  auto range = make_range(0, 10, 1);

  int value;
  while (next(&range, &value)) {
    printf("%d\n", value);
  }

  auto repeat = make_repeat(67, 10);

  while (next(&repeat, &value)) {
    printf("%d\n", value);
  }
}
