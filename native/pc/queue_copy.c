#include "commands/screen.h"
#include <stdlib.h>
#include <string.h>

void func_ov002_0229cd70(void *dst,const void *src,int bytes)
{
    if (bytes<0 || (bytes&3)) abort();
    if (bytes) memmove(dst,src,(size_t)bytes);
}
