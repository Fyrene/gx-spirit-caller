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
extern unsigned char data_ov002_022d11bc[];
extern void func_ov002_0229f9a4(void *menu,int mode,uintptr_t text,int option);

/* The string overloads of command 49 (021ae4a0 and Ov002_AskYesNo)
 * forward their arguments unchanged. Never narrow the text to int. */
void pc_show_prompt_text(int mode,const char *text,int option)
{
    func_ov002_0229f9a4(data_ov002_022d11bc,mode,(uintptr_t)text,option);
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
            const char *format=DialogText_Get(id);
            const char *name=Card_GetName(arg);
            if (!format) format="";
            const char *token=strstr(format,"%s");
            int n=token ? snprintf(text,sizeof text,"%.*s%s%s",(int)(token-format),format,name,token+2)
                        : snprintf(text,sizeof text,"%s",format);
            if (n<0 || (size_t)n>=sizeof text) abort();
            pc_show_prompt_text(1,text,0);
        } else {
            func_ov002_021ae400(data_ov002_022cd73c[1],id);
        }
    }
    if (!func_ov002_021ae7a8()) queue->active=0;
}
