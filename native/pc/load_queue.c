#include "script_request.h"
#include "card_assets.h"
#include "resources.h"
#include <nitro/fs.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

extern char gCardTexture16PathMarker[], gLoadQueueCard128Folder[], gMonsterPictureFolder[], gLoadQueueCardPictureDir[];
extern char gCardTexture16Path[], gCardTexture128Path[], gMiniMonsterImagePath[];
extern int gMiniMonsterCount;
extern void *duelPictureIndex;
extern int File_Read(void *, void *, int);
extern int Texture_Load(void *, int, int);
#include "sorted_array.h"

static void *read_part(const char *path, int offset, int bytes) {
    _Alignas(void *) unsigned char stream[0x48];
    FS_InitFile(stream);
    if (offset < 0 || bytes <= 0 || !FS_OpenFile(stream, path) || !FS_SeekFile(stream, offset, 0))
        abort();
    void *buf = Memory_AllocForGroup(bytes, 4, 0);
    if (File_Read(stream, buf, bytes) != bytes || !FS_CloseFile(stream))
        abort();
    return buf;
}

static int number(const char *s) {
    int id = 0;
    for (int i = 0; i < 4; i++) {
        if (s[i] < '0' || s[i] > '9')
            abort();
        id = 10 * id + s[i] - '0';
    }
    return id;
}

static void *Card_LoadTexture16(int id) {
    if (id >= 7040)
        abort();
    int index = Card_GetIndex(id);
    return read_part(gCardTexture16Path, index * 0x124 + (index ? 0x20c : 0), index ? 0x124 : 0x330);
}

void *Card_LoadTexture128(int id) {
    if (id >= 7040)
        abort();
    unsigned index = Card_GetIndex(id);
    const int *p = gCardData->pictures;
    if ((index + 2) * sizeof(int) > duel_block_length(p) || p[index] < 0 || p[index + 1] <= p[index])
        abort();
    return read_part(gCardTexture128Path, p[index], p[index + 1] - p[index]);
}

typedef struct {
    uint16_t key, base;
    uint8_t count, pad, flags[6];
} Picture;
_Static_assert(sizeof(Picture) == 12, "EUR monmini index");
static int compare(const void *key, const void *row) {
    return ((const Picture *)key)->key - ((const Picture *)row)->key;
}
static int MonsterPicture_Find(const char *s) {
    Picture key = {.key = number(s + 9)};
    unsigned n = (uint16_t)gMiniMonsterCount;
    if (n * sizeof(Picture) > duel_block_length(duelPictureIndex))
        abort();
    int index = Array_FindSorted(&key, duelPictureIndex, n, sizeof(Picture), compare);
    if (index < 0)
        return 0;
    if ((unsigned)index >= n) {
        fprintf(stderr, "Unindexed monmini %s\n", s);
        abort();
    }
    const Picture *entry = (const Picture *)duelPictureIndex + index;
    int flags = (s[14] != 'a') << 6;
    flags |= (s[15] == 'f' ? 0 : s[15] == 'b' ? 1 : 2) << 4;
    flags |= (s[16] >= '0' && s[16] <= '3' ? s[16] - '0' : 4) << 1;
    flags |= s[17] == 'd';
    if (entry->count > sizeof entry->flags)
        abort();
    for (unsigned i = 0; i < entry->count; i++)
        if (entry->flags[i] == flags)
            return entry->base + i;
    return entry->base;
}

static void *load(Request *e) {
    const char *name = (const char *)e->name;
    if (!memchr(name, 0, sizeof e->name))
        abort();
    if (e->type == 0) {
        if (strstr(name, gCardTexture16PathMarker))
            return Card_LoadTexture16(number(name + 8));
        if (strstr(name, gLoadQueueCard128Folder))
            return Card_LoadTexture128(number(name + 9));
        if (strstr(name, gMonsterPictureFolder))
            return read_part(gMiniMonsterImagePath, MonsterPicture_Find(name) * 0x1024, 0x1024);
    } else if (e->type == 2 && strstr(name, gLoadQueueCardPictureDir))
        return Card_LoadSmallPicture(number(name + 8));
    return File_Load(name, 4, 0);
}

/* LoadQueue_Run: mode 1 can stage a read before VBlank. Mode 2 may
 * only consume staged bytes. Map the original subrecord by value so
 * storing a host pointer never overlaps the two destination fields. */
int pc_load_queue(Requests *queue, int mode) {
    if (queue->start == queue->end)
        return 0;
    Request *e = &queue->entries[queue->start];
    if (!e->data) {
        if (mode == 2)
            return 0;
        e->data = load(e);
        if (mode == 1)
            return 1;
    }
    switch (e->type) {
    case 0:
        Texture_Load(e->data, e->a, e->b);
        break;
    case 1:
    case 2: {
        pc_upload_request(e->sub, e->data);
        break;
    }
    default:
        abort();
    }
    Memory_FreeBlock(e->data);
    e->data = NULL;
    if (e->callback)
        e->callback(e->arg);
    queue->start = (queue->start + 1) % PC_REQUEST_COUNT;
    return 1;
}
