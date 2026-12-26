#include "card_text.h"
#include "duel_card_tables.h"
#include <nitro/fs.h>
#include <stdlib.h>
#include <string.h>
extern char data_020c6a24[], data_020c6a38[];
extern int File_Read(void *, void *, int);

/* The 512-byte name scratch buffer belongs to Card_GetRubyName. */
static void read_range(char *path, int offset, void *out, int len) {
    _Alignas(8) uint8_t file[0x48];
    FS_InitFile(file);
    if (!FS_OpenFile(file, path) || !FS_SeekFile(file, offset, 0) || File_Read(file, out, len) != len ||
        !FS_CloseFile(file))
        abort();
}
char *Card_GetRubyName(int id) {
    static char name[512];
    if (gCardData->language)
        return Card_GetName(id);
    uint32_t offsets[3];
    read_range(data_020c6a24, Card_GetIndex(id) * 8, offsets, sizeof offsets);
    uint32_t len = offsets[2] - offsets[0];
    if (!len || len > sizeof name)
        abort();
    read_range(data_020c6a38, offsets[0], name, len);
    if (!memchr(name, 0, len))
        abort();
    return name;
}
