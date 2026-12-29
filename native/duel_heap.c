/* Duel probes run on one cooperative thread. Every block has an owner,
 * including the temporary buffers allocated by the two sprite lists.
 * No ROM cache pointers are accepted by this allocator. */
#include <stdint.h>
#include <stdlib.h>
typedef struct Block {
    struct Block *next;
    void *address;
    int size;
    unsigned short group, refs;
} Block;
static Block *live;
int duel_live_bytes(unsigned group) {
    int total=0;
    for (Block *b=live;b;b=b->next) if (b->group==group) total+=b->size;
    return total;
}
void *duel_try_allocate(int size,int alignment,int group) {
    /* NNS_FndAllocFromExpHeapEx reserves one aligned word for size zero. */
    if (!size) size=4;
    /* In an expansion heap the sign selects the end of the arena.
     * Independent host blocks have no shared end. Preserve alignment
     * and group lifetime for both directions, including temporary text. */
    if (alignment < 0 && alignment >= -32)
        alignment = -alignment;
    if (size<=0 || alignment<=0 || alignment>32 || (alignment&(alignment-1))) abort();
    Block *b=malloc(sizeof *b+(size_t)size+alignment-1);
    if (!b) return NULL;
    uintptr_t mask=(uintptr_t)alignment-1;
    *b=(Block){live,(void *)(((uintptr_t)(b+1)+mask)&~mask),size,(unsigned short)group,1};
    live=b;
    return b->address;
}
void *Memory_AllocForGroup(int size,int alignment,int group) {
    void *address=duel_try_allocate(size,alignment,group);
    if (!address) abort();
    return address;
}
/* The renderer can still read keyframe tables during the two updates
 * preceding 0200dd58. A borrowed archive may back several models. */
void duel_retain(void *address) {
    for (Block *b=live;b;b=b->next) {
        if (b->address!=address) continue;
        if (b->refs==UINT16_MAX) abort();
        ++b->refs;
        return;
    }
    abort();
}
void Memory_FreeBlock(void *address) {
    if (!address) return;
    Block **link=&live;
    while (*link && (*link)->address!=address) link=&(*link)->next;
    if (!*link) abort();
    Block *b=*link;
    if (--b->refs) return;
    *link=b->next;
    free(b);
}
/* A scene may retain File_Load buffers until Memory_FreeGroups. Scope
 * this operation to the actual allocation group and the duel heap. */
void duel_release_group(unsigned group) {
    Block **link=&live;
    while (*link) {
        Block *b=*link;
        if (b->group==group) { *link=b->next; free(b); }
        else link=&b->next;
    }
}

size_t duel_block_length(const void *address) {
    for (const Block *b=live;b;b=b->next)
        if (b->address==address) return (size_t)b->size;
    return 0;
}

/* A host heap allocation can be below 4 GiB, even in a 64-bit process.
 * Interior pointers include views of tile and palette blocks. */
int duel_owns_transfer(const void *address,size_t length) {
    uintptr_t at=(uintptr_t)address;
    for (const Block *b=live;b;b=b->next) {
        uintptr_t offset=at-(uintptr_t)b->address;
        if (offset >= (size_t)b->size) continue;
        if (length>(size_t)b->size-offset) abort();
        return 1;
    }
    return 0;
}
