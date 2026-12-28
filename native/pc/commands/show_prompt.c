#include "../prompt_text.h"
#include "screen.h"
#include "../command_queue.h"
#include "../../duel_card_tables.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern PcCommandQueue data_ov002_022ce950;
extern int data_ov002_022cd73c[];
extern int data_ov002_022ca9b4;
extern void func_ov002_021ae400(int player,int id);
extern int func_ov002_021ae7a8(void);
#include "../menu/menu.h"

/* The string overloads of command 49 (021ae4a0 and Ov002_AskYesNo)
 * forward their arguments unchanged. Never narrow the text to int. */
void pc_show_prompt_text(int mode,const char *text,int option)
{
    func_ov002_0229f9a4(pc_menu_state(),mode,(uintptr_t)text,option);
}

void Ov002_CommandShowPrompt(void)
{
    PcCommandQueue *queue=&data_ov002_022ce950;
    int id=queue->current.id;
    int arg=queue->current.flags;
    if (!queue->next) {
        ++queue->next;
        char text[256];
        if (id>=0xa9 && id<=0xcb) {
            int n=snprintf(text,sizeof text,"%s%s%s",DialogText_Get(id),
                           (const char *)&data_ov002_022ca9b4,DialogText_Get(0xcc));
            if (n<0 || (size_t)n>=sizeof text) abort();
            pc_show_prompt_text(2,text,3);
        } else if (id==0x8c) {
            pc_expand_text(text,DialogText_Get(id),"%s",Card_GetName(arg));
            pc_show_prompt_text(1,text,0);
        } else {
            func_ov002_021ae400(data_ov002_022cd73c[1],id);
        }
    }
    if (!func_ov002_021ae7a8()) queue->active=0;
}

/* 021ae4bc passes the card record index as the fourth argument of
 * screen command 49, which returns 1 after the menu has opened. */
int func_ov002_021ae4bc(int message,int index)
{
    char text[256];
    if ((unsigned)index >= 512) abort();
    int id;
    if (index < 256) {
        id = data_ov002_022cf16c.records[index].id;
    } else {
        /* The EUR halfword load uses 022d0250 + 4*index. The high
         * half of a nine-bit key addresses the first 128 effect nodes.
         * Use their own fields, never an out-of-range record pointer. */
        const Ov002Node *node = &data_ov002_022cf16c.nodes[(index - 256) / 2];
        id = ((index & 1) ? node->value : node->pair) & 0x1fff;
        if (id >= 7040) abort(); /* Outside CARD_IntID.bin. */
    }
    pc_expand_text(text,DialogText_Get(message),"%s",Card_GetName(id));
    pc_show_prompt_text(1,text,index);
    return 1;
}
