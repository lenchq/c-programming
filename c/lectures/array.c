#include "array.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

struct SArrayInt array_create(size_t len) {
  if (len > SIZE_MAX / sizeof(int64_t)) {
    return (struct SArrayInt){0};
  }

  // Даже пустой массив получает буфер, чтобы NULL означал ошибку.
  int64_t *data = malloc((len == 0 ? 1 : len) * sizeof(*data));
  if (data == NULL) {
    return (struct SArrayInt){0};
  }
  return (struct SArrayInt){.len = len, .data = data};
}

void array_destroy(struct SArrayInt *array) {
  if (array == NULL) {
    return;
  }
  free(array->data);
  array->data = NULL;
  array->len = 0;
}

int64_t *array_int_read(size_t *size) {
  if (size == NULL) {
    return NULL;
  }

  *size = 0;
  struct SArrayInt array = array_create(read_size());
  if (array.data == NULL) {
    return NULL;
  }

  for (size_t i = 0; i < array.len; i++) {
    struct SValidInt64 value = read_int64();
    if (!value.valid) {
      array_destroy(&array);
      return NULL;
    }
    array.data[i] = value.value;
  }
  *size = array.len;
  return array.data;
}

void array_int_free(int64_t *array) { free(array); }

void array_int_print(int64_t *array, size_t len) {
  if (array == NULL) {
    return;
  }
  printf("[%zu] { ", len);
  for (size_t i = 0; i < len; i++) {
    printf("%" PRId64 " ", array[i]);
  }
  printf("}\n");
}

int64_t **marray_read(size_t *rows, size_t **sizes) {
  if (rows == NULL || sizes == NULL) {
    return NULL;
  }

  *rows = 0;
  *sizes = NULL;
  size_t count = read_size();
  if (count == 0 || count > SIZE_MAX / sizeof(int64_t *) ||
      count > SIZE_MAX / sizeof(size_t)) {
    return NULL;
  }

  int64_t **array = malloc(count * sizeof(*array));
  if (array == NULL) {
    return NULL;
  }

  size_t *lengths = malloc(count * sizeof(*lengths));
  if (lengths == NULL) {
    free(array);
    return NULL;
  }

  for (size_t i = 0; i < count; i++) {
    array[i] = array_int_read(&lengths[i]);
    if (array[i] == NULL) {
      marray_free(array, i);
      free(lengths);
      return NULL;
    }
  }

  *rows = count;
  *sizes = lengths;
  return array;
}

void marray_print(int64_t **marray, size_t *sizes, size_t rows) {
  if (marray == NULL || sizes == NULL) {
    return;
  }
  for (size_t i = 0; i < rows; i++) {
    array_int_print(marray[i], sizes[i]);
  }
}

void marray_free(int64_t **marray, size_t rows) {
  if (marray == NULL) {
    return;
  }
  for (size_t i = 0; i < rows; i++) {
    array_int_free(marray[i]);
  }
  free(marray);
}
