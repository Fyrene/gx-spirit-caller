#include "cell_set.h"
#include "script_sprite.h"
#include "quiz/storage.h"
#include "title/title_files.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"tracks:%d %s\n",__LINE__,#x); return 1; } } while (0)
extern int CellAnimation_GetFrameCount(CellAnimation *);
extern int CellAnimation_GetFrame(CellAnimation *);
extern int CellAnimation_IsPlaying(CellAnimation *);

static int check_banks(const char *path) {
    FILE *f=fopen(path,"r");
    CHECK(f);
    unsigned count=0, total=0, n;
    char ncer[256],nanr[256];
    while (fscanf(f,"%u %255s %255s",&n,ncer,nanr)==3) {
        CHECK(n>0 && n<=29);
        int before=duel_live_bytes(0);
        SpriteFiles files={.ncer=ncer,.nanr=nanr};
        AnimationBank *bank=NULL;
        CellBank *cells=NULL;
        CellAnimation sentinel={0},*slots[31];
        for (int i=0;i<31;i++) slots[i]=&sentinel;
        void *loaded[2]={0};
        pc_load_cell_set(&bank,&cells,slots+1,n,0,0,ENGINE_SUB,&files,0,0,loaded);
        CHECK(bank && cells && loaded[0] && loaded[1]);
        for (unsigned i=1;i<=n;i++) {
            CHECK(slots[i] && slots[i]!=&sentinel && CellAnimation_GetFrameCount(slots[i])>0);
            for (unsigned j=1;j<i;j++) CHECK(slots[j]!=slots[i]);
        }
        CHECK(slots[0]==&sentinel && slots[n+1]==&sentinel);
        SpriteSet_Free(bank,slots+1,loaded);
        CHECK(!loaded[0] && !loaded[1] && duel_live_bytes(0)==before);
        for (unsigned i=0;i<31;i++) CHECK(slots[i]==((i && i<=n)?NULL:&sentinel));
        count++;
        total+=n;
    }
    CHECK(feof(f) && count==164);
    fclose(f);
    printf("%u EUR banks, %u sequence owners and releases OK\n",count,total);
    return 0;
}

int main(int argc,char **argv) {
    CHECK(argc==3 && card_open_eur(argv[1]));
    CHECK(pc_quiz_graphics());
    CHECK(!check_banks(argv[2]));
    int before=duel_live_bytes(0);
    PcScriptSprite owners[24]={0}, group={0};
    AnimationBank *banks[24];
    CellBank *cells;
    CellAnimation *refs[24];
    void *loaded[24][2];
    int used=0;
    for (int i=0;i<24;) {
        SpriteFiles files={.ncer="map/Menu_Cursor.LZNCER",.nanr="map/Menu_Cursor.LZNANR"};
        int count=2;
        if (i%4>=2) {
            files=i%4==2 ? pc_quiz_sets[1] : *pc_title_files(2,1);
            files.nclr=files.ncgr=NULL;
            count=1;
        }
        PcObjSet set={.cells=files.ncer,.animations=files.nanr,.count=count,.flags=2};
        CHECK(func_020296cc(&owners[used],&set,-1));
        pc_load_cell_set(banks+used,&cells,refs+i,count,0,0,ENGINE_SUB,&files,0,0,loaded[used]);
        for (int j=0;j<count;j++) group.animations[i+j]=owners[used].animations[j];
        i+=count;
        ++used;
    }
    group.set.count=24;
    for (int bit=-2;bit<32;bit++) for (int on=0;on<=1;on++) {
        group.mask=on ? 0 : ~0u;
        unsigned bits=bit<0 ? ~0u : (1u<<bit);
        CHECK(func_02029c30(&group,bit,on) && group.mask==(on ? bits : ~bits));
    }
    unsigned stops=0, ticks=0;
    for (int round=0;round<4;round++) {
        unsigned mask=round==0 ? 0 : round==1 ? 0xaaaaaa : round==2 ? 0x555555 : ~0u;
        CHECK(func_02029b6c(&group,65537,-1,-1,65536));
        for (int i=0;i<24;i++) {
            CHECK(group.paused[i]==1 && group.repeat[i]==65535);
            CHECK(!pc_sprite_frame(group.animations[i]));
        }
        group.mask=mask;
        for (int i=0;i<24;i++) {
            int frame=CellAnimation_GetFrameCount(refs[i])-1;
            int pause=(i+round)%7==0, repeat=(i/4+round)%4;
            CHECK(func_02029b6c(&group,65536+pause,65536+repeat,i,65536+frame));
            CHECK(group.paused[i]==pause && group.repeat[i]==repeat);
            CellAnimation_SetFrame(refs[i],frame);
            CellAnimation_SetActive(refs[i],1);
        }
        for (int tick=0;tick<200;tick++) {
            CHECK(func_020299c4(&group));
            for (int i=0;i<24;i++) {
                CellAnimation *v=refs[i];
                if ((mask&(1u<<i)) && (i+round)%7) {
                    NNS_G2dTickCellAnimation(v,4096);
                    if (!CellAnimation_IsPlaying(v)) {
                        unsigned repeat=(i/4+round)&1;
                        stops|=1u<<repeat;
                        CellAnimation_SetFrame(v,repeat ? 0 : CellAnimation_GetFrameCount(v)-1);
                        if (repeat) CellAnimation_SetActive(v,1);
                    }
                }
                CHECK(pc_sprite_frame(group.animations[i])==(unsigned)CellAnimation_GetFrame(v));
                ++ticks;
            }
        }
    }
    for (int i=0,k=0;i<used;i++) {
        SpriteSet_Free(banks[i],refs+k,loaded[i]);
        k+=owners[i].set.count;
        CHECK(func_020298f8(&owners[i]));
    }
    CHECK(duel_live_bytes(0)==before);
    CHECK(stops==3 && ticks==19200);
    printf("%u track frames, 68 mask writes, stop coverage %u OK\n",ticks,stops);
    return 0;
}
