#include "script_player.h"
#include <string.h>

extern int Script_InitShared(int count);
extern int gScriptDefaultLimits[7];
extern int Script_UpdateAll(PcScriptPlayer *);
extern int Script_DrawAll(PcScriptPlayer *);

int ScriptPlayer_Init(void)
{
    PcScriptPlayer *p=&gScriptPlayer;
    memset(p,0,sizeof *p);
    memcpy(p->sizes,gScriptDefaultLimits,sizeof p->sizes);
    Script_InitShared(p->sizes[0]);
    return 1;
}

int ScriptPlayer_Update(void)
{
    if (gScriptPlayer.state==1) Script_UpdateAll(&gScriptPlayer);
    return 1;
}

int ScriptPlayer_Draw(void)
{
    if (gScriptPlayer.state==1 || gScriptPlayer.state==2)
        Script_DrawAll(&gScriptPlayer);
    return 1;
}
