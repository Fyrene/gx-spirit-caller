#include "card_assets.h"
#include "resources.h"
#include <nitro/fs.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "pc/text_scratch.h"
extern int File_Read(void *, void *, int);

static const char index_path[] = "bin/GAME_Indx_#.bin", text_path[] = "bin/GAME_Text_#.bin";

void GameText_Free(void) {
    if (gCardData->offsets)
        Memory_FreeBlock(gCardData->offsets);
    gCardData->offsets = NULL;
    if (gCardData->text)
        Memory_FreeBlock(gCardData->text);
    gCardData->text = NULL;
}
void GameText_Load(int language) {
    (void)language; /* '#' uses the save language, just as for CardData_Load. */
    GameText_Free();
    gCardData->offsets = File_Load(index_path, 4, 0);
    gCardData->text = File_Load(text_path, 4, 0);
}
static void read_part(const char *name, int offset, int length) {
    _Alignas(void *) unsigned char file[0x48];
    FS_InitFile(file);
    if (!card_open_localized(file, name) || !FS_SeekFile(file, offset, 0) ||
        File_Read(file, gTextReadBuffer, length) != length || !FS_CloseFile(file))
        abort();
}
char *GameText_Get(int id) {
    if (id < 0 || id > (INT_MAX - 8) / 4)
        abort();
    if (gCardData->text) {
        if ((size_t)id * 4 + 4 > duel_block_length(gCardData->offsets))
            abort();
        int offset = gCardData->offsets[id];
        if ((size_t)offset >= duel_block_length(gCardData->text))
            abort();
        return gCardData->text + offset;
    }
    read_part(index_path, 4 * id, 8);
    int start = gTextReadBuffer[0], end = gTextReadBuffer[1];
    if (start < 0 || end <= start || (unsigned)(end - start) > sizeof gTextReadBuffer)
        abort();
    read_part(text_path, start, end - start);
    if (!memchr(gTextReadBuffer, 0, end - start))
        abort();
    return (char *)gTextReadBuffer;
}
