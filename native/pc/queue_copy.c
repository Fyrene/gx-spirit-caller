#include "commands/screen.h"
#include <stdlib.h>
#include <string.h>

/* 02094688 accepts byte counts, including unaligned ends and six-byte link payloads. */
void func_ov002_0229cd70(void *dst,const void *src,int bytes)
{
    if (bytes<0) abort();
    if (bytes) memmove(dst,src,(size_t)bytes);
}
