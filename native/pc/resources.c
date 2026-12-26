#include "resources.h"
#include "card.h"
#include "game/scene2d.h"
unsigned short Card_GetIndex(int);
#include <nitro/fs.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* NitroFS keeps decompressed animation data pinned. File_Load callers own
 * an independent, writable copy with the original heap group lifetime. */
void *duel_try_load(const char *path, int alignment, int group) {
    void *data = func_02006c0c(path, alignment, group);
    size_t length = data ? card_length(data) : 0;
    if (!length || length > INT32_MAX)
        return NULL;
    void *copy = duel_try_allocate((int)length, alignment, group);
    return copy ? memcpy(copy, data, length) : NULL;
}
void *File_Load(const char *path, int alignment, int group) {
    void *copy = duel_try_load(path, alignment, group);
    if (!copy) {
        fprintf(stderr, "Unavailable resource %s\n", path);
        abort();
    }
    return copy;
}
void *duel_file_load(const char *path, int alignment, int group) {
    return File_Load(path, alignment, group);
}
void Task_Invoke(void *block) { Task_InvokeLocked(block); }
void duel_free(void *block) { Task_InvokeLocked(block); }

int GraphicsLoad_Init(BackgroundLoad *load) {
    *load = (BackgroundLoad){.width = 32, .height = 32};
    return 0;
}

/* The base of the EUR discovery flags is within the save's card data.
 * The next BSS labels are interior references, not independent arrays. */
enum { PictureCount = 1460, MarkBase = 0xf6c - offsetof(Save, cardCounts) };
_Static_assert(MarkBase + PictureCount <= sizeof(gSave.cardCounts), "picture marks");
extern int File_Read(void *, void *, int);
void *Card_LoadSmallPicture(int id) {
    _Alignas(4) unsigned char file[0x48];
    if ((unsigned)id >= 7040)
        abort();
    int index = Card_GetIndex(id);
    if (index >= PictureCount)
        abort();
    int offset = index * 0x434 + (index ? 0x20c : 0);
    int size = index ? 0x434 : 0x640;
    FS_InitFile(file);
    if (!FS_OpenFile(file, "card/CARD_5bg26.bin") || !FS_SeekFile(file, offset, 0))
        abort();
    void *picture = Task_PostLocked(size, 4, 0);
    if (File_Read(file, picture, size) != size || !FS_CloseFile(file))
        abort();
    Card_SetMark(id, 1, 1);
    return picture;
}

/* The discovery marks also change when screen commands reveal cards. */
static u8 *card_mark(int id, int bit) {
    if ((unsigned)id >= 7040 || (unsigned)bit >= 8)
        abort();
    unsigned index = Card_GetIndex(id);
    if (index >= PictureCount)
        abort();
    return &gSave.cardCounts[MarkBase + index];
}
void Card_SetMark(int id, int bit, int enabled) {
    u8 *mark = card_mark(id, bit);
    if (enabled)
        *mark |= 1u << bit;
    else
        *mark &= ~(1u << bit);
}
int Card_HasMark(int id, int bit) {
    u8 mark = *card_mark(id, bit);
    return !!(mark & (1u << bit));
}

void Card_ClearNewMarks(void) {
    extern const int gCardTableLength;
    if (gCardTableLength != PictureCount)
        abort();
    for (int i=0;i<gCardTableLength;i++)
        gSave.cardCounts[MarkBase+i] &= ~8u;
}
