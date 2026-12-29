/* Reference: first matching token only, as in Ov002_FormatText and 0229cf10. */
#include "request/request.h"
#include "dialog_text.h"
#include "prompt_text.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
extern char *Card_GetName(int),*Card_GetAttributeName(int),*Card_GetTypeName(int);
extern int Ov002_GetHandActionByCardKind(int,int,int),Ov002_GetOwnListableHandAction(int,int,int);
#define CHECK(x) do { if(!(x)) { fprintf(stderr,"prompt:%d\n",__LINE__);return 1; } } while(0)
static unsigned cases,maxlen;
static int check(char out[256],const char *fmt,const char *value,char spec)
{
    char ref[768],*p=ref;
    CHECK(fmt && value && strlen(fmt)+strlen(value)<sizeof ref);
    const char *q=fmt;
    while (*q && !(*q=='%' && q[1]==spec)) *p++=*q++;
    if (*q) {
        strcpy(p,value);
        strcat(p,q+2);
    } else *p=0;
    CHECK(strlen(ref)<256);
    if(spec=='d') pc_request_number(out,fmt,2);
    else pc_expand_text(out,fmt,"%s",value);
    CHECK(!strcmp(out,ref));
    if(strlen(ref)>maxlen) maxlen=strlen(ref);
    cases++;
    return 0;
}
int main(int argc,char **argv)
{
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    CHECK(pc_request_reference(Ov002_GetHandActionByCardKind)==0x0221beac);
    CHECK(pc_request_filter(7,0x0221beac)==Ov002_GetHandActionByCardKind);
    CHECK(pc_request_filter(9,0x0221beac)==Ov002_GetHandActionByCardKind);
    CHECK(pc_request_reference(Ov002_GetOwnListableHandAction)==0x022107b4);
    CHECK(pc_request_filter(7,0x022107b4)==Ov002_GetOwnListableHandAction);
    CHECK(!pc_request_filter(9,0x022107b4));
    for(int lang=1;lang<=5;lang++){
        char out[256],tmp[256];
        gSave.language=lang;
        CardData_Load(lang);
        CHECK(!check(out,DialogText_Get(0x4b),"2",'d'));
        CHECK(!check(tmp,DialogText_Get(0x39),Card_GetName(0xfc9),'s'));
        CHECK(!check(out,tmp,Card_GetName(0x146e),'s'));
        for(int i=1;i<=7;i++) CHECK(!check(out,DialogText_Get(0x24),Card_GetAttributeName(i),'s'));
        for(int i=1;i<=17;i++) CHECK(!check(out,DialogText_Get(0x24),Card_GetTypeName(i),'s'));
        for(int i=4000;i<7040;i++){
            const char *name=Card_GetName(i);
            if(!*name) continue;
            CHECK(!check(out,DialogText_Get(0x13),name,'s'));
            CHECK(!check(out,DialogText_Get(0x45),name,'s'));
            CHECK(!check(out,DialogText_Get(0x108),name,'s'));
        }
        CardData_Free();
    }
    printf("%u localized substitutions, max %u bytes\n",cases,maxlen);
    return 0;
}
