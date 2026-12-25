#ifndef STACK_H
#define STACK_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "array.h"
#include "valid_int.h"

struct SStack {
  size_t count;
  struct SArrayInt data;
};

struct SStack stack_create( size_t size );
void stack_destroy( struct SStack* s );
bool stack_full( struct SStack s);
bool stack_empty( struct SStack s);

bool stack_push( struct SStack* s, int64_t value );
struct SValidInt64 stack_pop( struct SStack* s );
void stack_print( struct SStack s );

#endif
