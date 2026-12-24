/* Keep separate from the scene even for the Windows whole-program probe. */
#include "map_host.h"
int create_finder(MapWork *owner, Allocator *allocator) {
    if (owner!=&gOv011_Map || allocator!=&gOv011_Allocator ||
        gOv011_Allocator.heap!=13 || gOv011_Map.pathFinder) return 0;
    gOv011_Allocator.functions=owner;
    extern char *walk_path(unsigned);
    extern int prepare_grid_owner(MapWork *,Allocator *,char *);
    return prepare_grid_owner(owner,allocator,walk_path(owner->area));
}
int release_finder(RouteFinder *expected) {
    RouteFinder *f=gOv011_Map.pathFinder;
    if (f!=expected || gOv011_Allocator.functions!=expected) return 0;
    extern void close_grid_owner(void);
    close_grid_owner();
    gOv011_Allocator.functions=0;
    return 1;
}
