#pragma once
#include "script-model.h"
#include <stddef.h>
/* The archive owns the bytes referenced by the result. Release the
 * decoded tables before freeing the underlying archive. */
const void *duel_arc_member(void *file, size_t size, const char *path, size_t *length);
Result *duel_model_open(const void *data, size_t bytes);
void duel_model_close(Result *);
int func_0200ae70(Result *);
