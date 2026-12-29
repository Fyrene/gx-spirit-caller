#include "duel_card_tables.h"
#include "text_scratch.h"
#include <nitro/fs.h>
#include <stdlib.h>
#include <string.h>
extern char gCardRubyIndexPath[], gCardRubyNamesPath[];
extern int File_Read(void *, void *, int);

/* The original reader uses the first 512 bytes of the shared scratch area. */
static void read_range(char *path, int offset, void *out, int len) {
    _Alignas(8) uint8_t file[0x48];
    FS_InitFile(file);
    if (!FS_OpenFile(file, path) || !FS_SeekFile(file, offset, 0) || File_Read(file, out, len) != len ||
        !FS_CloseFile(file))
        abort();
}
char *Card_GetRubyName(int id) {
    char *name = (char *)gTextReadBuffer;
    if (gCardData->language)
        return Card_GetName(id);
    int *offsets = gTextReadBuffer;
    read_range(gCardRubyIndexPath, Card_GetIndex(id) * 8, offsets, 3 * sizeof *offsets);
    uint32_t len = (uint32_t)offsets[2] - (uint32_t)offsets[0];
    if (offsets[0] < 0 || !len || len > 512)
        abort();
    read_range(gCardRubyNamesPath, offsets[0], name, len);
    if (!memchr(name, 0, len))
        abort();
    return name;
}
