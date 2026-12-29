#include "sprite_list.h"
#include "script_player.h"
int Script_SendSpriteLists(void)
{
    if (ScriptPlayer_GetOption(0)) {
        SpriteList_Send(1);
        SpriteList_Send(2);
        SpriteList_Clear(1);
        SpriteList_Clear(2);
    }
    return 1;
}
