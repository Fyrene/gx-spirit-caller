/* Compile the original merge in the test only. Its two pointers widen with
 * the host compiler. No substituted loop, comparator or allocator. */
#define Ov002_MergeSortCardList eur_merge
#include "../../src/overlay002/Ov002_MergeSortCardList.c"
#undef Ov002_MergeSortCardList
extern const int gCardTableLength;
extern int Card_GetAttack(int),Card_GetDefence(int),Card_IsMonster(int),Card_GetFrame(int);
extern unsigned Card_GetLevel(int),Card_GetIcon(int);
_Static_assert(sizeof(ent_t)==4 && offsetof(PcMenu,count)==0x24 && offsetof(PcMenu,sort)==0x64 &&
               offsetof(PcMenu,entries)==offsetof(state_ov002_022ac8f0_t,f_68) &&
               offsetof(PcMenu,scratch)==offsetof(state_ov002_022ac8f0_t,f_6c),"EUR widened merge");
static int merge_cases(void) {
    static ent_t ref[1462],buf[732];
    static int words[1462],scratch[732];
    state_ov002_022ac8f0_t old={.f_68=ref,.f_6c=buf};
    PcMenu now={.entries=words,.scratch=scratch};
    CHECK(gCardTableLength==1460);
    for(int n=0;n<=1460;n++){
        for(int i=0;i<n+2;i++){
            ref[i].h[0]=n+1-i;
            ref[i].h[1]=(u16[]){0xffff,0x8000,0x7fff,0,1,1,0xffff,0}[i%8];
        }
        memcpy(words,ref,(n+2)*4);
        memset(buf,0x33,sizeof buf);
        memcpy(scratch,buf,sizeof scratch);
        eur_merge(&old,1,n);
        Ov002_MergeSortCardList(&now,1,n);
        CHECK(!memcmp(words,ref,(n+2)*4) && !memcmp(scratch,buf,sizeof buf));
        CHECK(scratch[n/2+1]==0x33333333);
    }
    puts("1461 EUR merge comparisons");
    return 0;
}
static int sorted_lists(void){
    static int entries[1460];
    static ent_t expected[1460],work[731];
    state_ov002_022ac8f0_t ref={.f_68=expected,.f_6c=work};
    PcMenu *m=pc_menu_state();
    int live=duel_live_bytes(0);
    for(int kind=74;kind<=77;kind++){
        int collection=kind>=75;
        int n=collection?1459:255;
        gOv002_CardList=(PcListState){.phase=collection?kind:1,.count=n};
        *m=(PcMenu){.mode=-gOv002_CardList.phase,.count=n};
        if(collection) m->ids=entries;
        else m->entries=entries;
        for(int i=0;i<n;i++){
            int id=Card_GetId(n-i);
            CHECK(id>0);
            if(!collection) gOv002_CardListCards[i]=(Ov002CardWord){.id=id};
            entries[i]=collection?id:n-i-1;
        }
        for(int sort=0;sort<8;sort++){
            for(int i=0;i<n;i++){
                int id=collection?entries[i]:gOv002_CardListCards[entries[i]].id;
                int keys[]={collection?Card_GetSortOrder(id):entries[i],Card_GetSortOrder(id),
                    65535-Card_GetAttack(id)-Card_IsMonster(id),
                    65535-Card_GetDefence(id)-Card_IsMonster(id),
                    65535-(int)Card_GetLevel(id),Card_GetFrame(id),(int)Card_GetAttribute(id),
                    16*(int)Card_GetType(id)+(int)Card_GetIcon(id)};
                expected[i].h[0]=entries[i];
                expected[i].h[1]=(u16)keys[sort];
            }
            eur_merge(&ref,0,n-1);
            m->scroll=m->index=7;
            Ov002_SortCardList(m,sort);
            CHECK(m->sort==sort && !m->scroll && !m->index && !pc_menu_slider(m)->position);
            CHECK(!m->scratch && (collection?m->entries==NULL && m->ids==entries:m->entries==entries));
            for(int i=0;i<n;i++) CHECK(entries[i]==expected[i].h[0]);
            CHECK(duel_live_bytes(0)==live);
        }
        *m=(PcMenu){0};
    }
    gOv002_CardList=(PcListState){0};
    return 0;
}

/* Address sub OBJ as 8x8 tiles. Keep the 6x8 digit pitch distinct from
 * the number of columns copied and leave the inactive rows poisoned. */
static void glyph(u8 *out,int x,int width,const u8 *src) {
    for(int y=4;y<12;y++) for(int col=x;col<x+width;col++)
        out[((y/8)*4+col/8)*64+(y%8)*8+col%8]=src[(y-4)*8+col-x];
}
static int markers(const DuelCardTables *cards){
    static int ids[1460];
    for(int i=1;i<1460;i++) ids[i-1]=Card_GetId(i);
    u8 *tiles=host_obj_tiles[1]+(3*256+122)*64;
    u8 *icons=host_obj_tiles[1]+(4*256+58)*64;
    for(int i=0;i<14*64;i++) icons[i]=(u8)(i*13+i/64+1);
    PcMenu m={.mode=-75,.ids=ids};
    for(int mode=0;mode<8;mode++)for(int first=0;first<1459;first+=6){
        m.sort=mode;
        m.scroll=first;
        int n=1459-first;
        gOv002_CardList.count=n<6?n:1459;
        m.count=gOv002_CardList.count;
        if(n>6)n=6;
        m.ids=ids;
        if(n<6){m.ids=ids+first; m.scroll=0;}
        u8 ref[6*512];
        memset(ref,0xa5,sizeof ref);
        memset(tiles-1,0xa5,sizeof ref+2);
        Text_InitArea(&gTextState,4,2);
        for(int i=0;i<n;i++){
            int id=ids[first+i];
            u8 *row=ref+i*512;
            if(mode==0 || mode==1 || mode==5){
                char text[8]={0};
                char *name=Card_GetName(id);
                CHECK(name>=cards->names && (size_t)(name-cards->names)+4<=duel_block_length(cards->names));
                memcpy(text,name,4);
                memset(row,0,512);
                for(int len=4;len>0;len--){
                    text[len]=0;
                    Text_Draw8bppWithPalette(&gTextState,text,(char *)row,4,2,12);
                    if(Text_IsFinished(&gTextState)) break;
                }
            }else if(mode>=2 && mode<=4 && Card_IsMonster(id)){
                int val=mode==2?Card_GetAttack(id):mode==3?Card_GetDefence(id):(int)Card_GetLevel(id);
                CHECK(val>=0 && val<10000);
                char digits[8];
                int length=snprintf(digits,sizeof digits,"%d",val);
                memset(row,0,512);
                glyph(row,mode==4?6:0,8,icons+(mode-2)*64);
                for(int j=0;j<length;j++)
                    glyph(row,(mode==4?20:26)-6*j,6,icons+(4+digits[length-1-j]-'0')*64);
            }
        }
        Ov002_DrawListCardDetails(&m);
        CHECK(!memcmp(tiles,ref,sizeof ref) && tiles[-1]==0xa5 && tiles[sizeof ref]==0xa5);
    }
    gOv002_CardList.count=0;
    return 0;
}

#include "card_text.h"
extern int Ov002_GetListSelectionLimit(void);
extern int Script_SetSharedValue(unsigned,unsigned),Script_GetSharedValue(int);
static int open_lists(void) {
    PcMenu *m=pc_menu_state();
    PcSliderState *slider=pc_menu_slider(m);
    int live=duel_live_bytes(0);
    for(int fmt=0x250;fmt<=0x251;fmt++){
        const char *f=DialogText_Get(fmt);
        CHECK(strlen(f)+4<256 && strchr(f,'%') && !strncmp(strchr(f,'%'),"%d",2) &&
              !strchr(strchr(f,'%')+2,'%'));
        for(int i=0;i<=256;i++){
            char digits[8],ref[256],out[256];
            snprintf(digits,sizeof digits,"%d",i);
            expand(ref,f,'d',digits);
            int bytes=snprintf(out,sizeof out,f,i);
            CHECK(bytes>=0 && bytes<256 && !strcmp(out,ref));
        }
    }
    for(int i=0;i<7;i++) gOv002_CardListCards[i]=(Ov002CardWord){.id=4007+i};
    for(int kind=1;kind<=74;kind++) for(int away=0;away<2;away++){
        int n=6+away;
        gOv002_DuelInfo.local=kind&1;
        gOv002_CardList=(PcListState){.phase=kind,.player=(kind&1)^away,.count=n};
        int limit=Ov002_GetListSelectionLimit();
        int fmt=kind<=4?0x246+(kind-1)*2+away:kind==5?0x24e:kind==72?0x252:0x24f;
        if(kind>=8 && kind<=38) fmt=0x250;
        if(kind>=41 && kind<=71) fmt=0x251;
        char out[256],digits[8];
        const char *f=DialogText_Get(fmt);
        CHECK(strlen(f)+4<sizeof out && limit>=0 && limit<=7);
        snprintf(digits,sizeof digits,"%d",limit);
        expand(out,f,'d',digits);
        /* Enter from the card panel. Check the real transition back to
         * the board without starting a second script in this fixture. */
        int focus=1;
        memcpy(gOv002_SubBg3Transform+16,&focus,4);
        gCardText=(PcCardText){.active=1,.background=2,.foreground=3};
        Script_SetSharedValue(0,0x24);
        gOv002_ActionMenu.preference=3;
        gOv002_ActionMenu.pressed=0;
        Ov002_OpenCardListDialog(m,kind);
        pc_audio_silent_tick();
        memcpy(&focus,gOv002_SubBg3Transform+16,4);
        CHECK(!focus && !gCardText.active && Script_GetSharedValue(0)==0x20);
        CHECK(!gOv002_ActionMenu.preference && gOv002_ActionMenu.pressed==1);
        CHECK(m->active && m->mode==-kind && m->count==n && m->scroll==0 &&
              m->index==0 && !m->sort && !m->cursor && !m->selection && m->f34==21);
        CHECK(m->entries && !m->ids && !m->scratch);
        for(int i=0;i<n;i++) CHECK(m->entries[i]==i);
        int multi=limit>1 || kind==72;
        CHECK(m->options==(multi?3:1) && m->buttons[0].kind==(kind<=5?1:multi?11:10));
        if(multi) CHECK(m->buttons[1].kind==14 && m->buttons[2].kind==13 &&
                         !m->buttons[2].f0 && !m->buttons[2].state);
        CHECK(slider->active==away);
        if(away) CHECK(slider->selected==-1 && slider->x==32 &&
            slider->y==105+88+((((const u8 *)&gSave)[4]&16)?0:16)-21*4 && slider->extent==22 &&
            slider->offset==24 && slider->min==24 && slider->max==144 &&
            slider->enabled && slider->start==0 && slider->end==1 && slider->page==6);
        char tiles[0x680]={0};
        Text_InitArea(&gTextState,26,2);
        Text_DrawWithOutline(&gTextState,out,tiles,4,1,12);
        CHECK(!memcmp((u8 *)G2S_GetBG2CharPtr()+64,tiles,sizeof tiles));
        if(away){
            static const int indices[]={5,6,1,0};
            for(int j=0;j<4;j++){
                int k=indices[j],scroll=j==1 || j==2;
                u16 prev=gOv002_CardListAreas[k];
                gOv002_CardListAreas[k]=(j&1)?0xff00:0xff;
                m->buttons[1].state=m->buttons[2].state=7;
                Ov002_DrawDialogChoice(m,k);
                CHECK(m->index==k && m->scroll==scroll && slider->position==scroll);
                if(kind!=4) CHECK(m->choice==(kind==74?1:4007+k));
                if(multi){
                    CHECK(m->buttons[1].f0==!(j&1) && m->buttons[2].f0==(j&1));
                    CHECK(!m->buttons[1].state && !m->buttons[2].state);
                }else CHECK(m->buttons[1].state==7 && m->buttons[2].state==7);
                gOv002_CardListAreas[k]=prev;
            }
        }
    }
    gOv002_CardList=(PcListState){0};
    Ov002_BuildCardListIndices(m);
    CHECK(!m->entries && !m->ids && duel_live_bytes(0)==live);
    return 0;
}

/* These rows are checked independently against the raw overlay by
 * review_domains.py. Verify the untouched holes and all palette banks. */
static int strip_assets(void) {
    static const struct { const char *name; int dest; } rows[]={
        {"sort_on",0xc180},{"sort_icon",0xc380},{"card_owner",0xca80},
        {"card_posi",0xce80},{"card_state",0xd480},{"cursor_sel2",0xda80},
        {"attr_obj",0xea80},{"type_obj",0xf380},{"icon_obj",0x10880},
        {"info_obj",0x10e80},{"card_font",0x10f80},{"scroll_box",0x11200},
        {"scroll_l",0x11600},{"scroll_r",0x11a00}
    };
    static u8 expected[0x20000];
    u8 palettes[2048];
    int live=duel_live_bytes(0);
    memset(expected,0x55,sizeof expected);
    memcpy(host_obj_tiles[1],expected,sizeof expected);
    memcpy(palettes,host_palette,sizeof palettes);
    for(int i=0;i<14;i++){
        char path[64];
        snprintf(path,sizeof path,"/duel2d/%s.LZ5bg",rows[i].name);
        u8 *f=File_Load(path,4,0);
        int j=i==5?60:540;
        CHECK(f && duel_block_length(f)>=(size_t)j+32 && !memcmp(f+j,"OBJD",4));
        u32 meta,n;
        memcpy(&meta,f+j+12,4);
        memcpy(&n,f+j+28,4);
        size_t start=j+32+((meta+3u)&~3u);
        CHECK(n && start+n<=duel_block_length(f) && n<=sizeof expected-rows[i].dest);
        memcpy(expected+rows[i].dest,f+start,n);
        Memory_Free(f);
    }
    Ov002_LoadCardListSprites(pc_menu_state());
    CHECK(!memcmp(host_obj_tiles[1],expected,sizeof expected));
    CHECK(!memcmp(palettes,host_palette,sizeof palettes) && duel_live_bytes(0)==live);
    return 0;
}
