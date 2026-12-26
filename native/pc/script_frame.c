#include "script_player.h"
#include <string.h>

extern int Script_InitShared(int count);
extern int data_020c6878[7];
extern int Script_UpdateAll(PcScriptPlayer *);
extern int Script_DrawAll(PcScriptPlayer *);

int ScriptPlayer_Init(void)
{
    PcScriptPlayer *p=&data_02194340;
    memset(p,0,sizeof *p);
    memcpy(p->sizes,data_020c6878,sizeof p->sizes);
    Script_InitShared(p->sizes[0]);
    return 1;
}

int ScriptPlayer_Update(void)
{
    if (data_02194340.state==1) Script_UpdateAll(&data_02194340);
    return 1;
}

int ScriptPlayer_Draw(void)
{
    if (data_02194340.state==1 || data_02194340.state==2)
        Script_DrawAll(&data_02194340);
    return 1;
}
