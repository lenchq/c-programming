#include "array.h"

#include "io.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>

struct SArrayInt array_create(size_t len) {
  struct SArrayInt array = {
      .len = len,
      .data = malloc(len * sizeof(int64_t))
  };
  return array
}

void array_destroy(struct SArrayInt *array) {
  free(array->data);
  array->data = NULL;
  array->len = 0;
}

static bool read_array(struct SArrayInt *array) {
  size_t len;

  *array = array_create(len);
  if (array->len != len) {
    return false;
  }

  for (size_t i = 0; i < len; i++) {
    struct SValidInt64 value = read_int64();
    if (!value.valid) {
      array_destroy(array);
      return false;
    }
    array->data[i] = value.value;
  }
  return true;
}

int64_t *array_int_read(size_t *size) {
  struct SArrayInt array;
  if (!read_array(&array)) {
    *size = 0;
    return NULL;
  }
  *size = array.len;
  return array.data;
}

void array_int_free(int64_t *array) { free(array); }

void array_int_print(int64_t *array, size_t len) {
  printf("[%zu] { ", len);
  for (size_t i = 0; i < len; i++) {
    printf("%" PRId64 " ", array[i]);
  }
  printf("}\n");
}

int64_t **marray_read(size_t *rows, size_t **sizes) {
  *rows = 0;
  *sizes = NULL;

  size_t count;
  if (!read_size_checked(&count) || count == 0 ||
      count > SIZE_MAX / sizeof(int64_t *) ||
      count > SIZE_MAX / sizeof(size_t)) {
    return NULL;
  }

  int64_t **data = malloc(count * sizeof(*data));
  if (data == NULL) {
    return NULL;
  }
  size_t *lengths = malloc(count * sizeof(*lengths));
  if (lengths == NULL) {
    free(data);
    return NULL;
  }

  for (size_t i = 0; i < count; i++) {
    struct SArrayInt row;
    if (!read_array(&row)) {
      marray_free(data, i);
      free(lengths);
      return NULL;
    }
    data[i] = row.data;
    lengths[i] = row.len;
  }

  *rows = count;
  *sizes = lengths;
  return data;
}

void marray_print(int64_t **marray, size_t *sizes, size_t rows) {
  for (size_t i = 0; i < rows; i++) {
    array_int_print(marray[i], sizes[i]);
  }
}

void marray_free(int64_t **marray, size_t rows) {
  for (size_t i = 0; i < rows; i++) {
    free(marray[i]);
  }
  free(marray);
}