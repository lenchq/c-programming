#ifndef _ARRAY_OPS_H_
#define _ARRAY_OPS_H_

#include "array.h"

SArray *foreach (SArray *array, void (*F)(ARRAY_ITEM));

SArray *map_mut(SArray *array, ARRAY_ITEM (*F)(ARRAY_ITEM));

/// Создает новый массив. память результата освобождает вызывающий код через
/// array_drop.
SArray *map(SArray *in, ARRAY_ITEM (*F)(ARRAY_ITEM));

ARRAY_ITEM foldl(SArray *array, ARRAY_ITEM acc,
                 ARRAY_ITEM (*F)(ARRAY_ITEM acc, ARRAY_ITEM item));

/// Применяет функцию F ко всем элементам n раз
SArray *apply_n_times(SArray *array, size_t n, ARRAY_ITEM (*F)(ARRAY_ITEM));

#endif
