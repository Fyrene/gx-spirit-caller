/* The picture index belongs to the work slot supplied by the caller.
 * Card_ReadText shares the original scratch buffer with the deck reader. */
#include "card_assets.h"
#include <nitro/fs.h>
#include <nitro/os_cache.h>
#include <stdlib.h>

extern char gCardDescPath[], gMonsterPictureIndexPath[];
extern int LocalizedFile_Open(void *, const char *);
extern int File_Read(void *, void *, int);
#include "pc/text_scratch.h"
static void **picture_slot;
DuelCardTables duelCardWork;
void *duelPictureIndex;

void MonsterPicture_SetWork(void **slot)
{
    picture_slot = slot;
    *slot = NULL;
}

void MonsterPicture_LoadIndex(void)
{
    void *index;
    MonsterPicture_FreeIndex();
    index = File_Load(gMonsterPictureIndexPath, 4, 0);
    *picture_slot = index;
}

void MonsterPicture_FreeIndex(void)
{
    if (*picture_slot) {
        Memory_FreeBlock(*picture_slot);
        *picture_slot = NULL;
    }
}

void *Card_ReadText(int id)
{
    /* Opaque FS storage shared with LocalizedFile_Open. Each name record
     * holds a name offset followed by a description offset. */
    _Alignas(void *) unsigned char file[0x48];
    const int *record = &gCardData->name_offsets[2 * Card_GetIndex(id)];
    int start = record[1], end = record[3];
    if (start < 0 || end < start || (unsigned)(end - start) > sizeof gTextReadBuffer)
        abort();
    FS_InitFile(file);
    LocalizedFile_Open(file, gCardDescPath);
    FS_SeekFile(file, start, 0);
    DC_FlushRange(gTextReadBuffer, sizeof gTextReadBuffer);
    File_Read(file, gTextReadBuffer, end - start);
    FS_CloseFile(file);
    return gTextReadBuffer;
}
