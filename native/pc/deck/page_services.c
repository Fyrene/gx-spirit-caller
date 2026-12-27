#include "game/ov006_core.h"
#include <string.h>

typedef struct Header Header;
typedef struct Block Block;
extern Block *GraphicsFile_FindBlock(Header *, u32);

u16 *GraphicsFile_GetPalette(void *file) {
    Block *block = GraphicsFile_FindBlock(file, 0x50414c54u);
    return block ? (u16 *)((u8 *)block + 12) : NULL;
}

/* src/main/Memory_Init.c, String_Find. */
int String_Find(const char *text, const char *pattern)
{
    int length = (int)strlen(pattern);
    int size = (int)strlen(text);
    int i;
    for (i = 0; i < size - length + 1; i++) {
        if (pattern[0] == text[i]) {
            int j;
            int different = 0;
            for (j = 0; j < length; j++) {
                if (text[i + j] != pattern[j]) {
                    different = 1;
                    break;
                }
            }
            if (different == 0)
                return i;
        }
    }
    return -1;
}
