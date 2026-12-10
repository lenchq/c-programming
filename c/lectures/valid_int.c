#include "valid_int.h"
#include <stdbool.h>
#include <stdint.h>

const struct SValidInt64 none_int64 = {
    .value = 0,
    .valid = false,
};

struct SValidInt64 some_int64(int64_t i) {
  struct SValidInt64 valid_int64 = {
      .value = i,
      .valid = true,
  };
  return valid_int64;
}
