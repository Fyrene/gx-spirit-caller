#include "card_focus.h"
#include "card_text.h"
extern void *Script_FindObject(void *,int,int);
extern void ScriptObject_SetValue(void *,int,int);

void func_ov002_022b53c4(PcCardFocus *focus)
{
    if (!CardText_Update()) return;
    void *object=Script_FindObject(focus->script,3,0);
    ScriptObject_SetValue(object,0,func_0202c9a0()!=0);
}
