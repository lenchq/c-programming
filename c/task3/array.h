#ifndef _ARRAY_H_
#define _ARRAY_H_

#include <inttypes.h>
#include <stdlib.h>

#define ARRAY_ITEM int32_t

typedef struct {
  size_t len;
  ARRAY_ITEM *data;
} SArray;

SArray *array_new(size_t len);
void array_drop(SArray *array);

#endif
