// Deliberately separate from the game entry point. No hand-built opponent or scene.
#include <stddef.h>
#include "host2d.h"
#include "duel.h"
#include "card_context.h"
#include "nitro/gx_load.h"
#include "game/ov002_duel.h"
#include <stdlib.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"check failed line %d: %s\n",__LINE__,#x); exit(1); } } while (0)
#include <stdio.h>

extern void func_ov002_021ae7b8(void);
extern int func_ov002_021b00e8(int,int);
extern void func_ov002_022b2660(int,int,int,int);
extern unsigned func_0202b878(int),func_0202b890(int),func_0202b8a8(int);
extern unsigned func_0202b8c0(int),func_0202b8d8(int),func_0202b0e0(int);
extern int func_0202e234(int),func_0202b8f0(int),func_0202b920(int);
extern int func_0202e2f8(int),func_0202e2c8(int),func_0202de9c(int);
extern unsigned char data_ov002_022d0f98[],data_ov002_022cf17c[];
extern int data_ov002_022cd744[];
extern void func_ov002_021ba1a0(int,const Ov002CardWord *);
extern void func_ov002_021ba1e8(int,const Ov002CardWord *);
extern void func_ov002_021ae400(int,intptr_t);
extern int func_ov002_021ae484(intptr_t);
extern int func_ov002_021ae4a0(intptr_t,int);

// Test-only observer for the argument boundary. Never linked into a game.
static int commands;
static const char text_probe[]="ABI";
int func_ov002_0229ade0(int command,int mode,intptr_t text,int bits) {
    CHECK(command==49 && mode==commands && text==(intptr_t)text_probe);
    CHECK(bits==(mode==2?123:0));
    return ++commands;
}
static void check_abi(void) {
    CHECK((uintptr_t)text_probe>UINT32_MAX);
    data_ov002_022cd744[0]=1;
    func_ov002_021ae400(0,(intptr_t)text_probe);
    CHECK(commands==0);
    data_ov002_022cd744[0]=0;
    func_ov002_021ae400(0,(intptr_t)text_probe);
    CHECK(func_ov002_021ae484((intptr_t)text_probe)==2);
    CHECK(func_ov002_021ae4a0((intptr_t)text_probe,123)==3);
    for (int side=0;side<2;side++) {
        Ov002CardWord card={.id=4100+side,.player=side,.index=35};
        func_ov002_021ba1a0(side,&card);
        func_ov002_021ba1e8(side,&card);
        CHECK(data_ov002_022cf16c.players[side].deckCount==1);
        CHECK(data_ov002_022cf16c.players[side].extraCount==1);
        CHECK(!memcmp(&data_ov002_022cf16c.players[side].deck[0],&card,sizeof card));
        CHECK(!memcmp(&data_ov002_022cf16c.players[side].extra[0],&card,sizeof card));
    }
    puts("Duel ABI: 3 dispatch callers and 2 card lists passed");
}
static uint16_t ids[3040];
static uint32_t props[1460][2];
static void read_table(const char *path,long offset,void *dst,size_t n) {
    FILE *f=fopen(path,"rb");
    CHECK(f && !fseek(f,offset,SEEK_SET) && fread(dst,1,n,f)==n);
    fclose(f);
}
extern int func_0202b950(int),func_0202b980(int),func_0202e270(int);
extern int func_0202e310(int),func_0202e328(int),func_0202e340(int);
extern int func_0202eab0(int),func_0202e8ec(int);
extern int duel_records_load(const char *);
extern void *func_ov002_0223b3cc(unsigned short);
extern int func_ov002_022b84c0(void *,int *,int *);
extern uint16_t data_ov002_022ca9bc[96][4],data_ov002_022ccd22[],data_ov002_022ccd24[];
extern unsigned char data_ov002_022d1910[];
extern short data_ov002_022cccc0[][3];

static void check_records(void) {
    CHECK(!duel_records_load("character.bin"));
    CHECK(duel_records_load("duel-records.bin"));
    CHECK((uintptr_t)data_ov002_022ccd24==(uintptr_t)data_ov002_022ccd22+2);
    for (int i=0;i<96;i++) {
        uint16_t key=data_ov002_022ca9bc[i][0];
        CHECK(key>=4000 && key<7040);
        CHECK(func_ov002_0223b3cc(key)==data_ov002_022ca9bc[i]);
    }
    CHECK(!func_ov002_0223b3cc(0));
    unsigned seen=0;
    for (unsigned i=0;i<16;i++) {
        if (i==11) continue;
        uint16_t pos=i<<1;
        memcpy(data_ov002_022d1910+0x90,&pos,2);
        int x,y,kind=data_ov002_022cccc0[i][0];
        CHECK(func_ov002_022b84c0(NULL,&x,&y));
        CHECK(x==(kind==1?0x16000:kind==2?0x15000:0x17000));
        CHECK(y==(kind==1?0x1500:kind==2?0xeb00:0));
        if ((unsigned)kind<3) seen|=1u<<kind;
    }
    CHECK(seen==7);
    puts("Private EUR records: 96 lookups, 15 board positions, adjacent aliases passed");
}

typedef struct { char pad[4]; int f4; char gap[44]; int f34; } TouchList;
extern int func_ov002_022a1890(TouchList *,int);
static void check_touch(void) {
    TouchList list={.f34=4};
    int x,y;
    host_touch(1,16,104);
    CHECK(func_02006164() && func_02006194() && !func_0200617c());
    CHECK(func_ov002_022a1890(&list,0));
    host_touch(1,240,109);
    CHECK(!func_02006164() && func_02006194() && !func_0200617c());
    CHECK(func_ov002_022a1890(&list,0) && !func_ov002_022a1890(&list,1));
    host_touch(0,0,0);
    func_02006148(&x,&y);
    CHECK(func_0200617c() && !func_02006194() && x==240 && y==109);
    host_touch(1,240,109);
    CHECK(func_020061ac() && !func_02006164());
    host_touch(1,240,109);
    CHECK(func_02006164());
    host_touch(0,0,0);
    host_touch(0,0,0);
    CHECK(func_0200617c());
    puts("Touch edges, drag, duel list bounds and repeat passed");
}

#include "nitro/fx_mtx.h"
static void check_affine(void) {
    struct Mtx22 m;
    uint32_t reg[4];
    func_0208b0f0(&m,3072,3072);
    G2x_SetBGyAffine_(0x04001030,&m,128,16,-12,-88);
    memcpy(reg,host_io+0x1030,sizeof reg);
    CHECK(reg[0]==192 && reg[1]==192u<<16);
    CHECK((int32_t)reg[2]==23*256 && (int32_t)reg[3]==-62*256);
    MTX_Rot22_(&m,4096,0);
    G2x_SetBGyAffine_((uintptr_t)reg,&m,128,16,0,0);
    CHECK(reg[0]==256u<<16 && reg[1]==0xff00);
    CHECK(reg[2]==112*256 && reg[3]==144*256);
    puts("BG affine scale, rotation, registers and shadow passed");
}
extern int IsValue12D3Or147E(int),func_020300bc(int),func_0203058c(int);
extern int func_02030608(int),func_02030808(int),func_02030c7c(int);
extern unsigned long long _u32_div_f(unsigned,unsigned);
extern int func_02034784(void);
extern void func_02032624(unsigned);
extern int func_0202b9b0(int);
extern u16 data_020be820[198],data_020be822[];
extern void func_0201d5c0(int,int);
extern int func_0201d5e8(int),func_0201e954(int);
static void check_obj_shifts(void) {
    CHECK(!func_0201e954(1) && !func_0201e954(2));
    func_0201d5c0(4,2);
    func_0201d5c0(9,2); // 0229a19c
    CHECK(func_0201e954(1)==2 && func_0201e954(2)==2);
    func_0201d5c0(4,0); // 022b303c
    func_0201d5c0(8,3);
    CHECK(!func_0201e954(1) && func_0201e954(2)==2);
    CHECK(!func_0201e954(3) && !func_0201d5e8(8));
    func_0201d5c0(9,0);
}
extern int func_0202e258(int),func_02021b38(int),func_0202224c(int);
extern int func_02022234(unsigned,unsigned),func_020216bc(void *,int);
extern void func_020216b0(void *,int,int);

static void check_script_values(void) {
    uint16_t blocks[2][37]={{0}};
    CHECK(func_02021b38(1)==1);
    for (int i=0;i<32;i++) {
        CHECK(!func_0202224c(i));
        CHECK(func_02022234(i,0x1ffff-i)==1);
        func_020216b0(blocks[0],i,0x18000+i);
        func_020216b0(blocks[1],i,-65535+i);
    }
    for (int i=0;i<32;i++) {
        CHECK(func_0202224c(i)==-1-i);
        CHECK(func_020216bc(blocks[0],i)==-32768+i);
        CHECK(func_020216bc(blocks[1],i)==1+i);
    }
    for (int j=0;j<2;j++) {
        for (int i=0;i<4;i++) CHECK(!blocks[j][i]);
        CHECK(!blocks[j][36]);
    }
    CHECK(func_02021b38(1)==1);
    for (int i=0;i<32;i++) CHECK(!func_0202224c(i));
}
extern void *func_ov002_021b9b64(int);
static void check_locations(void) {
    for (unsigned side=0;side<2;side++) {
        for (int i=0;i<11;i++) {
            Ov002CardWord *card=&data_ov002_022cf16c.players[side].slots[i].card;
            card->id=4007;
            card->index=10+i;
            card->player=side;
            CHECK(func_ov002_021b9b64(2*(10+i)+side)==card);
        }
#define ZONE(field,key) do { \
    data_ov002_022cf16c.players[side].field##Count=2; \
    Ov002CardWord *card=&data_ov002_022cf16c.players[side].field[1]; \
    card->index=key; card->player=side; \
    CHECK(func_ov002_021b9b64(2*key+side)==card); \
} while (0)
        ZONE(hand,21); ZONE(deck,22); ZONE(extra,23); ZONE(grave,24); ZONE(removed,25);
#undef ZONE
    }
    CHECK(!func_ov002_021b9b64(999));
    memset(&data_ov002_022cf16c,0,sizeof data_ov002_022cf16c);
}
extern int func_ov002_021b0b0c(int);
extern void func_ov002_021b0bdc(int,int),func_ov002_021b0b54(int,int);
static void check_statistics(void) {
    for (int id=0;id<53;id++) {
        func_ov002_021b0b54(id,42);
        func_ov002_021b0bdc(id,41);
        CHECK(func_ov002_021b0b0c(id)==42);
        func_ov002_021b0bdc(id,43);
        CHECK(func_ov002_021b0b0c(id)==43);
        func_ov002_021b0b54(id,0);
    }
}
int main(void) {
    check_statistics();
    check_locations();
    check_script_values();
    check_obj_shifts();
    CHECK((uintptr_t)data_020be822==(uintptr_t)data_020be820+2);
    for (int i=0;i<98;i++) {
        CHECK(data_020be820[2*i+1]<3);
        CHECK(func_0202b9b0(data_020be820[2*i])==data_020be820[2*i+1]);
    }
    CHECK(func_0202b9b0(-1)==3);
    MIi_CpuCopyFast(data_020b4728,DB_BG_PALETTE(0),32);
    for (int i=0;i<16;i++) CHECK(DB_BG_PALETTE(0)[i]==data_020b4728[i]);
    CHECK(_u32_div_f(13,5)==(3ULL<<32 | 2));
    CHECK(_u32_div_f(UINT32_MAX,0x80000000)==(0x7fffffffULL<<32 | 1));
    for (unsigned i=0;i<=3;i++) {
        func_02032624(i);
        CHECK(func_02034784()==(int)(i%3));
    }
    func_02032624(0);
    check_affine();
    func_0208e2f4((volatile u16 *)0x04001050,63,-12);
    CHECK(REG_DB_BLDCNT==255 && host_io[0x1054]==12);
    func_0208e2f4(&REG_BLDCNT,1,7);
    CHECK(REG_BLDCNT==129 && host_io[0x54]==7);
    CHECK(func_020300bc(0x17c9)==5 && !func_02030608(0x17c9));
    CHECK(func_02030608(0x1758));
    check_touch();
    check_records();
    read_table("character.bin",offsetof(CharacterAssets,internal),ids,sizeof ids);
    read_table("duel.bin",offsetof(DuelAssets,props),props,sizeof props);
    card_bind_tables(ids,props);
    for (int i=0;i<3040;i++) {
        int id=4000+i;
        CHECK(ids[i]<1460);
        uint32_t w=props[ids[i]][1];
        CHECK(func_0202b8d8(id)==(w&15));
        CHECK(func_0202b890(id)==((w>>4)&15));
        CHECK(func_0202b8a8(id)==((w>>8)&15));
        CHECK(func_0202b8c0(id)==((w>>12)&7));
        CHECK(func_0202b878(id)==((w>>15)&31));
        CHECK(IsValue12D3Or147E(id)==(id==0x12d3 || id==0x147e));
        int category=func_0202de9c(id),kind=func_020300bc(id);
        CHECK(func_0203058c(id)==(category && (category==2 || category==3 || kind>0)));
        int rank=func_02030c7c(id);
        CHECK(rank>=1 && rank<=3);
        if ((w&15)==7 || kind==2 || kind==4) CHECK(!func_02030808(id));
        unsigned bits=props[ids[i]][0]; int atk=(bits>>13)&511,def=(bits>>22)&511;
        CHECK(func_0202b950(id)==(atk==511?65535:10*atk));
        CHECK(func_0202b980(id)==(def==511?65535:10*def));
        CHECK(func_0202e310(id)==((w&15)==6));
        CHECK(func_0202e328(id)==((w&15)==7));
        CHECK(func_0202e340(id)==((w&15)==8));
        CHECK(func_0202e258(id)==!(w&15));
        CHECK(func_0202e270(id)==((0x1dea>>(w&15))&1));
        CHECK(func_0202eab0(id)==(func_0202e8ec(id)>0));
        CHECK(func_0202b8f0(id)==(atk==511?0:10*atk));
        CHECK(func_0202b920(id)==(def==511?0:10*def));
        CHECK(func_0202e2f8(id)==((w&15)==9));
        CHECK(func_0202e2c8(id)==(func_0202de9c(id)==3));
        CHECK(func_0202e234(id)==(((w>>4)&15)<8));
    }
    for (int i=0;i<1460;i++) CHECK(func_0202b0e0(i)==(props[i][0]&8191));
    CHECK(!func_0202e234(0) && !func_0202b0b4(7040));
    CHECK((uintptr_t)data_ov002_022cf17c==(uintptr_t)&data_ov002_022cf16c+16);
    data_ov002_022cd744[0]=2;
    func_ov002_021ae7b8();
    CHECK(data_ov002_022cf16c.phase==7 && data_ov002_022cf16c.linked);
    for (int i=0;i<2;i++) {
        int n=7+i;
        memcpy((char *)&data_ov002_022cf16c.players[i]+16,&n,4);
        CHECK(func_ov002_021b00e8(i,13)==n);
    }
    data_ov002_022cd744[0]=0;
    func_ov002_021ae7b8();
    CHECK(!data_ov002_022cf16c.linked && !func_ov002_021b00e8(1,13));
    check_abi();
    void *m=data_ov002_022d0f98;
    NNS_G2dInitOamManagerModule();
    CHECK(NNS_G2dGetNewOamManagerInstance(m,0,8,0,1,1));
    int matrix[4]={4096,0,0,-4096};
    CHECK(!NNS_G2dEntryOamManagerAffine(m,matrix));
    CHECK(NNS_G2dEntryOamManagerAffine(m,matrix)==UINT16_MAX);
    func_ov002_022b2660(8,16,128,0);
    func_ov002_022b2660(4,32,256,0);
    CHECK(NNS_G2dGetOamManagerOamCapacity(m)==0);
    NNS_G2dApplyOamManagerToHW(m);
    Sprite s[8];
    memcpy(s,host_oam+1024,sizeof s);
    CHECK(s[0].affine==256 && s[3].affine==(u16)-256);
    CHECK((s[0].attr01&255)==16 && (s[4].attr01&255)==32 && s[7].attr2==8);
    NNS_G2dResetOamManagerBuffer(m);
    CHECK(NNS_G2dGetOamManagerOamCapacity(m)==8);
    REG_DB_BG2CNT=(3<<8)|(2<<2);
    CHECK((u8 *)G2S_GetBG2ScrPtr()==host_vram+0x81800);
    CHECK(G2S_GetBG2CharPtr()==host_vram+0x88000);
    MIi_CpuClearFast(0x12345678,G2S_GetBG2ScrPtr(),16);
    GXS_LoadOBJ(G2S_GetBG2ScrPtr(),16,16);
    unsigned result[4];
    MIi_CpuCopyFast((void *)0x06600010,result,16);
    CHECK(result[0]==0x12345678 && result[3]==result[0]);
    G2x_SetBlendAlpha_((void *)0x04001050,4,63,12,4);
    CHECK(REG_DB_BLDCNT==0x3f44 && host_io[0x1052]==12 && host_io[0x1053]==4);
    MIi_CpuClearFast(0,(void *)0x06800000,0xa4000);
    MIi_CpuCopyFast((void *)0x06600010,result,16);
    CHECK(result[0]==0 && result[3]==0);
    puts("3040 card IDs, 1460 rows, shared duel state, OAM, VRAM and blend passed");
}
