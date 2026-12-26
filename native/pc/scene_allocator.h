#pragma once
#include "game/scene2d.h"
/* The process heap is the only native heap used by scene_allocator.c. */
enum { PC_SCENE_HEAP = 0 };
void scene_init_allocator(void *owner, int heap, int alignment);
void *scene_allocate(Allocator *allocator, int bytes);
void scene_release(Allocator *allocator, void *block);
