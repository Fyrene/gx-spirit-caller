#include "game/scene2d.h"
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

/* EUR 020beea4 and 020beea8 are two relocations to allocation and release.
 * Keep the opaque heap token in the owner. The native storage for scene
 * blocks is the process heap. No pointer travels in a 32-bit slot. */
typedef struct {
    void *(*allocate)(Allocator *,int);
    void (*release)(Allocator *,void *);
} SceneMethods;

static void *allocate(Allocator *a,int bytes) {
    if (!a || bytes<=0 || a->alignment!=4) abort();
    return malloc((size_t)bytes);
}
static void release(Allocator *a,void *ptr) {
    if (!a || a->alignment!=4) abort();
    free(ptr);
}
static const SceneMethods methods={allocate,release};
void scene_init_allocator(void *owner,int heap,int alignment) {
    Allocator *a=owner;
    if (!a || alignment!=4) abort();
    *a=(Allocator){&methods,heap,alignment,0};
}
void *scene_allocate(Allocator *a,int bytes) {
    if (!a || a->functions!=&methods) abort();
    return ((const SceneMethods *)a->functions)->allocate(a,bytes);
}
void scene_release(Allocator *a,void *ptr) {
    if (!a || a->functions!=&methods) abort();
    ((const SceneMethods *)a->functions)->release(a,ptr);
}
