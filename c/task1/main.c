#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

// функция для удобного вывода массива
void println_array(int *arr, size_t len) {
  printf("%zu {", len);

  for (size_t i = 0; i < len; i++) {
    printf(" %d", arr[i]);
  }
  printf(" }\n");
}

// сортировка пузырьком, O(N^2)
void bubble_sort(int *arr, size_t len) {
  for (size_t end = len; end > 1; end--) {
    bool swapped = false;
    for (size_t j = 1; j < end; j++) {
      if (arr[j - 1] > arr[j]) {
        // swap(arr[i], arr[j])
        int t = arr[j - 1];
        arr[j - 1] = arr[j];
        arr[j] = t;
        swapped = true;
      }
    }

    if (!swapped) {
      break;
    }
  }
}

// работает только с отсортированными массивами, O(N)
bool sorted_uniq(int *sorted_input, size_t sorted_input_len, int *output,
                 size_t *output_len) {
  if (sorted_input_len == 0) {
    return false;
  }
  // длина массива уникальных элементов
  *output_len = 0;

  // проходим по отсортированному массиву, отсеиваем числа идущие подряд
  for (size_t i = 0; i < sorted_input_len; i++) {
    if (i == 0 || sorted_input[i - 1] != sorted_input[i]) {
      output[*output_len] = sorted_input[i];
      (*output_len)++;
    }
  }

  return true;
}

int main(void) {
  // задаем массив
  int a[] = {67, 67, 67, 67, 67, 69, 69, 3,  2,  8,
             5,  1,  2,  9,  0,  -1, 20, 67, 67, 67};
  size_t len = sizeof(a) / sizeof(int);

  printf("input:\n");
  println_array(a, len);

  // сортируем
  bubble_sort(a, len);
  printf("sorted:\n");
  println_array(a, len);

  // выделяем память под результат
  size_t uniq_len = 0;
  int *uniq_arr = malloc(len * sizeof(int));
  // берем уникальные
  sorted_uniq(a, len, uniq_arr, &uniq_len);
  printf("uniq:\n");
  println_array(uniq_arr, uniq_len);
  free(uniq_arr);
}
