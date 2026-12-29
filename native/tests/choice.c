// Isolated drawing, selection and branch checks. The VM still rejects command 9.
#define main gx_program_main
#include "../main.c"
#undef main
#include <stdlib.h>
#include "host2d.h"
#include "card.h"
#include "choice_widget.h"
#include "../script_vm.c"
#include <stdint.h>
extern char *choice_text[2];
extern unsigned char data_ov000_021c758c[];
extern void func_ov000_021ae394(unsigned,char *,char *,unsigned);
extern void func_ov000_021ae69c(void);
extern unsigned func_ov000_021b2214(void);
extern int func_ov000_021b2208(void);
typedef struct { short x,y,w,h; } Entry;
typedef struct { Entry header; Entry entries[4]; } Table;
Table data_ov000_021b56b4[3];
void *choice_window(void) { return data_ov000_021c758c+0x38; }
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"choice check %d %s\n",__LINE__,#x); return 1; } } while (0)
static void input(int key,int touch,int x,int y) {
    host_controls((Input){.pressed=key,.touch=touch,.x=x,.y=y});
    func_ov000_021ae69c();
}
static int choice_result(int *arg) { (void)arg; return func_ov000_021b2214(); }
extern void func_ov000_021adfc4(char *,char *);
extern int trigger_text(void);
extern void choice_release(void);
extern char *func_ov000_021b1e40(char *);
extern void func_ov000_021b2198(unsigned);
struct TaskArgs { unsigned index; int first,second; };
extern int func_ov000_021b21b8(struct TaskArgs *);
static int invoke_choice(int *a) {
    struct TaskArgs cmd={(unsigned)a[0],a[1],a[2]};
    return func_ov000_021b21b8(&cmd);
}
extern char *func_02018b94(void);
static int substitutions(void) {
    data_02104f4c.nameLanguage=3;
    strcpy(data_02104f4c.name,"DeSmuMa");
    char *s=func_ov000_021b1e40("PLAYER_NAME()!");
    CHECK(!strcmp(s,"DeSmuMa!"));
    free(s);
    unsigned char *state=(unsigned char *)func_02018b94();
    unsigned opponent=4000u<<14,player=4001;
    memcpy(state+0x14,&opponent,4);
    memcpy(state+0x18,&player,4);
    s=func_ov000_021b1e40("OWNCARD()/YOURCARD()");
    const unsigned short *ids=func_02006c0c("bin/CARD_IntID.bin",4,0);
    const unsigned *offsets=func_02006c0c("bin/CARD_Indx_F.bin",4,0);
    const char *names=func_02006c0c("bin/CARD_Name_F.bin",4,0);
    CHECK(ids && offsets && names);
    char expected[256];
    int n=snprintf(expected,sizeof expected,"%s/%s",names+offsets[2*ids[0]],names+offsets[2*ids[1]]);
    CHECK(n>0 && (unsigned)n<sizeof expected && !strcmp(s,expected));
    free(s);
    char *base=func_02006c0c("bin/PACK_NameFRA.bin",4,0);
    unsigned *idx=func_02006c0c("bin/PACK_IndxFRA.bin",4,0);
    CHECK(base && idx);
    for (int i=0;i<27;i++) {
        state[0x1a]=i;
        s=func_ov000_021b1e40("YOURPACK()");
        CHECK(!strcmp(s,base+idx[i*2]));
        free(s);
    }
    return 0;
}
// Exercise the original result branch in isolation. The game entry point
// must still reject command 9 until the visible window is available.
static int branch_test(void) {
    data_02104f4c.language=3;
    CHECK(trigger_text());
    unsigned script=script_file("BSC/CH01_3_0.bysc",4,0);
    CHECK(script && card_length(card_handle(script))==148*sizeof(struct Instruction));
    struct Instruction *code=card_handle(script);
    struct OverlayState *vm=&data_ov000_021c8c40;
    vm->code=script;
    vm->sp=5;
    vm->pc=67;
    CHECK(!script_ready());
    CHECK(!substitutions());
    func_ov000_021b2198(0);
    data_ov000_021b68ec[9]=invoke_choice;
    for (int i=0;i<8;i++) {
        vm->pc=67;
        vm->sp=5;
        CHECK(script_ready());
        func_ov000_021b1444();
        CHECK(vm->pc==71 && vm->sp==5);
        CHECK(!strcmp(choice_text[0],func_ov000_021b32f4(1136)));
        CHECK(!strcmp(choice_text[1],func_ov000_021b32f4(1137)));
        func_ov000_021adfc4(choice_text[0],choice_text[1]);
        choice_release();
        CHECK(!choice_text[0] && !choice_text[1]);
    }
    puts("Command 9 read, rendered and released both script messages eight times");
    data_ov000_021b68ec[9]=NULL;
    vm->pc=72;
    CHECK(!script_ready());
    data_ov000_021b68ec[11]=choice_result;
    CHECK(script_ready());
    struct Instruction copy[148];
    memcpy(copy,code,sizeof copy);
    unsigned budget=148;
    copy[104].b=9; /* The unselected arm must be checked too. */
    CHECK(!valid_path(copy,148,72,5,&budget,0));
    copy[104]=code[104];
    budget=148;
    copy[75].a=148;
    CHECK(!valid_path(copy,148,72,5,&budget,0));
    budget=148;
    CHECK(!valid_path(code,148,75,0,&budget,0));
    for (int selection=1;selection<=2;selection++) {
        func_ov000_021ae394(0,NULL,NULL,0);
        data_ov000_021c758c[0x2ab]=4;
        if (selection==2) input(128,0,0,0);
        input(1,0,0,0);
        CHECK(func_ov000_021b2214()==(unsigned)selection);
        vm->pc=72;
        CHECK(script_ready());
        func_ov000_021b1444();
        CHECK(vm->pc==(selection==1?79:105) && vm->sp==5);
    }
    puts("CH01_3_0 result branch: original VM reached 79 and 105, invalid operands rejected");
    return 0;
}

extern void *func_0201d530(int),*func_0201d4b4(int);
extern void Text_LoadSingleByteFonts(int);
extern int host_text_bg(GraphicsLoadRequest *);
static int background_test(void) {
    for (int n=2;n<=4;n++) {
        char path[]="Map/Menue_2Tak.LZ5bg";
        path[10]=(char)('0'+n);
        u8 *file=func_02006c0c(path,4,0);
        CHECK(card_length(file)==2564);
        for (int layer=0;layer<=3;layer+=3) {
            GraphicsLoadRequest bg;
            func_0201d47c(&bg);
            bg.file=file;
            bg.layer=layer;
            bg.tileOffset=0x20;
            bg.paletteOffset=0x180;
            bg.unk20=32;
            unsigned short control=0x600;
            memcpy(host_io+8+2*layer,&control,2);
            u8 *pal=host_palette+0x180;
            pal[-1]=pal[32]=0xab;
            CHECK(host_text_bg(&bg));
            CHECK(!memcmp(pal,file+28,32) && pal[-1]==0xab && pal[32]==0xab);
            CHECK(!memcmp(host_vram+32,file+2104,416));
            for (int i=0;i<768;i++) {
                unsigned short src,dst;
                memcpy(&src,file+568+i*2,2);
                memcpy(&dst,host_vram+0x3000+i*2,2);
                CHECK(dst==src+0xc001);
            }
            bg.unk20=0;
            CHECK(!host_text_bg(&bg));
        }
    }
    puts("Six original background map relocations and partial palette loads passed");
    return 0;
}
static int draw_test(void) {
    FILE *f=fopen("character.bin","rb");
    CHECK(f && fread(&art,sizeof art,1,f)==1 && !memcmp(art.magic,"CHR2",4));
    fclose(f);
    Text_LoadSingleByteFonts(4);
    unsigned display=1u<<24 | 2u<<27;
    memcpy(host_io,&display,4);
    for (int i=0;i<10;i++) {
        int layer=i%5,sub=i/5;
        if (layer==4) {
            CHECK(!func_0201d4b4(i) && func_0201d530(i)==host_obj_tiles[sub]);
            continue;
        }
        unsigned short control=(layer<<2)|((layer+1)<<8);
        memcpy(host_io+4096*sub+8+2*layer,&control,2);
        CHECK(func_0201d530(i)==host_vram+(sub?0x80000:0x10000)+layer*0x4000);
        CHECK(func_0201d4b4(i)==host_vram+(sub?0x80000:0x20000)+(layer+1)*0x800);
    }
    CHECK(!func_0201d530(-1) && !func_0201d530(10));
    unsigned char *tiles=func_0201d530(2);
    unsigned short *map=func_0201d4b4(2);
    data_02104f4c.language=3;
    char lines[]="Oui\nNon\nOui\nNon";
    for (int n=2;n<=4;n++) {
        char title[]="Test";
        func_ov000_021ae394(n-2,title,lines,0);
        tiles[31]=tiles[0x2820]=0x7b;
        func_ov000_021adfc4(title,lines);
        CHECK(map[0]==0xd001 && map[63]==0xd040);
        CHECK(tiles[31]==0x7b && tiles[0x2820]==0x7b);
        for (int j=0;j<n;j++) {
            int start=data_ov000_021b56b4[n-2].entries[j].y/8*32;
            int tile=65+64*j;
            for (int k=0;k<64;k++) CHECK(map[start+k]==0xd000+tile+k);
            unsigned ink=0;
            for (int k=0;k<2048;k++) ink|=tiles[32*tile+k];
            CHECK(ink);
        }
    }
    puts("BG/OBJ selectors and nine original choice rows drawn");
    return 0;
}
extern void func_0201d5c0(int,int);
static int widget_test(void) {
    func_02005bfc(3);
    for (int engine=1;engine<=2;engine++) {
        int shift=engine==1?2:1;
        int offset=engine==1?0x1d400:0x4000;
        func_0201d5c0(engine==1?4:9,shift);
        ChoiceWidget *w=&choice_widget;
        func_ov000_021b3314(w,32,2,offset,engine,0,16,14,10,5);
        CHECK(!w->dirty && !w->enabled && w->slot==16 && w->palette==14);
        func_ov000_021b3544(w);
        func_ov000_021ae2cc(engine);
        CHECK(!w->source && w->font==12 && w->mode==1);
        CHECK(w->x==(118<<12) && w->y==(data_ov000_021b56b4[2].entries[engine-1].y<<12));
        func_ov000_021b3544(w);
        CHECK(!w->dirty && w->enabled);
        unsigned ink=0;
        for (int k=0;k<2048;k++) ink|=host_obj_tiles[engine-1][offset+k];
        CHECK(ink);
        func_02005e20(engine);
        CHECK(host_obj_shown[engine-1]==16);
        for (int k=0;k<16;k++) {
            unsigned short attr[3];
            memcpy(attr,host_oam+1024*(engine-1)+8*(15-k),6);
            CHECK(attr[0]==0x4400+(w->y>>12)+8*(k/8) && attr[1]==0x4000+118+32*(k%8));
            CHECK(attr[2]==0xe000+(offset>>(shift+5))+((k*4)>>shift));
        }
    }
    puts("Original choice widget submitted 16 sprites per engine at independent OBJ shifts");
    return 0;
}
extern CellAnimation *choice_cursor[2];
extern void choice_tick(void),choice_buttons_release(void);
static int wait_choice(int *arg) { (void)arg; return func_ov000_021b2208(); }
static int cursor_test(void) {
    SpriteFiles files={"map/Menu_Cursor.LZNCER","map/Menu_Cursor.LZNANR",
                       "map/Menu_Cursor.LZNCGR","map/Menu_Cursor.LZNCLR"};
    AnimationBank *bank=NULL;
    CellBank *cells=NULL;
    void *loaded[2]={0};
    const unsigned char *raw=func_02006c0c(files.nanr,4,0);
    CHECK(card_length(raw)>=48 && raw[24]==2 && !raw[25]);
    // Replay real commands 9, 10 and 11 with the map's mode-0 callback.
    // Only the input fixture uses absolute ticks. No cartridge stalls here.
    struct OverlayState *vm=&data_ov000_021c8c40;
    data_ov000_021b68ec[9]=invoke_choice;
    data_ov000_021b68ec[10]=wait_choice;
    for (int cycle=0;cycle<3;cycle++) {
        func_0201ef90(&bank,&cells,choice_cursor,0x1c400,0x1a0,1,&files,0,32,loaded);
        CHECK(choice_cursor[0] && choice_cursor[1]);
        func_02005bfc(1);
        memset(data_ov000_021c758c,0,0x2b8);
        memset(host_io,0,sizeof host_io);
        unsigned display=0x30067; // initial mask from the independent run
        memcpy(data_ov000_021c758c+0x2ac,&display,4);
        vm->pc=67;
        vm->sp=5;
        int down=cycle!=1;
        int confirm=11760+(cycle==2?17:0);
        int tick=11672;
        for (;tick<11900;tick++) {
            func_02005ca0(1);
            int key=(down && tick==11710)?128:tick==confirm?1:0;
            host_controls((Input){.pressed=key});
            CHECK(script_ready());
            func_ov000_021b1444();
            if (vm->pc!=71) break;
            unsigned phase=data_ov000_021c758c[0x2ab];
            choice_tick();
            func_02005e20(1);
            if (phase>=3 && phase<=5) {
                CHECK(host_obj_shown[0]>0);
                for (int i=0;i<host_obj_shown[0];i++)
                    CHECK((host_oam[8*i+1]&0x1c)==4);
            }
            if (!cycle && tick>=11709 && tick<=11727) {
                int y;
                unsigned flags;
                memcpy(&y,data_ov000_021c758c+0x188,4);
                memcpy(&flags,data_ov000_021c758c+0x2a4,4);
                printf("cursor %d %d %u\n",tick,y,(flags>>13)&255);
            }
        }
        CHECK(tick==confirm+45 && vm->pc==72 && vm->sp==5);
        CHECK(!choice_text[0] && !choice_text[1] && func_ov000_021b2208());
        CHECK(func_ov000_021b2214()==(down?2u:1u));
        func_ov000_021b1444();
        CHECK(vm->pc==(down?105:79));
        printf("Window completed at %d, result branch %d\n",tick,vm->pc);
        choice_buttons_release();
        func_0201ef3c(bank,choice_cursor,loaded);
        CHECK(!choice_cursor[0] && !choice_cursor[1] && !loaded[0] && !loaded[1]);
    }
    return 0;
}
int main(void) {
    CHECK(event_open());
    FILE *f=fopen("choice.bin","rb");
    CHECK(f && fread(data_ov000_021b56b4,1,120,f)==120 && fgetc(f)==EOF);
    fclose(f);
    unsigned char *phase=data_ov000_021c758c+0x2ab;
    for (int i=0;i<3;i++) {
        char header[]="test",lines[]="rows";
        func_ov000_021ae394(i,header,lines,0);
        CHECK(choice_text[0]==header && choice_text[1]==lines && (uintptr_t)header>UINT32_MAX);
        CHECK(*phase==1 && func_ov000_021b2214()==1 && !func_ov000_021b2208());
        *phase=4; // fixture at the input step after fade-in
        input(64,0,0,0);
        CHECK(func_ov000_021b2214()==(unsigned)i+2);
        input(128,0,0,0);
        CHECK(func_ov000_021b2214()==1);
        input(1,0,0,0);
        CHECK(*phase==5);
        for (int j=0;j<i+2;j++) {
            Entry e=data_ov000_021b56b4[i].entries[j];
            func_ov000_021ae394(i,header,lines,0);
            *phase=4;
            input(0,1,e.x+e.w/2,e.y+e.h/2);
            // The original TP sampler defers an edge on a shared coordinate.
            if (!func_02006164()) input(0,1,e.x+e.w/2,e.y+e.h/2);
            CHECK(func_02006164());
            CHECK(func_ov000_021b2214()==(unsigned)j+1 && *phase==4);
            input(0,0,0,0);
            if (!func_0200617c()) input(0,0,0,0);
            CHECK(func_0200617c());
            CHECK(*phase==5);
            host_controls((Input){0});
        }
        func_ov000_021ae394(i,header,lines,1);
        *phase=4;
        input(2,0,0,0);
        CHECK(*phase==6 && !func_ov000_021b2214());
    }
    CHECK(!background_test());
    CHECK(!draw_test());
    CHECK(!widget_test());
    CHECK(!branch_test());
    CHECK(!cursor_test());
    puts("EUR 2/3/4 choices, arrows, confirm, nine touch targets and cancel passed");
    return 0;
}
