#include "../prompt_text.h"
#include "screen.h"
#include "../command_queue.h"
#include "../../duel_card_tables.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern PcCommandQueue gOv002_CommandQueue;
extern int gOv002_DuelInfo[];
extern int gOv002_PromptLineBreak;
extern void Ov002_ShowPrompt(int player,int id);
extern int Ov002_IsPromptBusy(void);
#include "../menu/menu.h"

/* The string overloads of command 49 (021ae4a0 and Ov002_AskYesNo)
 * forward their arguments unchanged. Never narrow the text to int. */
void pc_show_prompt_text(int mode,const char *text,int option)
{
    Ov002_OpenDialog(pc_menu_state(),mode,(uintptr_t)text,option);
}

void Ov002_CommandShowPrompt(void)
{
    PcCommandQueue *queue=&gOv002_CommandQueue;
    int id=queue->current.id;
    int arg=queue->current.flags;
    if (!queue->next) {
        ++queue->next;
        char text[256];
        if (id>=0xa9 && id<=0xcb) {
            int n=snprintf(text,sizeof text,"%s%s%s",DialogText_Get(id),
                           (const char *)&gOv002_PromptLineBreak,DialogText_Get(0xcc));
            if (n<0 || (size_t)n>=sizeof text) abort();
            pc_show_prompt_text(2,text,3);
        } else if (id==0x8c) {
            pc_expand_text(text,DialogText_Get(id),"%s",Card_GetName(arg));
            pc_show_prompt_text(1,text,0);
        } else {
            Ov002_ShowPrompt(gOv002_DuelInfo[1],id);
        }
    }
    if (!Ov002_IsPromptBusy()) queue->active=0;
}

/* 021ae4bc passes the card record index as the fourth argument of
 * screen command 49, which returns 1 after the menu has opened. */
int Ov002_AskYesNoAboutCard(int message,int index)
{
    char text[256];
    if ((unsigned)index >= 512) abort();
    int id;
    if (index < 256) {
        id = gOv002_Duel.records[index].id;
    } else {
        /* The EUR halfword load uses 022d0250 + 4*index. The high
         * half of a nine-bit key addresses the first 128 effect nodes.
         * Use their own fields, never an out-of-range record pointer. */
        const Ov002Node *node = &gOv002_Duel.nodes[(index - 256) / 2];
        id = ((index & 1) ? node->value : node->pair) & 0x1fff;
        if (id >= 7040) abort(); /* Outside CARD_IntID.bin. */
    }
    pc_expand_text(text,DialogText_Get(message),"%s",Card_GetName(id));
    pc_show_prompt_text(1,text,index);
    return 1;
}
