#ifndef _IO_H_
#define _IO_H_

#include <stdint.h>
#include <stddef.h>

#include "valid_int.h"


uint64_t read_uint64(void);

struct SValidInt64 read_int64(void);

size_t read_size(void);
void print_uint64( uint64_t );
void print_int64( int64_t );
void print_newline(void);


#endif
