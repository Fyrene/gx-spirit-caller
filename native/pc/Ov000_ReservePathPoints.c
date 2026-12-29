/* Each reset allocates a new array. Release the old one even on a
 * shorter route, since the host does not discard an entire DS heap. */
#include "game/ov000_story.h"

void Ov000_ReservePathPoints(CurvePath *path, int capacity) {
    path->count = 0;
    if (path->points) {
        Memory_FreeBlock(path->points);
    }
    path->points = Memory_AllocForGroup(capacity * sizeof(PathPoint), 4, 0);
    path->capacity = capacity;
    path->hasTangents = 0;
}
