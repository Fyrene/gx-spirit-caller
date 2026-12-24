#include <stdio.h>
#include <string.h>
#include <stdint.h>
#if SCENE == 11
#include "game/ov011_core.h"
static MapWork work;
#elif SCENE == 12
#include "game/ov012_core.h"
static Room work;
#elif SCENE == 13
#include "game/ov013_core.h"
static AcademyWork work;
#else
#error Unknown scene
#endif
extern void *scene_allocate(Allocator *,int);
extern void scene_release(Allocator *,void *);
int main(void) {
    memset(&work,0xa5,sizeof work);
    Allocator *a=&work.allocator;
    NNS_FndInitAllocatorForExpHeap(a,0x12345678,4);
    if (!a->functions || a->heap!=0x12345678 || a->alignment!=4 || a->unk0c) return 1;
    for (size_t i=0;i<sizeof work;i++) {
        unsigned char *p=(unsigned char *)&work+i;
        if ((p<(unsigned char *)a || p>=(unsigned char *)(a+1)) && *p!=0xa5) return 2;
    }
    for (int n=1;n<=4096;n*=2) {
        unsigned char *p=scene_allocate(a,n);
        if (!p || (uintptr_t)p%4) return 3;
        memset(p,0x5a,n);
        if (p[n-1]!=0x5a) return 4;
        scene_release(a,p);
    }
    printf("scene %d owner %zu allocator %zu offset %zu OK\n",SCENE,sizeof work,sizeof *a,
           (size_t)((unsigned char *)a-(unsigned char *)&work));
    return 0;
}
