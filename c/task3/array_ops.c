#include "array_ops.h"
#include "array.h"

SArray *foreach (SArray *array, void (*F)(ARRAY_ITEM)) {
  for (size_t i = 0; i < array->len; i++) {
    F(array->data[i]);
  }
  return array;
}

SArray *map_mut(SArray *array, ARRAY_ITEM (*F)(ARRAY_ITEM)) {
  for (size_t i = 0; i < array->len; i++) {
    array->data[i] = F(array->data[i]);
  }
  return array;
}

SArray *map(SArray *in, ARRAY_ITEM (*F)(ARRAY_ITEM)) {
  SArray *out = array_new(in->len);

  // если выделение памяти не удалось, выходим
  if (out == NULL) {
    return NULL;
  }

  for (size_t i = 0; i < in->len; i++) {
    out->data[i] = F(in->data[i]);
  }
  return out;
}

ARRAY_ITEM foldl(SArray *array, ARRAY_ITEM acc,
                 ARRAY_ITEM (*F)(ARRAY_ITEM acc, ARRAY_ITEM item)) {
  for (size_t i = 0; i < array->len; i++) {
    acc = F(acc, array->data[i]);
  }
  return acc;
}

SArray *apply_n_times(SArray *array, size_t n, ARRAY_ITEM (*F)(ARRAY_ITEM)) {
  for (size_t i = 0; i < array->len; i++) {
    ARRAY_ITEM item = array->data[i];
    for (size_t ni = 0; ni < n; ni++) {
      item = F(item);
    }
    array->data[i] = item;
  }
  return array;
}
