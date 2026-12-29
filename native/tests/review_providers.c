#include "effect_audio.h"
#include "duel_trigger.h"
#include "records.h"
#include "request/request.h"
#include "links/slot_selection.h"
#include "prompt_text.h"
#include "game/scene2d.h"
#include "card_storage.h"
#include "card_readers.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"providers:%d %s\n",__LINE__,#x); return 1; } } while (0)
extern int gOv002_PlayerTypes[];
extern PcFit Ov002_EffectFitsSlot,Ov002_EffectStillFitsSlot,Ov002_FitsNewEquipTarget;
#define FILTERS(F) F(0223ba28) F(022107b4) F(0221292c) F(02270184) F(02271710) F(022705f8) F(02270de8) \
                   F(02270fcc) F(022716a8) F(02271524) F(02271608) F(0227548c) F(021f9624) F(02270ba0) F(02270ca8) F(022713a8) F(022717f8) F(0226bad0) F(0226baf8) F(0226bb58) F(0226be44) F(02275ab4) \
                   F(0226c2b8) F(0226c584) F(0226c930) F(0226c5f4) F(0226c7cc) F(0226c6a8) F(0226c884) F(0226c708)
#define DECL(id) extern int func_ov002_##id(int,int,int);
FILTERS(DECL)
#define PAIR(id) {0x##id,func_ov002_##id},
static const struct { int addr; TargetFilter filter; } requests[]={FILTERS(PAIR)};
extern PcFit Ov002_EffectFitsUnmarkedSlot,Ov002_FitsUnchosenSlot;
static const struct { int addr; PcFit *filter; } slots[]={
    {0x021e7584,Ov002_EffectFitsUnmarkedSlot},
    {0x021f27b4,fit_func_ov002_021f27b4},{0x021f208c,fit_func_ov002_021f208c},
    {0x022575c8,Ov002_EffectFitsSlot},{0x0225764c,Ov002_EffectStillFitsSlot},
    {0x022410f0,Ov002_FitsNewEquipTarget}
};
#include "menu/menu.h"
#include "card_list_storage.h"
#include <stddef.h>

_Static_assert(offsetof(PcMenu,mode)==4 && offsetof(PcMenu,entries)==0x68 &&
               offsetof(PcMenu,scratch)==0x70 && offsetof(PcMenu,ids)==0x78,
               "two intervening 32-bit pointer slots widen on PC");
extern int Ov002_GetListCardDisplayFlags(int index);
static int menu_rows(void) {
    int entries[256], scratch[256], ids[256];
    PcMenu menu={.entries=entries, .scratch=scratch, .ids=ids};
    for (int i=0;i<256;i++) {
        entries[i]=255-i;
        scratch[i]=i;
        ids[i]=5000+i;
        gOv002_CardListCards[i].id=4001+i;
        gOv002_CardListAreas[i]=(i<<8)|(1+i%13);
    }
    for (int m=-78;m<=-74;m++) for (int i=0;i<256;i++) {
        menu.mode=m;
        int j=255-i, special=m>=-77 && m<=-75;
        CHECK(Ov002_GetDisplayedListCardId(&menu,i)==(special?5000+i:4001+j));
        CHECK(Ov002_GetDisplayedListCardFlags(&menu,i)==(special?0:Ov002_GetListCardDisplayFlags(j)));
        CHECK(Ov002_GetDisplayedListCardArea(&menu,i)==(special?0:1+j%13));
        CHECK(Ov002_GetDisplayedListSelectionOrder(&menu,i)==j);
    }
    puts("1280 duel menu rows across 5 modes OK");
    return 0;
}

extern int Ov002_FilterSummonRemovalMonster(int,int,int);
static int callbacks(void) {
    CHECK(pc_request_reference(Ov002_FilterSummonRemovalMonster)==0x02271278);
    CHECK(pc_request_filter(9,0x02271278)==Ov002_FilterSummonRemovalMonster);
    CHECK(!pc_request_filter(7,0x02271278));
    for (unsigned i=0;i<sizeof requests/sizeof *requests;i++) {
        CHECK(pc_request_reference(requests[i].filter)==requests[i].addr);
        CHECK(pc_request_filter(7,requests[i].addr)==requests[i].filter);
        CHECK(!pc_request_filter(9,requests[i].addr));
        CHECK(!pc_request_filter(7,requests[i].addr+1));
    }
    Ov002Duel *d=&gOv002_Duel;
    for (unsigned i=0;i<sizeof slots/sizeof *slots;i++) for (int p=0;p<2;p++) {
        gOv002_PlayerTypes[p]=0;
        Ov002_StartSlotSelection(p,4711,slots[i].filter);
        CHECK(d->selectionKind==8 && d->selectionPlayer==p && d->selectionCard==4711);
        CHECK(d->selectionFilter==slots[i].addr && pc_slot_filter(slots[i].addr)==slots[i].filter);
    }
    for(int p=0;p<2;p++){
        Ov002_StartKind10SlotSelection(p,4711,Ov002_FitsUnchosenSlot);
        CHECK(d->selectionKind==10 && d->selectionPlayer==p && d->selectionCard==4711);
        CHECK(d->selectionFilter==0x0223fd74 && pc_slot_filter(0x0223fd74)==Ov002_FitsUnchosenSlot);
    }
    return 0;
}
static void expand(char *out,const char *fmt,char spec,const char *insert) {
    while (*fmt) {
        if (*fmt=='%' && fmt[1]==spec) {
            strcpy(out,insert);
            strcat(out,fmt+2);
            return;
        }
        *out++=*fmt++;
    }
    *out=0;
}
#include <nitro/g2.h>
#include "card_text.h"
extern void Text_FreeFonts(void);
extern int Ov002_GetEffectOptionMessage(int,int);
extern char *Card_GetAttributeName(int);
#include "game/ov002_selection.h"
extern int Ov002_ChooseMultiSpecialSummonTributes(void),Ov002_PayElementalHeroNeoBubblemanCost(void),Ov002_ChooseTributesForCard5097(void);
extern int Ov002_PaySummonCostCard6476(void),Ov002_RemoveSummonMaterials(void);
extern char *Card_GetTypeName(int);
extern unsigned Card_GetType(int),Card_GetAttribute(int);
static int tiles_options(const char *text,int mode,unsigned bits) {
    PcMenu *m=pc_menu_state();
    CHECK(m->active && m->mode==mode && m->bits==bits);
    unsigned char tiles[0x7500];
    unsigned char *base=G2S_GetBG2CharPtr();
    memcpy(tiles,base+64,sizeof tiles);
    int row=m->row;
    memset(base+64,0x55,sizeof tiles);
    Ov002_DrawDialogText(m,(uintptr_t)text);
    CHECK(m->row==row && !memcmp(tiles,base+64,sizeof tiles));
    return 0;
}
static int tiles_mode(const char *text,int mode) { return tiles_options(text,mode,0); }
static int check_tiles(const char *text) { return tiles_mode(text,0); }
extern void Ov002_ShowFieldTargetPrompt(PcTrigger *,PcTrigger *);
extern int Ov002_RunEndPhase(void);
_Static_assert(offsetof(PcTrigger,target_slots[2])==12,"EUR message mode");
#include "command_queue.h"
#include "duel_setup.h"
extern PcCommandQueue gOv002_CommandQueue;
extern int gOv002_PromptLineBreak;
extern void Ov002_CommandShowPrompt(void);
_Static_assert(offsetof(PcDuelSetup,local)==4 && offsetof(PcDuelSetup,controllers)==8,"EUR controller");
static int hand_requests(void){
    static const int ids[]={4007,0x1509,0x14ab,0x1546,0x1a70};
    static const int refs[]={0x0226bad0,0x0226baf8,0x0226bb58,0x0226bb58,0x0226bb58};
    Ov002Duel *d=&gOv002_Duel;
    PcCommandQueue *q=&gOv002_CommandQueue;
    Ov002Duel saved=*d;
    PcCommandQueue old=*q;
    int local=gOv002_DuelInfo.local;
    for(int p=0;p<2;p++){
        int controller=gOv002_PlayerTypes[p];
        gOv002_PlayerTypes[p]=0;
        for(int i=0;i<5;i++) for(int flag=0;flag<2;flag++){
            *d=(Ov002Duel){.requestState=2,.selectionDone=1,.actionRunning=1};
            gOv002_DuelInfo.local=p;
            CHECK(!Ov002_RunChooseOtherHandCardRequest(p,ids[i],flag));
            CHECK(d->selectionKind==7 && d->selectionFilter==refs[i] &&
                d->selectionPlayer==p && d->requestState==3 &&
                !d->actionRunning && !d->selectionDone);
        }
        for(int mode=0;mode<2;mode++) for(int flag=0;flag<2;flag++){
            *d=(Ov002Duel){0};
            *q=(PcCommandQueue){0};
            CHECK(Ov002_RunRandomHandSendRequest(p,flag,1,mode) && !d->randomSeed && !q->count);
            d->players[p].handCount=1;
            d->players[p].hand[0]=(Ov002CardWord){.id=4007,.player=p,.index=3};
            CHECK(!Ov002_RunRandomHandSendRequest(p,flag,1,mode) && d->requestState==1);
            CHECK(!Ov002_RunRandomHandSendRequest(p,flag,1,mode) && !d->replyValues[1]);
            CHECK(q->count>=3 && q->entries[0].number==(0x53|(p<<15)));
            CHECK(q->entries[1].number==(41|(p<<15)) && q->entries[1].id==6+p &&
                q->entries[1].kind==11 && d->replyValues[0]==6+p);
            CHECK(!Ov002_RunRandomHandSendRequest(p,flag,1,mode) && d->requestState==2);
            CHECK(Ov002_RunRandomHandSendRequest(p,flag,1,mode) && d->randomSeed==0x269ec3);
        }
        gOv002_PlayerTypes[p]=controller;
    }
    gOv002_DuelInfo.local=local;
    *q=old;
    *d=saved;
    return 0;
}
static int queued_prompts(void) {
    PcCommandQueue *q=&gOv002_CommandQueue;
    PcMenu *m=pc_menu_state();
    CHECK(gOv002_PromptLineBreak==10);
    for(int p=0;p<2;p++)for(int cpu=0;cpu<2;cpu++)for(int i=0;i<38;i++){
        int id=i==37?0x8c:0xa8+i;
        int mode=i==37?1:(id>=0xa9 && id<=0xcb?2:0);
        gOv002_DuelInfo.local=p;
        gOv002_PlayerTypes[p]=cpu;
        gOv002_PlayerTypes[1-p]=!cpu;
        *q=(PcCommandQueue){.current={.id=id,.flags=4507},.active=1};
        *m=(PcMenu){0};
        Ov002_CommandShowPrompt();
        CHECK(q->next==1);
        if(!mode && cpu){
            CHECK(!m->active && !q->active);
            continue;
        }
        CHECK(q->active);
        const char *f=DialogText_Get(id);
        char out[256];
        CHECK(f && strlen(f)<sizeof out);
        if(mode==2){
            const char *suffix=DialogText_Get(0xcc);
            CHECK(strlen(f)+1+strlen(suffix)<sizeof out);
            strcpy(out,f);
            strcat(out,"\n");
            strcat(out,suffix);
        }else if(mode==1){
            CHECK(strlen(f)+strlen(Card_GetName(4507))<sizeof out);
            expand(out,f,'s',Card_GetName(4507));
        }else strcpy(out,f);
        CHECK(!tiles_options(out,mode,mode==2?3:0));
        m->choice=1;
        Ov002_CommandShowPrompt();
        CHECK(q->active && q->next==1 && m->choice==1);
        m->active=0;
        Ov002_CommandShowPrompt();
        CHECK(!q->active && q->next==1);
    }
    *q=(PcCommandQueue){0};
    gOv002_DuelInfo.local=0;
    gOv002_PlayerTypes[0]=gOv002_PlayerTypes[1]=0;
    return 0;
}
#include "menu/actions.h"
extern u8 host_obj_tiles[2][0x40000];
extern int Ov002_DrawResultLabelTiles(char *,unsigned,int);
extern void Ov002_BuildActionMenu(void *,int);
_Static_assert(offsetof(PcActions,entries)==0x1c && offsetof(PcActions,selected)==0x2c &&
               offsetof(PcActions,width)==0x34 && offsetof(PcActions,count)==0x3c &&
               offsetof(TextState,x)==8 && offsetof(TextState,y)==12 &&
               offsetof(PcMenu,row)==0x30,"EUR headings and labels");

static int label_view(PcActions *s,int key,int font,unsigned dest) {
    char *text=GameText_Get(key);
    int columns=s?3:4;
    char source[1024]={0};
    unsigned char *tiles=host_obj_tiles[1]+dest;
    int live=duel_live_bytes(0);
    Text_InitArea(&gTextState,4*columns,2);
    Text_DrawWithOutline(&gTextState,text,source,1,2,font);
    int width=gTextState.x;
    memset(tiles-1,0xa5,256*columns+2);
    if(s){
        s->width=-1;
        Ov002_DrawActionLabel(s);
        CHECK(s->width==width);
    }else CHECK(Ov002_DrawResultLabelTiles(text,dest,font)==width);
    CHECK(duel_live_bytes(0)==live && tiles[-1]==0xa5 && tiles[256*columns]==0xa5);
    for(int y=0;y<2;y++)for(int x=0;x<columns*4;x++)
        CHECK(!memcmp(tiles+32*((x/4)*8+y*4+x%4),source+32*(y*columns*4+x),32));
    return 0;
}
#include "font.h"
extern u8 host_io[8192];
static int headings(void) {
    u16 saved,control=4u<<2;
    memcpy(&saved,host_io+0x100c,2);
    memcpy(host_io+0x100c,&control,2);
    u16 *map=G2S_GetBG2ScrPtr();
    u8 *base=G2S_GetBG2CharPtr();
    CHECK(map && base && base==(u8 *)map+0x10000);
    static char expected[0x7500];
    for(int small=0;small<2;small++) for(int kind=0;kind<3;kind++){
        PcMenu m={.mode=small?-1:1,.row=-1};
        char *str=DialogText_Get(0x44);
        CHECK(str && *str && (uintptr_t)str>65535);
        int height=small?2:18;
        size_t bytes=small?0x680:0x7500;
        memset(base,0x55,0x7500+65);
        memset(map,0x55,2048);
        memset(expected,0,sizeof expected);
        int y=0;
        if(kind){
            Text_InitArea(&gTextState,26,height);
            if(small) Text_DrawWithOutline(&gTextState,str,expected,4,1,12);
            else Text_Draw8bppWithPalette(&gTextState,str,expected,0,0,12);
            y=gTextState.y;
        }
        gTextState.y=71;
        Ov002_DrawDialogText(&m,kind==2?(uintptr_t)str:kind==1?0x44:0);
        CHECK(gTextState.y==y && m.row==((y+20)>>3)+1);
        CHECK(base[63]==0x55 && base[64+bytes]==0x55);
        if(kind) CHECK(!memcmp(base+64,expected,bytes));
        else for(size_t j=0;j<bytes;j++) CHECK(base[64+j]==0x55);
        for(int i=0;i<1024;i++){
            int x=i%32-3, row=i/32-1;
            int tile=kind && x>=0 && x<26 && row>=0 && row<height?1+small+x+26*row:0x5555;
            CHECK(map[i]==tile);
        }
    }
    memcpy(host_io+0x100c,&saved,2);
    return 0;
}
extern u8 host_palette[2048];
extern u8 gOv002_SubBg3Transform[40];
extern PcActions gOv002_ActionMenu;
_Static_assert(offsetof(PcMenu,closing)==0x44 && offsetof(PcMenu,mode)==4 &&
               sizeof(((PcMenu *)0)->palette)==32,"EUR menu fields");
static int focus_seen;
static void record_focus(int v) { focus_seen+=v==0?1:100; }
static int close_cases(void) {
    const int modes[]={0,7,12,32,-1}, delays[]={-1,0,15,16,17};
    for(int active=0;active<2;active++) for(int focus=0;focus<2;focus++)
    for(int i=0;i<5;i++) for(int j=0;j<5;j++){
        PcMenu menu={.active=active,.mode=modes[i]};
        PcActions *a=&gOv002_ActionMenu;
        *a=(PcActions){.active=1,.entries={1,2,3},.count=3};
        int busy=delays[j];
        memcpy(gOv002_SubBg3Transform+16,&focus,4);
        memcpy(gOv002_SubBg3Transform+28,&busy,4);
        focus_seen=0;
        if(focus) pc_close_menu(&menu,record_focus);
        else Ov002_RequestDialogClose(&menu);
        int after;
        memcpy(&after,gOv002_SubBg3Transform+28,4);
        CHECK(menu.closing==1 && focus_seen==focus);
        CHECK(after==(active && modes[i]!=12 && modes[i]!=32 && busy<16?16:busy));
        CHECK(!a->active && (a->flags&62)==62 && !a->count && !a->blink);
        for(int k=0;k<3;k++) CHECK(a->entries[k]==-1);
    }
    memset(gOv002_SubBg3Transform+16,0,4);
    return 0;
}
static int cursor_cases(void) {
    const char *names[]={"btn_cur","btn_cur2","phase_cur","icon_cur","cursor"};
    u8 *files[5];
    size_t off[5],size[5];
    int live=duel_live_bytes(0);
    for(int i=0;i<5;i++){
        char path[64];
        snprintf(path,sizeof path,"/duel2d/%s.LZ5bg",names[i]);
        u8 *f=files[i]=File_Load(path,4,0);
        CHECK(f && duel_block_length(f)>=92 && !memcmp(f+16,"PALT",4) && !memcmp(f+60,"OBJD",4));
        u32 meta,n,colors;
        memcpy(&colors,f+24,4);
        memcpy(&meta,f+72,4);
        memcpy(&n,f+88,4);
        off[i]=92+((meta+3u)&~3u);
        size[i]=n;
        CHECK(colors==16 && n && n<=4096 && off[i]+n<=duel_block_length(f));
    }
    for(int mode=-1;mode<=32;mode++){
        PcMenu menu={.mode=mode};
        u8 tiles[8192],colors[96];
        memset(tiles,0x55,sizeof tiles);
        memset(colors,0x33,sizeof colors);
        memcpy(host_obj_tiles[1]+0xb980,tiles,sizeof tiles);
        memcpy(host_palette+0x720,colors,sizeof colors);
        int k=mode==4?2:mode==7?1:0;
        int skip=mode==11 || mode==12 || mode==32;
        if(!skip){
            memcpy(tiles,files[k]+off[k],size[k]);
            memcpy(colors+32,files[k]+28,32);
        }
        if(mode<0) memcpy(colors+64,files[4]+28,32);
        if(mode==5 || mode==6 || mode==9) memcpy(tiles+4096,files[3]+off[3],size[3]);
        Ov002_LoadDialogCursor(&menu);
        CHECK(!memcmp(tiles,host_obj_tiles[1]+0xb980,sizeof tiles));
        CHECK(!memcmp(colors,host_palette+0x720,sizeof colors));
        CHECK(!memcmp(menu.palette,skip?(const u8[32]){0}:colors+32,32));
    }
    for(int i=4;i>=0;i--) Memory_Free(files[i]);
    CHECK(duel_live_bytes(0)==live);
    return 0;
}
/* Independent EUR rows at 022ca3d8 + kind*8 (filename, palette). */
static int button_cases(void) {
    static const char *names[]={"_ok","_back","#_yes","#_yes","#_no","#_no","_space",
        "#_coin0","#_coin1","_result","_ok","_ok_2","_back","_back","_decide",NULL,"_left","_right"};
    u16 saved[2],ctrl[2]={0x1e90,0x1f80};
    memcpy(saved,host_io+0x100c,4);
    memcpy(host_io+0x100c,ctrl,4);
    u16 *map[2]={G2S_GetBG3ScrPtr(),G2S_GetBG2ScrPtr()};
    u8 *tiles[2]={G2S_GetBG3CharPtr(),G2S_GetBG2CharPtr()};
    CHECK(map[0]!=map[1] && tiles[0]!=tiles[1]);
    int live=duel_live_bytes(0);
    for(int k=0;k<18;k++){
        int w=k==6 || k==9?6:4, h=k==6 || k==9 || k==15?4:3;
        int layer=k>=16, offset=0xa040;
        u8 expected[2][3074];
        memset(expected,0x55,sizeof expected);
        for(int i=0;i<2;i++) memcpy(tiles[i]+offset-1,expected[i],sizeof expected[i]);
        if(k!=15){
            char path[32];
            int n=snprintf(path,sizeof path,"/duel2d/dlg_btn%s.LZ5bg",names[k]);
            CHECK(n>0 && n<32);
            u8 *f=File_Load(path,4,0);
            size_t bytes=w*h*128;
            CHECK(f && duel_block_length(f)==568+4*w*h+bytes && !memcmp(f+540,"BGDT",4));
            memcpy(expected[layer]+1,f+568+4*w*h,bytes);
            Memory_Free(f);
        }
        PcMenuButton b;
        memset(&b,0x66,sizeof b);
        Ov002_InitDialogButton(&b,7,5,k,offset,21);
        PcMenuButton ref={.f0=1,.kind=k,.x=7,.y=5,.offset=offset,.value=21};
        CHECK(sizeof b==32 && !memcmp(&b,&ref,sizeof b));
        for(int i=0;i<2;i++) CHECK(!memcmp(tiles[i]+offset-1,expected[i],sizeof expected[i]));
        for(int state=0;state<8;state++)for(int frame=0;frame<2;frame++){
            b.state=state;
            b.f4=frame;
            u16 cells[2][1024];
            memset(cells,0x55,sizeof cells);
            for(int i=0;i<2;i++) memcpy(map[i],cells[i],2048);
            int first=(k==9?5:3)*4096+offset/64+w*h*(state?!(state&4):frame);
            if(k!=15) for(int y=0;y<h;y++)for(int x=0;x<w;x++)
                cells[layer][(5+y)*32+7+x]=first+y*w+x;
            Ov002_DrawDialogButton(&b);
            for(int i=0;i<2;i++) CHECK(!memcmp(map[i],cells[i],2048));
        }
    }
    memcpy(host_io+0x100c,saved,4);
    CHECK(duel_live_bytes(0)==live);
    return 0;
}
static int labels(void) {
    PcActions s={.selected=-1,.width=77};
    Ov002_DrawActionLabel(&s);
    CHECK(s.width==77);
    unsigned seen[3]={0};
    for(int mask=0;mask<2048;mask++){
        Ov002_BuildActionMenu(&s,mask);
        CHECK(s.count>=0 && s.count<=3);
        for(int i=0;i<s.count;i++){
            int k=s.entries[i];
            CHECK(k>=0 && k<11 && (mask&(1<<k)));
            if(seen[i]&(1u<<k)) continue;
            seen[i]|=1u<<k;
            s.selected=i;
            CHECK(!label_view(&s,k+0x386,12,0x5c80));
        }
    }
    CHECK(seen[0]==2047 && seen[1]==2046 && seen[2]==2044);
    CHECK(!label_view(NULL,0x835,12,0x10500));
    CHECK(!label_view(NULL,0x6c6,10,0x10e00));
    CHECK(!label_view(NULL,0x8b6,10,0x11600));
    CHECK(!label_view(NULL,0x836,12,0x11200));
    return 0;
}
static int effect_questions(void){
    static const int key[]={0x13e9,0x1475,0x13b0,0x14cd,0x14ce,0x1402,0x143b,0x14fc,0x17f6,0x1298,0x1298};
    static const int fmt[]={0x45,0x97,0x98,0x98,0x98,0x99,0x99,0x127,0x127,0x8b,0x119};
    static const int arg[]={0x13ea,0xfbc,7,3,1,0x13c7,0x1439,0x1414,0xff8};
    PcMenu *m=pc_menu_state();
    Ov002Duel *d=&gOv002_Duel;
    char tmp[768],out[1024];
    for(int p=0;p<2;p++) for(int rev=0;rev<2;rev++) for(int k=0;k<11;k++){
        PcTrigger t={.id=key[k],.side=p,.flag14=rev};
        t.target_slots[2]=k==9?2:1;
        CHECK(t.location==(p|(rev<<14)));
        const char *f=DialogText_Get(fmt[k]);
        CHECK(f && strlen(f)<256);
        if(k<9){
            const char *v=k>=2 && k<=4?Card_GetTypeName(arg[k]):Card_GetName(arg[k]);
            CHECK(strlen(f)+strlen(v)<256);
            expand(tmp,f,'s',v);
            if(k==1){
                CHECK(strlen(tmp)+strlen(Card_GetTypeName(0x13))<256);
                expand(out,tmp,'s',Card_GetTypeName(0x13));
                f=out;
            }else f=tmp;
        }
        *m=(PcMenu){0};
        gOv002_PlayerTypes[p^rev]=1;
        gOv002_PlayerTypes[1^(p^rev)]=0;
        Ov002_ShowFieldTargetPrompt(&t,NULL);
        CHECK(!m->active);
        gOv002_PlayerTypes[p^rev]=0;
        Ov002_ShowFieldTargetPrompt(&t,NULL);
        CHECK(!check_tiles(f));
    }
    for(int p=0;p<2;p++) for(int cpu=0;cpu<2;cpu++) for(int hand=0;hand<=1;hand++){
        memset(d,0,sizeof *d);
        *m=(PcMenu){0};
        d->turnPlayer=p;
        d->stepState=3;
        d->scanIndex=9;
        d->unk1d24=1;
        d->players[p].slots[9].card.id=0x150e;
        d->players[p].slots[9].active=1;
        d->players[p].handCount=hand;
        gOv002_PlayerTypes[p]=cpu;
        CHECK(!Ov002_RunEndPhase() && d->unk1d24==2);
        if(hand && !cpu){
            CHECK(strlen(DialogText_Get(0xee))+strlen(Card_GetName(0x150e))<256);
            expand(out,DialogText_Get(0xee),'s',Card_GetName(0x150e));
            CHECK(!tiles_mode(out,1));
        }else CHECK(!m->active && d->dialogResult==hand);
    }
    gOv002_PlayerTypes[0]=gOv002_PlayerTypes[1]=0;
    return 0;
}
static int prompt(int side,const char *name) {
    char plain[256],message[768];
    unsigned n=0;
    for (const char *s=name;*s;s++) {
        if (*s=='@' && s[1]>='0' && s[1]<='9') s++;
        else {
            CHECK(n<255);
            plain[n++]=*s;
        }
    }
    plain[n]=0;
    const char *fmt=DialogText_Get(0x108);
    CHECK(fmt && strlen(fmt)+n<sizeof message);
    expand(message,fmt,'s',plain);
    CHECK(strlen(message)<256);
    PcMenu *m=pc_menu_state();
    *m=(PcMenu){0};
    gOv002_PlayerTypes[side]=1;
    pc_request_name(side,name);
    CHECK(!m->active);
    gOv002_PlayerTypes[side]=0;
    pc_request_name(side,name);
    return check_tiles(message);
}
#include "list_owner.h"
extern int pc_call_Ov002_ChooseDistinctFieldTargets(PcTrigger *);
extern int pc_call_Ov002_ChooseOneTargetEachSide(PcTrigger *,PcTrigger *);

static int choice_messages(void){
    static const int keys[]={0x1147,0x11f0,0x18f8,0x184a,0x17ea,0x1a35,0x1430,0x14b0,0x1668};
    static const int messages[]={0x69,0x71,0x71,0x116,0x6d,0x119,0x95,0x7c,0x7c};
    Ov002Duel *d=&gOv002_Duel;
    for(int p=0;p<2;p++)for(int k=0;k<9;k++){
        memset(d,0,sizeof *d);
        *pc_menu_state()=(PcMenu){0};
        gOv002_PlayerTypes[p]=0;
        PcTrigger t={.side=p,.id=keys[k],.slot=3};
        d->players[p].slots[3].counter=3;
        gOv002_Chain=(LegacyEvents){.second_result=k<6?1:2};
        const char *fmt=DialogText_Get(messages[k]);
        char out[768];
        CHECK(fmt && *fmt && strlen(fmt)<254);
        expand(out,fmt,'d',k==2?"3":"2");
        if(k<6) CHECK(!pc_call_Ov002_ChooseDistinctFieldTargets(&t));
        else CHECK(!pc_call_Ov002_ChooseOneTargetEachSide(&t,NULL));
        CHECK(gOv002_Chain.second_result==(k<6?2:3));
        CHECK(d->selectionKind==8 && d->selectionPlayer==p && d->selectionCard==t.id);
        CHECK(d->selectionFilter==(k<6?0x0223fd74:0x022420ec));
        CHECK(!check_tiles(out));
    }
    gOv002_Chain=(LegacyEvents){0};
    return 0;
}

static int selection_messages(void) {
    static const int ids[]={0x1466,0x1483,0x1484,0x1485,0x1486,0x1487,0x16c5,0x16c6,
                           0x16c7,0x16c8,0x16c9,0x16cb,0x16e4,0x18b4,0x19ca};
    Ov002Duel *d=&gOv002_Duel;
    Ov002Selection *s=&gOv002_Selection;
    char tmp[768],out[1024];
    for(int side=0;side<2;side++){
        memset(d,0,sizeof *d);
        gOv002_PlayerTypes[side]=0;
        for(int variant=0;variant<2;variant++){
            *s=(Ov002Selection){.player=side,.card=variant?0x1a65:0x19a5,.phase=1};
            CHECK(!Ov002_ChooseMultiSpecialSummonTributes() && s->phase==2 && d->selectionKind==7);
            CHECK(d->selectionFilter==(variant?0x022717f8:0x02270ba0));
            d->players[side].handCount=variant;
            *s=(Ov002Selection){.player=side,.card=0x194c,.phase=15};
            CHECK(Ov002_PaySummonCostCard6476()==1);
        }
        *pc_menu_state()=(PcMenu){0};
        *s=(Ov002Selection){.player=side,.card=0x19a6};
        CHECK(!Ov002_PayElementalHeroNeoBubblemanCost() && s->phase==1 && d->selectionFilter==0x02270ca8);
        CHECK(Ov002_PayElementalHeroNeoBubblemanCost()==-1);
        *pc_menu_state()=(PcMenu){0};
        *s=(Ov002Selection){.player=side,.card=0x13e9};
        CHECK(strlen(DialogText_Get(0xda))+strlen(Card_GetName(0x13e5))<sizeof tmp);
        expand(tmp,DialogText_Get(0xda),'s',Card_GetName(0x13e5));
        CHECK(strlen(tmp)+strlen(Card_GetName(0x13e7))<sizeof out);
        expand(out,tmp,'s',Card_GetName(0x13e7));
        CHECK(strlen(tmp)<256 && strlen(out)<256);
        CHECK(!Ov002_ChooseTributesForCard5097() && s->phase==1 && d->selectionFilter==0x022713a8);
        CHECK(!check_tiles(out));
        for(unsigned j=0;j<sizeof ids/sizeof *ids;j++)for(int effect=0;effect<2;effect++){
            int id=ids[j],pair=id==0x16c9||id==0x16cb||id==0x16e4;
            int amount=id==0x1466?3:(id==0x1483||id==0x16c6||id==0x19ca)?2:1;
            d->players[side].slots[11].chain=effect;
            d->nodes[1]=(Ov002Node){.pair=0x14a0};
            for(int part=0;part<=pair;part++){
                const char *label=id==0x1466||id==0x18b4||id==0x19ca
                    ?Card_GetTypeName(Card_GetType(id))
                    :Card_GetAttributeName(pair?(unsigned)part+1:Card_GetAttribute(id));
                const char *fmt=DialogText_Get((amount>1?0xd7:0xd9)-effect);
                CHECK(strlen(fmt)+strlen(label)<sizeof tmp);
                expand(tmp,fmt,'s',label);
                if(amount>1) expand(out,tmp,'d',amount==3?"3":"2");
                else strcpy(out,tmp);
                CHECK(strlen(tmp)<256 && strlen(out)<256);
                *pc_menu_state()=(PcMenu){0};
                *s=(Ov002Selection){.player=side,.card=id,.phase=4,.part2=part};
                CHECK(!Ov002_RemoveSummonMaterials() && s->part1==(unsigned)amount);
                CHECK(s->phase==(effect?5u:1u) && !check_tiles(out));
                if(effect){
                    CHECK(!Ov002_RemoveSummonMaterials() && d->selectionKind==9);
                    CHECK(d->selectionFilter==0x02271278);
                }
            }
        }
    }
    *s=(Ov002Selection){0};
    memset(d,0,sizeof *d);
    return 0;
}
static int prompts(int lang) {
    static const int cards[]={
        0x10f8,0x1298,0x12c6,0x153d,0x175a,0x1388,0x14e0,0x14fd,0x1519,0x1522,0x153f,0x15a5,
        0x1746,0x1532,0x1544,0x1581,0x1599,0x15cf,0x15d3,0x1916,0x15e7,0x15f1,0x15f7,0x161e,
        0x1656,0x1679,0x1685,0x1686,0x1776,0x1841,0x184e,0x1885,0x19d3,0x1a1c,0x1a32,0x1a80
    };
    Text_SetLanguage(lang);
    CHECK(!choice_messages() && !selection_messages());
    for (unsigned i=0;i<sizeof cards/sizeof *cards;i++) {
        CHECK(!prompt(i&1,Card_GetName(cards[i])));
        for (int j=-1;j<=6;j++) {
            int id=Ov002_GetEffectOptionMessage(cards[i],j);
            CHECK(id>0 && id<0x20000);
            CHECK(!prompt((j+1)&1,DialogText_Get(id)));
        }
    }
    for (int i=1;i<=7;i++) CHECK(!prompt(i&1,Card_GetAttributeName(i)));
    for (int i=0;i<=12;i++) {
        char buf[256],ref[768],digits[8];
        snprintf(digits,sizeof digits,"%d",i);
        expand(ref,DialogText_Get(0x130),'d',digits);
        pc_request_number(buf,DialogText_Get(0x130),i);
        CHECK(!strcmp(buf,ref) && !prompt(i&1,buf));
    }
    CHECK(!prompt(0,"@3Alpha@4B@7eta"));
    return 0;
}

#include "review_sort.inc"
#include "review_headings.inc"
#include "review_filtered.inc"
int main(int argc,char **argv) {
    CHECK(!merge_cases());
    CHECK(duel_records_load("duel-records.bin"));
    CHECK(argc==2 && card_open_eur(argv[1]) && !callbacks());
    void *sdat=func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    void *sounds=func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    Text_LoadHalfWidthFonts(15);
    int baseline=duel_live_bytes(0);
    int ids[]={0x8c,0x45,0x143,0x13,0xd1,0xd2,0xd3,0x60};
    unsigned tests=0, counts=0;
    for (int lang=1;lang<=5;lang++) {
        gSave.language=lang;
        CardData_Load(lang);
        if (lang==1) CHECK(!menu_rows() && !hand_requests() && !filtered_tributes() && !ritual_field());
        if(lang==1) puts("20 packed kind-10 replies and ritual queue checks");
        CHECK(!filtered_requests(4000+(int)(duel_block_length(cards.indices)/2)));
        char out[256],ref[768],second[256];
        for (int id=4000;id<4000+(int)(duel_block_length(cards.indices)/2);id++) {
            const char *name=Card_GetName(id);
            if (!*name) continue;
            for (unsigned j=0;j<sizeof ids/sizeof *ids;j++) {
                const char *fmt=DialogText_Get(ids[j]);
                CHECK(strlen(fmt)+strlen(name)<sizeof ref);
                expand(ref,fmt,'s',name);
                CHECK(strlen(ref)<sizeof out);
                pc_expand_text(out,fmt,"%s",name);
                CHECK(!strcmp(out,ref));
                if (ids[j]==0xd1) {
                    const char *next=Card_GetName(0x10bc);
                    CHECK(strlen(out)+strlen(next)<sizeof ref);
                    expand(ref,out,'s',next);
                    CHECK(strlen(ref)<sizeof second);
                    pc_expand_text(second,out,"%s",next);
                    CHECK(!strcmp(second,ref));
                }
                tests++;
            }
        }
        /* EUR 0229cde8 appends decimal remainders for nonnegative values.
         * Cover all phase counts and both graveyards, including neighbors. */
        static const int messages[]={0x119,0x37,0x11d,0x5a,0x4e,0x4c,0x116,0x71,0xc,0xa1};
        for (unsigned j=0;j<sizeof messages/sizeof *messages;j++) {
            const char *fmt=DialogText_Get(messages[j]);
            CHECK(fmt && *fmt && strlen(fmt)+3<sizeof out);
            for (int n=0;n<=200;n++) {
                char digits[16]={0};
                int pos=15, v=n;
                do {
                    digits[--pos]=(char)('0'+v%10);
                    v/=10;
                } while (v);
                expand(ref,fmt,'d',digits+pos);
                pc_request_number(out,fmt,n);
                CHECK(!strcmp(out,ref));
                counts++;
            }
        }
        for (int i=0;i<3;i++) {
            const char *fmt=DialogText_Get(i==2 ? 0x9b : 2);
            CHECK(strlen(fmt)<255);
            expand(ref,fmt,'d',i==1 ? "3" : "2");
            pc_request_number(out,fmt,i==1 ? 3 : 2);
            CHECK(!strcmp(out,ref));
        }
        CHECK(!prompts(lang) && !effect_questions() && !queued_prompts());
        GameText_Load(lang);
        CHECK(!labels() && !headings() && !button_cases() && !sorted_lists() && !markers(&cards) && !open_lists() && !choices_height() && !scorpion_choice() && !selection_images());
        GameText_Free();
        CardData_Free();
        CHECK(duel_live_bytes(0)==baseline);
    }
    CHECK(!strip_assets() && !cursor_cases() && !close_cases());
    puts("14 strip uploads checked across 128 KiB");
    puts("34 cursor states and 100 close cases");
    Text_FreeFonts();
    puts("6225 selection images and BG maps, 1480 list moves");
    puts("2310 longest-choice layouts and 40 mode-1 Scorpion starts");
    pc_sound_close();
    pc_effect_detach();
    puts("740 list openings and 2570 heading formats");
    puts("160 sorted lists");
    puts("58360 card marker rows");
    puts("90 button records and 1440 two-layer maps");
    puts("30 headings, 30720 tile map cells");
    puts("10240 action masks, 150 action and 20 result labels");
    puts("760 queued prompt routes");
    puts("220 effect messages and 40 end phase branches");
    puts("90 choice prompts from nine EUR dispatch keys");
    puts("370 selection prompts across five languages OK");
    puts("1725 gated and rendered duel prompts OK");
    CHECK(tests>10000 && counts==10050);
    printf("%u bounded number formats OK\n",counts);
    printf("31 filter IDs, 14 slot dispatches, 15 numbers and %u name formats OK\n",tests);
    return 0;
}
