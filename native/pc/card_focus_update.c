#include "card_focus.h"
#include "card_text.h"
#include "script_player.h"
extern void ScriptObject_SetValue(void *,int,int);

void Ov002_UpdateCardText(PcCardFocus *focus)
{
    if (!CardText_Update()) return;
    void *object=Script_FindObject(focus->script,3,0);
    ScriptObject_SetValue(object,0,CardText_IsEnabled()!=0);
}
