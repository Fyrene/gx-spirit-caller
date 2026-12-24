/* Separate translation unit, using the same SDK member views as overlay 11. */
#include "map_host.h"
WalkGrid gOv011_WalkGrid;
WalkMapPaths gOv011_WalkMapPaths;
#ifdef ISLAND_RUNTIME
extern void scene_init_allocator(void *,int,int);
void init_map_allocator(int heap,int alignment) {
    scene_init_allocator(&gOv011_Allocator,heap,alignment);
}
extern void release_path_memory(void *);
extern unsigned long long card_length(const void *);
void grid_release(void *p) {
    extern void card_release_file(void *);
    if (card_length(p)) card_release_file(p);
    else release_path_memory(p);
}
#else
#define release_path_memory Task_InvokeLocked
#endif
int prepare_grid_owner(MapWork *owner, Allocator *allocator, char *name) {
#ifdef ISLAND_RUNTIME
    if (!allocator || !allocator->functions || allocator->alignment!=4) return 0;
#endif
    if (&gOv011_Map!=owner || &gOv011_Allocator!=allocator ||
        !name || owner->area<1 || owner->area>AREAS) return 0;
    gOv011_WalkMapPaths.walkMaps[owner->area]=name;
    if (!gOv011_Map.pathFinder) Ov011_CreatePathFinder(&gOv011_Map.pathFinder);
    return owner->pathFinder && owner->pathFinder->bucketCount==ROUTE_BUCKETS;
}
void close_grid_owner(void) {
    RouteFinder *f=gOv011_Map.pathFinder;
    if (!f) return;
    Ov000_FreeSearch(&f->search);
    if (f->search.route) release_path_memory(f->search.route);
    for (unsigned i=0;i<f->bucketCount;i++) release_path_memory(f->buckets[i].nodes);
    release_path_memory(f->buckets);
    release_path_memory(f);
    gOv011_Map.pathFinder=0;
}
