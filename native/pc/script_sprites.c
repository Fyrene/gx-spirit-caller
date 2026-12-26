#include "sprite_list.h"
#include "script_player.h"
int func_02028754(void)
{
    if (func_020211a4(0)) {
        SpriteList_Send(1);
        SpriteList_Send(2);
        SpriteList_Clear(1);
        SpriteList_Clear(2);
    }
    return 1;
}
