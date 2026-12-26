/* Takes the best node from the end of the open list. */
#include "game/ov000_route.h"
#include <stdlib.h>

int Ov000_PopOpenNode(void *unused, RouteOpenList *open) {
    (void)unused;
    int *node;

    if (open->count == 0) {
        abort();
    } else {
        node = &open->nodes[--open->count];
    }
    return *node;
}
