#include "array.h"

SArray *array_new(size_t len) {
  SArray *array = (SArray *)malloc(sizeof(SArray));
  array->data = (ARRAY_ITEM *)malloc(len * sizeof(ARRAY_ITEM));
  array->len = len;
  return array;
}
void array_drop(SArray *array) {
  free(array->data);
  free(array);
}
