// Run the original four consumers with actual EUR file tables and a
// nonzero sub BG0 character base. Compare against the raw block offsets.
#define main gx_program_main
#include "../main.c"
#undef main
#include "host2d.h"
#include "card.h"
#include <stdlib.h>
extern int duel_records_load(const char *);
extern void *func_0201d710(void *),*func_0201d738(void *);
extern void Ov002_LoadCardTypeIcon(void *,int),Ov002_LoadSpellTrapIcon(void *,int);
extern void Ov002_LoadCardAttributeIcon(void *,int),Ov002_LoadCounterChoiceIcon(void *,int);
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"icon check %d %s\n",__LINE__,#x); exit(1); } } while (0)
static unsigned word(const u8 *p) { unsigned v; memcpy(&v,p,4); return v; }
static u8 *tiles(const char *path,int object,int count) {
    u8 *file=func_02006c0c(path,4,0);
    size_t n=card_length(file);
    CHECK(n>=28 && !memcmp(file+16,"PALT",4));
    size_t start=16u+(size_t)word(file+20),header=object?32:28;
    CHECK(start+header<=n && !memcmp(file+start,object?"OBJD":"BGDT",4));
    size_t data=start+header+(((size_t)word(file+start+12)+3)&~(size_t)3);
    CHECK(data<n && (n-data)/256>=(unsigned)count);
    CHECK((object?func_0201d738(file):func_0201d710(file))==file+data);
    return file+data;
}
static int state[4];
static void check(void (*call)(void *,int),int value,int dest,const u8 *expected) {
    u8 *base=host_vram+0x84000+dest;
    memset(base-1,0xa5,258);
    call(state,value);
    CHECK(!memcmp(base,expected,256) && base[-1]==0xa5 && base[256]==0xa5);
    base[0]^=255;
    call(state,value);
    call(state,0);
    CHECK(base[0]==(u8)(expected[0]^255));
}
int main(void) {
    CHECK(card_open() && duel_records_load("duel-records.bin"));
    host_io[0x1008]=4;
    u8 *type=tiles("duel2d/type_icons.LZ5bg",0,21);
    u8 *icon=tiles("duel2d/icon_icons.LZ5bg",0,6);
    u8 *attr=tiles("duel2d/attr_icons.LZ5bg",0,6);
    tiles("duel2d/MOBJ/wf_icons.LZ5bg",1,1);
    tiles("duel2d/MOBJ/wl_icons.LZ5bg",1,1);
    for (int i=0;i<21;i++) check(Ov002_LoadCardTypeIcon,i+1,0x1f40,type+256*i);
    for (int i=0;i<6;i++) {
        check(Ov002_LoadSpellTrapIcon,i+1,0x1f40,icon+256*i);
        check(Ov002_LoadCardAttributeIcon,i+1,0x2040,attr+256*i);
        check(Ov002_LoadCounterChoiceIcon,i+1,0x2140,attr+256*i);
    }
    // The original mixed selector skips 7. It would give index -1.
    for (int i=0;i<21;i++) check(Ov002_LoadCounterChoiceIcon,i+8,0x2140,type+256*i);
    puts("Four duel callers, 60 icon transfers, repeat/zero, BGDT and OBJD offsets passed");
    return 0;
}
