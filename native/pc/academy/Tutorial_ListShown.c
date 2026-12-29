#include <nitro/mi.h>

typedef struct Entry {
    int unk0;
    int next;
    int unk8;
    int locked;
    unsigned int requirement;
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
extern char gTutorialTreePathString[];
#include "resources.h"
extern void Memory_Free(void *p);
extern int Card_HasMark(int a0, int a1);
extern unsigned int Save_IsGameCleared(void);
void Tutorial_ListShown(int *out1, int *out2) {
    Resource *resource;
    Entry *base;
    Entry *entry;
    int i;
    int word;
    int ready;
    int req;
    int next;
    resource = File_Load(gTutorialTreePathString, 4, 0);
    if (duel_block_length(resource) < sizeof *resource || resource->count >= 256 ||
        duel_block_length(resource) < sizeof *resource + (resource->count + 1) * sizeof(Entry))
        abort();
    base = resource->entries;
    Copy32(gSave.tutorialShown, out1, 0x20);
    if (out2 != 0) {
        Copy32(gSave.tutorialRead, out2, 0x20);
    }
    entry = base + 1;
    for (i = 1; i <= (int)resource->count; i++) {
        word = i >> 5;
        req = (unsigned short)entry->requirement;
        ready = 0;
        if (gSave.tutorialShown[word] & (1u << (i & 31))) {
            entry++;
            continue;
        }
        if (out1[word] & (1u << (i & 31))) {
            entry++;
            continue;
        }
        if (entry->locked == 0) {
            if (req >= 0xfa0) {
                if (Card_HasMark(req, 0) != 0) ready = 1;
            } else {
                switch (req) {
                case 0: ready = 1; break;
                case 1: if (gSave.system.chapter >= 7) ready = 1; break;
                case 2: if (gSave.system.chapter >= 24) ready = 1; break;
                case 3: if (Save_IsGameCleared() == 1) ready = 1; break;
                case 4: if (gSave.system.chapter >= 40) ready = 1; break;
                default: ready = 1; break;
                }
            }
        }
        if (ready == 1) {
            next = entry->next;
            out1[word] |= 1u << (i & 31);
            if (out2) out2[word] &= ~(1u << (i & 31));
            unsigned hops = 0;
            while (next != 0) {
                if ((unsigned)next > resource->count || ++hops > resource->count) abort();
                word = next >> 5;
                out1[word] |= 1u << (next & 31);
                if (out2) out2[word] &= ~(1u << (next & 31));
                next = base[next].next;
            }
        }
        entry++;
    }
    Memory_Free(resource);
}
