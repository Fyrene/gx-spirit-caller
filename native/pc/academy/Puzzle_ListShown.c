#include <nitro/mi.h>

typedef struct Entry {
    int unk0;
    int next;
    int unk8;
    int locked;
    int requirement;
    int unk14;
    int unk18;
} Entry;
typedef struct Resource {
    int unk0;
    unsigned int count;
    int unk8;
    Entry entries[];
} Resource;
#include "game/scene2d.h"
#include <stdlib.h>
extern char data_020c3f70[];
#include "resources.h"
extern void Task_Invoke(void *p);

void Puzzle_ListShown(int *out)
{
    Resource *resource;
    int i;
    Entry *entry;
    int ready;
    int level;
    int id;
    int word;
    unsigned bit;

    resource = File_Load(data_020c3f70, 4, 0);
    if (duel_block_length(resource) < sizeof *resource || resource->count > 64 ||
        duel_block_length(resource) < sizeof *resource + (resource->count + 1) * sizeof(Entry))
        abort();
    Copy32(gSave.puzzlesShown, out, 8);
    entry = resource->entries + 1;
    for (i = 1; i <= (int)resource->count; i++) {
        id = (unsigned short)entry->requirement;
        level = (unsigned short)(entry->requirement >> 16);
        ready = 0;
        word = id >> 5;
        if (word >= 2) abort();
        bit = 1u << (id & 31);
        if (entry->locked == 0) {
            if (gSave.puzzlesShown[word] & bit) {
                entry++;
                continue;
            }
            /* out[word] as a byte offset: the indexed form does not match. */
            if (*(int *)((char *)out + word * 4) & bit) {
                entry++;
                continue;
            }
            switch (level) {
            case 0: ready = 1; break;
            default: if (gSave.level >= level + 1) ready = 1; break;
            }
            if (ready == 1) *(int *)((char *)out + word * 4) |= bit;
        }
        entry++;
    }
    Task_Invoke(resource);
}
