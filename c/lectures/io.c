#include "io.h"
#include "valid_int.h"
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

uint64_t read_uint64(void) {
  uint64_t result;
  return scanf("%" SCNu64, &result) == 1 ? result : 0;
}

struct SValidInt64 read_int64(void) {
  int64_t result;
  return scanf("%" SCNd64, &result) == 1 ? some_int64(result) : none_int64;
}

size_t read_size(void) {
  size_t result;
  return scanf("%zu", &result) == 1 ? result : 0;
}

void print_uint64(uint64_t value) { printf("%" PRIu64, value); }
void print_int64(int64_t value) { printf("%" PRId64, value); }
void print_newline(void) { printf("\n"); }
