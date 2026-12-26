#include "game/ov011_core.h"

/* The pen counts only while the player may choose: no walk to a goal, no script, no story that goes
 * on, and nothing confirmed. */

/* The pen was lifted in this frame. */
int Ov011_IsPenLifted(void) {
    MapWork *map = &gOv011_Map;

    if (map->goalStep == GOAL_NONE && map->scriptStep == SCRIPT_STEP_NONE && !map->storyFollows
            && !map->confirmed) {
        return Touch_IsReleased();
    }
    return 0;
}

/* The pen is on the screen. */
int Ov011_IsPenDown(void) {
    MapWork *map = &gOv011_Map;

    if (map->goalStep == GOAL_NONE && map->scriptStep == SCRIPT_STEP_NONE && !map->storyFollows
            && !map->confirmed) {
        return Touch_IsHeld();
    }
    return 0;
}
