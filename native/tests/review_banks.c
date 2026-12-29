/* EUR GX bank control bytes and synchronous transfer lifetimes. */
#include <nitro/gx.h>
#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include "bg_banks.h"
#include <stdio.h>
#include <string.h>
extern unsigned char host_palette[2048],extended_obj[2][8192],host_tex_palette[65536];
extern unsigned char host_main_bg_ext[2][32768],host_sub_bg_ext[32768];
extern void GX_BeginLoadBGExtPltt(void), GX_EndLoadBGExtPltt(void);
extern void GX_LoadBGExtPltt(const void *,unsigned,unsigned);
extern void Vram_EndSpritePaletteLoad(void),Vram_BeginSubBgPaletteLoad(void),Vram_EndSubBgPaletteLoad(void);
extern void Vram_BeginSubSpritePaletteLoad(void),Vram_EndSubSpritePaletteLoad(void),Vram_LoadSubBg0Tiles(void *,int,unsigned);
extern unsigned Vram_GetBgExtPaletteBanks(void);
extern int GX_DisableBankForLCDC(void),Vram_ResetBgBanks(void),Vram_ResetObjBanks(void);
static unsigned checks,errors;
#define CHECK(x) do { checks++; if (!(x)) { if (++errors<6) fprintf(stderr,"%d %s\n",__LINE__,#x); } } while(0)
typedef void (*Transfer)(const void *,unsigned,unsigned);
static unsigned char source[64];
static void probe(Transfer transfer,unsigned char *block,unsigned size,unsigned start)
{
    memset(block+start,0xa5,size);
    unsigned offsets[]={start,start+size/2-32,start+size-64};
    for (unsigned i=0;i<3;i++) {
        unsigned n=offsets[i];
        transfer(source,n,64);
        CHECK(!memcmp(block+n,source,64));
        if (n>start) CHECK(block[n-1]==0xa5);
        if (n+64<start+size) CHECK(block[n+64]==0xa5);
    }
}
static void reset(void)
{
    memset(host_io,0,sizeof host_io);
    host_io[0x247]=0xa5;
}
static void banks(void)
{
    for (unsigned mask=0;mask<=511;mask++) {
        reset();
        GX_SetBankForLCDC(mask);
        for (int i=0;i<9;i++)
            CHECK(host_io[0x240+i+(i>=7)]==(mask&(1u<<i)?128:0));
        CHECK(host_io[0x247]==0xa5);
        CHECK(GX_DisableBankForLCDC()==(int)mask && GX_DisableBankForLCDC()==0);
    }
    /* Each row lists E, F and G offsets encoded in VRAMCNT. */
    static const unsigned rows[][4]={
        {16,128,0,0},{32,0,128,0},{64,0,0,128},{96,0,128,136},
        {48,128,144,0},{112,128,144,152},{80,128,0,144}};
    void (*set[])(int)={GX_SetBankForBG,GX_SetBankForOBJ,GX_SetBankForTexPltt};
    for (unsigned mode=1;mode<=3;mode++) for (int i=0;i<7;i++) {
        reset();
        unsigned mask=rows[i][0];
        if (mode==3 && mask==80) continue;
        set[mode-1](mask);
        for (int j=0;j<3;j++) {
            unsigned value=rows[i][1+j];
            CHECK(host_io[0x244+j]==(value?value|mode:0));
        }
        if (mode==1) CHECK(Vram_ResetBgBanks()==(int)mask);
        if (mode==2) CHECK(Vram_ResetObjBanks()==(int)mask);
    }
    for (int m=0;m<16;m++) {
        reset();
        host_io[0x60]=0xaf; host_io[0x61]=0x7a;
        GX_SetBankForTex(m);
        CHECK(host_io[0x60]==(m?0xaf:0xae) && host_io[0x61]==0x4a);
        int expected=0x83;
        for (int i=0;i<4;i++) {
            if (m&(1<<i)) { CHECK(host_io[0x240+i]==expected); expected+=8; }
            else CHECK(!host_io[0x240+i]);
        }
        GX_SetBankForTex(0);
        CHECK(!(host_io[0x60]&1));
    }
    reset();
    GX_SetBankForSubBG(4); GX_SetBankForSubOBJ(8);
    CHECK(host_io[0x242]==0x84 && host_io[0x243]==0x84);
    GX_SetBankForSubBG(0x180);
    CHECK(host_io[0x248]==0x81 && host_io[0x249]==0x81 && host_io[0x247]==0xa5);
    GX_SetBankForSubOBJ(256);
    CHECK(host_io[0x249]==0x82);
}

extern void Screen_Reset(void);
static void display(void)
{
    reset();
    for (unsigned mode=1;mode<=3;mode++) for (unsigned bg=0;bg<7;bg++)
    for (unsigned plane=0;plane<2;plane++) {
        unsigned original=0xd6faffff, value;
        memcpy(host_io,&original,4);
        GX_SetGraphicsMode(0,0,0);
        GX_SetGraphicsMode(mode,bg,plane);
        memcpy(&value,host_io,4);
        unsigned hidden=(original&0xfff0fff0u)|bg|(plane<<3);
        CHECK(value==hidden);
        GX_DispOn();
        memcpy(&value,host_io,4);
        CHECK(value==(hidden|(mode<<16)));
    }
    reset();
    GX_SetBankForBG(1); GX_SetBankForOBJ(2);
    GX_SetBankForSubBG(4); GX_SetBankForSubOBJ(8);
    GX_SetBankForBGExtPltt(16); GX_SetBankForOBJExtPltt(32);
    GX_SetBankForSubBGExtPltt(128); GX_SetBankForSubOBJExtPltt(256);
    memset(host_io+16,0xff,16);
    memset(host_io+0x1010,0xff,16);
    Screen_Reset();
    CHECK(host_io[2]==1 && host_io[3]==0 && host_io[4099]==0);
    CHECK(GX_DisableBankForLCDC()==(511-64));
    for (unsigned i=0;i<16;i++) CHECK(!host_io[16+i] && !host_io[4112+i]);
    for (int i=0;i<33;i++) {
        unsigned short words[34]={0};
        MIi_CpuClear16(0xabcd,words+1,i*2);
        CHECK(!words[0] && !words[1+i]);
        for (int j=1;j<=i;j++) CHECK(words[j]==0xabcd);
        if (!(i&1)) {
            unsigned char copy[72]={0};
            MIi_CpuCopyFast(source,copy+4,2*i);
            CHECK(!memcmp(copy+4,source,2*i) && !copy[3] && !copy[4+2*i]);
        }
    }
}

int main(void)
{
    for (int i=0;i<64;i++) source[i]=i+1;
    banks();
    display();
    probe(GX_LoadOBJ,host_obj_tiles[0],262144,0);
    for (int i=0;i<2;i++) {
        reset();
        GX_SetBankForTex(i?9:3);
        GX_BeginLoadTex();
        CHECK(host_io[0x240]==128 && host_io[i?0x243:0x241]==128);
        probe(GX_LoadTex,host_vram,0x40000,0);
        GX_EndLoadTex();
        CHECK(host_io[0x240]==131 && host_io[i?0x243:0x241]==139);
        GX_SetBankForOBJExtPltt(i?64:32);
        GX_BeginLoadOBJExtPltt();
        CHECK(!(host_io[3]&128) && host_io[0x245+i]==128);
        probe(GX_LoadOBJExtPltt,extended_obj[0],8192,0);
        Vram_EndSpritePaletteLoad();
        CHECK((host_io[3]&128) && host_io[0x245+i]==133);
    }
    unsigned masks[]={16,32,64,96};
    for (int i=0;i<4;i++) {
        reset();
        unsigned mask=masks[i];
        GX_SetBankForTexPltt(mask);
        GX_BeginLoadTexPltt();
        probe(GX_LoadTexPltt,host_tex_palette,i==0?65536:i==3?32768:16384,0);
        GX_EndLoadTexPltt();
        for (int j=4;j<=6;j++) if (mask&(1u<<j))
            CHECK(host_io[0x240+j]==(i==3 && j==6?139:131));
        GX_SetBankForBGExtPltt(mask);
        CHECK(Vram_GetBgExtPaletteBanks()==mask);
        GX_BeginLoadBGExtPltt();
        CHECK(!(host_io[3]&64) && !Vram_GetBgExtPaletteBanks());
        probe(GX_LoadBGExtPltt,host_main_bg_ext[i!=0],i==0||i==3?32768:16384,i==2?16384:0);
        GX_EndLoadBGExtPltt();
        CHECK((host_io[3]&64) && Vram_GetBgExtPaletteBanks()==mask);
    }
    reset();
    GX_SetBankForSubBGExtPltt(128); GX_SetBankForSubOBJExtPltt(256);
    Vram_BeginSubBgPaletteLoad();
    CHECK(host_io[0x1003]==128 && host_io[0x248]==128);
    probe(GXS_LoadBGExtPltt,host_sub_bg_ext,32768,0);
    Vram_EndSubBgPaletteLoad();
    CHECK(host_io[0x1003]==192 && host_io[0x248]==130);
    Vram_BeginSubSpritePaletteLoad();
    CHECK(host_io[0x1003]==64 && host_io[0x249]==128);
    probe(GXS_LoadOBJExtPltt,extended_obj[1],8192,0);
    Vram_EndSubSpritePaletteLoad();
    CHECK(host_io[0x1003]==192 && host_io[0x249]==131);
    probe(GX_LoadBGPltt,host_palette,512,0);
    probe(GX_LoadOBJPltt,host_palette+512,512,0);
    probe(GXS_LoadBGPltt,host_palette+1024,512,0);
    probe(GXS_LoadOBJPltt,host_palette+1536,512,0);
    probe(GXS_LoadOBJ,host_obj_tiles[1],131072,0);
    for (int page=0;page<8;page++) {
        host_io[0x1008]=page*4;
        Vram_LoadSubBg0Tiles(source,128,64);
        CHECK(!memcmp(host_vram+0x80000+page*16384+128,source,64));
    }
    printf("banks checks=%u mismatches=%u\n",checks,errors);
    return errors!=0;
}
