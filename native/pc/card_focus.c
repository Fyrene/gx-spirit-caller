#include "game/scene2d.h"
#include "card_text.h"
#include "card_focus.h"
#include "script_request.h"
#include "board_message.h"
#include <stdio.h>
#include <stdlib.h>

PcCardFocus data_ov002_022d1b64;
extern BoardMessage data_ov002_022d1b7c;
extern unsigned char data_ov002_022d11bc[];
extern char data_ov002_022ccbc8[];
extern int func_ov002_022b84c0(void *,int *,int *);
extern int func_ov002_022a1784(void *);

void func_ov002_022b52c4(PcCardFocus *focus)
{
    CardText_Init(2,3);
    focus->script=NULL;
}

void func_ov002_022b52e4(PcCardFocus *focus,int card)
{
    PcCardText *state=CardText_GetState();
    if (!state->active) return;
    if (card>=0) {
        func_ov002_022b84c0(&data_ov002_022d1b7c,&focus->texture,&focus->palette);
        if (card!=state->id) {
            Request request={0};
            int length=snprintf((char *)request.name,sizeof request.name,data_ov002_022ccbc8,card);
            if (length<0 || (size_t)length>=sizeof request.name) abort();
            if (func_ov002_022a1784(data_ov002_022d11bc)) {
                request.a=focus->texture;
                request.b=focus->palette;
                func_02022b74(&request);
            }
        }
    }
    CardText_SetCard(card);
    if (gKeys.pressed & 0x800) CardText_TurnPage();
}
