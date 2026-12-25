// main.c
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// 14) Создать функцию с параметром const void* на динамический массив int8_t
//  и размером, которая выводит содержимое.
void print_int8(const void *arr, size_t len) {
  if (arr == NULL) {
    return;
  }

  const int8_t *int8_arr = (const int8_t *)arr;

  printf("[%zu] { ", len);
  for (size_t i = 0; i < len; i++) {
    printf("%d ", int8_arr[i]);
  }
  printf("}\n");
}

int main() {
  int8_t *arr_ptr = malloc(5 * sizeof(int8_t));
  if (arr_ptr == NULL) {
    // не удалось выделить память
    return 1;
  }
  arr_ptr[0] = INT8_C(1);
  arr_ptr[1] = INT8_C(2);
  arr_ptr[2] = INT8_C(3);
  arr_ptr[3] = INT8_C(4);
  arr_ptr[4] = INT8_C(5);

  const void *unknown_arr = arr_ptr;

  print_int8(unknown_arr, 5);

  free(arr_ptr);

  return 0;
}
