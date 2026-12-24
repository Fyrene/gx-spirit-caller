/* Duel probes run on one cooperative thread. Every block has an owner,
 * including the temporary buffers allocated by the two sprite lists.
 * No ROM cache pointers are accepted by this allocator. */
#include <stdint.h>
#include <stdlib.h>
typedef struct Block {
    struct Block *next;
    void *address;
    int size;
    unsigned short group;
} Block;
static Block *live;
int duel_live_bytes(unsigned group) {
    int total=0;
    for (Block *b=live;b;b=b->next) if (b->group==group) total+=b->size;
    return total;
}
void *Task_PostLocked(int size,int alignment,int group) {
    if (size<=0 || alignment<=0 || alignment>32 || (alignment&(alignment-1))) abort();
    Block *b=malloc(sizeof *b+(size_t)size+alignment-1);
    if (!b) abort();
    uintptr_t mask=(uintptr_t)alignment-1;
    *b=(Block){live,(void *)(((uintptr_t)(b+1)+mask)&~mask),size,(unsigned short)group};
    live=b;
    return b->address;
}
void Task_InvokeLocked(void *address) {
    if (!address) return;
    Block **link=&live;
    while (*link && (*link)->address!=address) link=&(*link)->next;
    if (!*link) abort();
    Block *b=*link;
    *link=b->next;
    free(b);
}
