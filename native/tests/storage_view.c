/* Exercise the original field symbol from a separate consumer. Within
 * a single C unit compilers may assume independent extern objects never
 * overlap. Production logic should use the typed owner in that case. */
#include <string.h>
extern unsigned char gOv002_BattleSides[];
int read_battle_side(void)
{
    int side;
    memcpy(&side,gOv002_BattleSides,sizeof side);
    return side;
}

/* The ritual controller and old slot readers share the same 128 words. */
extern unsigned short gOv002_ExtraTargets[];
void write_target_word(int i, unsigned short value)
{
    gOv002_ExtraTargets[i]=value;
}
unsigned short read_target_word(int i)
{
    return gOv002_ExtraTargets[i];
}

#include "game/scene2d.h"
#include <stdint.h>
#include <stddef.h>
int read_scene_buttons(void) { return gKeys.held; }
uintptr_t scene_owner_address(void) { return (uintptr_t)&gSharedState; }
void set_scene_match(int opponent, int id)
{
    gSharedState.duelType = 1;
    gSharedState.timeLimit = 600;
    gSharedState.duelResult = 0;
    gSharedState.unkbbc[opponent] = id;
}
int read_scene_result(void) { return gSharedState.duelResult; }

static SharedState before_scene;
void save_test_scene(void) { before_scene = gSharedState; }
void restore_test_scene(void) { gSharedState = before_scene; }
