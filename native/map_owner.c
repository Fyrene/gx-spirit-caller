/* Keep separate from the scene even for the Windows whole-program probe. */
#include "map_host.h"
int create_finder(MapWork *owner, Allocator *allocator) {
    if (owner!=&gOv011_Map || allocator!=&gOv011_Allocator ||
        gOv011_Allocator.heap!=13 || gOv011_Map.pathFinder) return 0;
    gOv011_Allocator.functions=owner;
    Ov011_CreatePathFinder(&gOv011_Map.pathFinder);
    return 1;
}
int release_finder(RouteFinder *expected) {
    RouteFinder *f=gOv011_Map.pathFinder;
    if (f!=expected || gOv011_Allocator.functions!=expected) return 0;
    Ov000_FreeSearch(&f->search);
    if (f->search.route) Task_InvokeLocked(f->search.route);
    for (unsigned i=0;i<f->bucketCount;i++) Task_InvokeLocked(f->buckets[i].nodes);
    Task_InvokeLocked(f->buckets);
    Task_InvokeLocked(f);
    gOv011_Map.pathFinder=0;
    gOv011_Allocator.functions=0;
    return 1;
}
