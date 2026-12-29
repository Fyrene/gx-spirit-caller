#include "game/ov006_core.h"
#include <string.h>

int Array_RemoveAdjacentDuplicates(void *list, u16 count, int size, int (*compare)(const void *, const void *)) {
    char *base = list;
    int j;
    int i;
    for (i = 0; i < count - 1; ) {
        int offset = size * i;
        if (compare(base + i * size, base + (offset + size)) == 0) {
            for (j = i + 1; j < count - 1; j++) {
                int srcOffset = size * j;
                memcpy(base + j * size, base + srcOffset + size, size);
            }
            count--;
        } else {
            i++;
        }
    }
    return count;
}
