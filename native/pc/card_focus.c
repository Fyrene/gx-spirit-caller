#include "game/scene2d.h"
#include "card_text.h"
#include "card_focus.h"
#include "script_request.h"
#include "board_message.h"
#include <stdio.h>
#include <stdlib.h>

PcCardFocus gOv002_CardTextView;
extern BoardMessage gOv002_DuelEffects;
extern unsigned char gOv002_Dialog[];
extern char gOv002_CardTextPicturePathFormat[];
extern int Ov002_GetCardPictureOffsets(void *,int *,int *);
extern int Ov002_IsDialogVisible(void *);

void Ov002_InitCardTextView(PcCardFocus *focus)
{
    CardText_Init(2,3);
    focus->script=NULL;
}

void Ov002_ShowCardTextForId(PcCardFocus *focus,int card)
{
    PcCardText *state=CardText_GetState();
    if (!state->active) return;
    if (card>=0) {
        Ov002_GetCardPictureOffsets(&gOv002_DuelEffects,&focus->texture,&focus->palette);
        if (card!=state->id) {
            Request request={0};
            int length=snprintf((char *)request.name,sizeof request.name,gOv002_CardTextPicturePathFormat,card);
            if (length<0 || (size_t)length>=sizeof request.name) abort();
            if (Ov002_IsDialogVisible(gOv002_Dialog)) {
                request.a=focus->texture;
                request.b=focus->palette;
                LoadQueue_AddOrReplace(&request);
            }
        }
    }
    CardText_SetCard(card);
    if (gKeys.pressed & 0x800) CardText_TurnPage();
}
