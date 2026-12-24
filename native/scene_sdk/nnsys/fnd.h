#pragma once
#include_next <nnsys/fnd.h>
/* Scene code and the EUR initializer agree on a 32-bit heap identifier.
 * Only scene SDK consumers opt into this ABI. Never cast an ID to void *. */
void scene_init_allocator(void *owner,int heap,int alignment);
#define NNS_FndInitAllocatorForExpHeap scene_init_allocator
