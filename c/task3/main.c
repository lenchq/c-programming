#include <inttypes.h>
#include <stdio.h>

#include "array.h"
#include "array_ops.h"

void print_item(ARRAY_ITEM i) { printf("%" PRId32 " ", i); }

ARRAY_ITEM squared(ARRAY_ITEM i) { return i * i; }

ARRAY_ITEM sum(ARRAY_ITEM a, ARRAY_ITEM b) { return a + b; }

ARRAY_ITEM add_ten(ARRAY_ITEM i) { return i + 10; }

ARRAY_ITEM double_(ARRAY_ITEM i) { return i * 2; }

int main() {
  SArray *arr = array_new(10);
  // если не удалось выделить массив, выходим с ошибкой
  if (arr == NULL) {
    return 1;
  }

  arr->data[0] = 1;
  arr->data[1] = 2;
  arr->data[2] = 3;
  arr->data[3] = 4;
  arr->data[4] = 5;
  arr->data[5] = 6;
  arr->data[6] = 7;
  arr->data[7] = 8;
  arr->data[8] = 9;
  arr->data[9] = 10;

  // foreach
  printf("foreach:\n");
  foreach(arr, print_item);

  // map_mut:
  // возвести в квадрат все элементы
  // 1 2 3 -> 1 4 9
  printf("\nmap_mut:\n");
  map_mut(arr, squared);
  foreach(arr, print_item);

  // foldl:
  printf("\nfoldl:\n");
  // посчитать сумму элементов
  print_item(
    foldl(arr, 0, sum)
  );

  // map:
  // добавить 10 каждому элементу
  printf("\nmap:\n");
  SArray *mapped = map(arr, add_ten);
  // если не удалось выделить массив, выходим с ошибкой
  if (mapped == NULL) {
    array_drop(arr);
    return 1;
  }

  foreach(mapped, print_item);
  array_drop(mapped);

  printf("\napply_n_times:\n");
  // apply_n_times:
  foreach(
    apply_n_times(arr, 3, double_),
    print_item
  );

  array_drop(arr);

  return 0;
}
