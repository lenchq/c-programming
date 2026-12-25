#include "array.h"

SArray *array_new(size_t len) {
  if (len > SIZE_MAX / sizeof(ARRAY_ITEM)) {
    return NULL;
  }

  SArray *array = (SArray *)malloc(sizeof(SArray));
  // если выделени памяти не удалось, выходим
  if (array == NULL) {
    return NULL;
  }

  array->data = (ARRAY_ITEM *)malloc(len * sizeof(ARRAY_ITEM));
  // если выделение памяти не удалось, очищаем SArray и выходим
  if (array->data == NULL) {
    free(array);
    return NULL;
  }

  array->len = len;
  return array;
}
void array_drop(SArray *array) {
  // из-за разыменования при NULL аргументе ничего не делаем
  if (array == NULL)
    return;
  free(array->data);
  free(array);
}
