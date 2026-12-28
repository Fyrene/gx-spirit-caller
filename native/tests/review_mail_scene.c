/* Capture each boundary separately. The saved ring is the only persistent
 * object owned by the caller. All checks use the real overlay entry points. */
#include "list/mail.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <stddef.h>
#include <string.h>
extern unsigned char host_sub_bg_ext[32768];
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %d/%d %s\n",__LINE__,lang,n,#x);return 1;} } while(0)
static int early, rows;
extern unsigned char host_obj_tiles[2][0x40000],host_palette[2048];
static unsigned char expected_parts[4][0x8000];
static unsigned sizes[4];
_Static_assert(MAIL_READ==2 && MAIL_LISTED==4 && sizeof(PcMailEntry)==6 &&
               offsetof(PcMailEntry,flags)==4,"EUR mail flags");
static int check(int lang,int n){
    int before=duel_live_bytes(0);
    gSave.language=lang;
    Text_SetLanguage(lang);
    pc_mail=(PcMailbox){.count=n,.next=(n*17)%80};
    Mail_ResetOpen();
    int ids[122],count=0;
    for(int i=0;i<122;i++) if(pc_mail.open[i/32]>>(i%32)&1) ids[count++]=i;
    CHECK(count==72);
    for(int i=0;i<n;i++)
        pc_mail.entries[(pc_mail.next+79-i)%80]=(PcMailEntry){.kind=ids[i%count],.extra=i%3,.flags=i&3};
    PcMailbox expected=pc_mail;
    for(int i=0;i<n;i++) expected.entries[(expected.next+79-i)%80].flags|=4;
    PcMailList *s=&pc_mail_list;
    CHECK(Ov015_StartMail() && !!s->file==!!n && s->bar && s->index && s->subjects);
    CHECK(!memcmp(&expected,&pc_mail,sizeof expected));
    early+=!!(s->bar->page || s->bar->max);
    for(int i=0;i<n;i++){
        CHECK(s->tree->items[i+1].value==ids[i%count] && s->tree->items[i+1].group==i%3);
        CHECK(Ov005_GetItemState(s->tree,i+1,ITEM_SHOWN));
        CHECK(!!Ov005_GetItemState(s->tree,i+1,ITEM_NEW)==(i&1));
        rows++;
    }
    CHECK(Ov015_LoadMailGraphics());
    CHECK(sizes[0]==0x6700 && sizes[1]==512);
    CHECK(!memcmp(host_obj_tiles[1],expected_parts[0],sizes[0]));
    CHECK(!memcmp(host_palette+0x600,expected_parts[1],sizes[1]));
    for(int i=2;i<4;i++)
        CHECK(duel_block_length(s->loaded[3-i])>=sizes[i] &&
              !memcmp(s->loaded[3-i],expected_parts[i],sizes[i]));
    CHECK(s->bar->disabled && s->cursor.disabled && s->fade==20*4096 && s->fadeLength==s->fade);
    CHECK(s->button.x==228 && s->button.y==4 && s->button.width==24 && s->button.height==24);
    u16 icons[6][3],text[8],buttons[2];
    CHECK(card_overlay_data(15,0x21b5ae8-0x21b2280,icons,sizeof icons));
    CHECK(card_overlay_data(15,0x21b5ac8-0x21b2280,text,sizeof text));
    CHECK(card_overlay_data(15,0x21b5a8c-0x21b2280,buttons,sizeof buttons));
    for(int i=0;i<8;i++) for(int k=0;k<16;k++){
        unsigned v=0;
        for(int j=0;j<15;j+=5){
            unsigned c=(text[i]>>j)&31;
            v|=(k==15?c:(k*c+8)/16)<<j;
        }
        u16 colour;
        memcpy(&colour,host_sub_bg_ext+256+32*i+2*k,2);
        CHECK(v==colour);
    }
    if(n){
        const int spacing[]={20,20,19,20,24,24};
        CHECK(s->list->iconSpacing==spacing[lang] && s->bar->page==151);
        CHECK(s->bar->max==(n>9?(n-9)*16:0));
        CHECK(icons[lang][0]<6 && s->newIcon==s->sequences[icons[lang][0]]);
        CHECK(s->newIcon && s->newIcon->control.speed==4096 && s->newIcon->control.active);
        CHECK(s->cursor.animation==s->sequences[0]);
    }
    for(int i=0;i<(n?11:2);i++){
        const unsigned char *file=s->loaded[0];
        unsigned index=i<2?buttons[i]:i<8?i:i==8?s->newIcon->cell:icons[lang][i-8];
        PcCellParts part=i<2?s->button.cells[i]:i<8?s->bar->cells[i-2]:s->icons[i-8];
        CHECK(index<53 && duel_block_length(s->loaded[0])>=472);
        unsigned offset;
        memcpy(&offset,file+52+8*index,4);
        CHECK(472ull+offset+6*part.count<=duel_block_length(s->loaded[0]));
        CHECK(part.data==file+472+offset && part.count==file[48+8*index]);
    }
    for(unsigned tick=1;tick<=126;tick++){
        pc_tick_mail_icon();
        if(!n){ CHECK(!s->newIcon); continue; }
        /* Sequence 1..5, six cyclic frames, first held for 28 ticks. */
        const unsigned char *nanr=expected_parts[2];
        unsigned seq=icons[lang][0], age=tick%63;
        unsigned frame=age<28 ? 0 : 1+(age-28)/7;
        unsigned off=144+80+48*(seq-1)+8*frame;
        unsigned element;
        memcpy(&element,nanr+off,4);
        CHECK(465ull+element<sizes[2] && nanr[off+4]==(frame?7:28));
        int cell=nanr[464+element];
        CHECK(cell<53 && s->newIcon->cell==cell);
        unsigned loc;
        memcpy(&loc,expected_parts[3]+52+8*cell,4);
        CHECK(472ull+loc<sizes[3]);
        CHECK(s->icons[ICON_NEW].data==(unsigned char *)s->loaded[0]+472+loc);
    }
    CHECK(Ov015_FinishMail() && !s->index && !s->subjects && !s->animations);
    CHECK(!memcmp(&expected,&pc_mail,sizeof expected) && duel_live_bytes(0)==before);
    return 0;
}
int main(int argc,char **argv){
    if(argc!=3 || !card_open_eur(argv[1])) return 1;
    FILE *f=fopen(argv[2],"rb");
    if(!f) return 1;
    for(int i=0;i<4;i++)
        if(fread(&sizes[i],4,1,f)!=1 || sizes[i]>sizeof expected_parts[i] ||
           fread(expected_parts[i],sizes[i],1,f)!=1) return 1;
    if(fgetc(f)!=EOF || fclose(f)) return 1;
    const int sizes[]={0,1,9,10,72,80};
    for(int lang=0;lang<6;lang++) for(int i=0;i<6;i++) if(check(lang,sizes[i])) return 1;
    printf("36 mail cycles, %d rows, %d premature scroll setups\n",rows,early);
    return early!=0;
}
