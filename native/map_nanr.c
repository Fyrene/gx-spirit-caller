/* Keep the native SDK control, including its widened callback, outside the
 * game CellAnimation. This adapter accepts simple looping NANR cells only. */
#include "game/ov011_core.h"
#include "../src/main/NNS_G2dTickAnimCtrl.legacy_sp3.c"
extern int read_people(void *, int);
extern void abort(void);
typedef struct {
    CellAnimation sprite;
    Obj ctrl;
    Seg seq;
    int records[2*32];
    unsigned ticks;
} Loop;
static Loop loops[4];
static unsigned char bank[4096];
static int bytes;
static unsigned le16(unsigned offset) {
    if (offset+2u>(unsigned)bytes || offset>sizeof bank) abort();
    return bank[offset] | (bank[offset+1]<<8);
}
static unsigned le32(unsigned offset) {
    return le16(offset) | (le16(offset+2)<<16);
}
void NNS_G2dTickCellAnimation(void *sprite,int step) {
    Loop *loop=sprite;
    if (!loop || (step!=0 && step!=4096)) abort();
    NNS_G2dTickAnimCtrl(&loop->ctrl,step);
    loop->sprite.cell=le16(24+le32(36)+(unsigned)*loop->ctrl.cur);
    loop->sprite.control.frame=loop->ctrl.cur;
    loop->sprite.control.time=loop->ctrl.fc;
    if (step) loop->ticks++;
}
int open_people(CellAnimation **sprites) {
    bytes=read_people(bank,sizeof bank);
    if (bytes<48 || le32(8)!=(unsigned)bytes || le16(24)!=4) return 0;
    for (unsigned i=0;i<4;i++) {
        Loop *loop=loops+i;
        unsigned seq=24+le32(28)+16*i;
        unsigned frames=24+le32(32)+le32(seq+12);
        unsigned count=le16(seq);
        if (!count || count>32 || le16(seq+2) || le32(seq+4)!=65536 || le32(seq+8)!=2)
            return 0;
        for (unsigned j=0;j<count;j++) {
            loop->records[2*j]=le32(frames+8*j);
            loop->records[2*j+1]=le16(frames+8*j+4);
            if (!loop->records[2*j+1]) return 0;
        }
        loop->seq=(Seg){count,0,65536,2,loop->records};
        loop->ctrl=(Obj){.cur=loop->records,.active=1,.len=4096,.seg=&loop->seq};
        sprites[i]=&loop->sprite;
        NNS_G2dTickCellAnimation(sprites[i],0);
    }
    return 1;
}
int check_people(unsigned ticks) {
    for (int i=FIGURE_DUELIST;i<=FIGURE_SHADOW;i++) {
        Loop *loop=loops+i;
        unsigned period=0;
        for (int j=0;j<loop->seq.first;j++) period+=loop->records[2*j+1];
        unsigned t=ticks%period;
        int pos=0;
        while (t>=(unsigned)loop->records[pos+1]) {
            t-=loop->records[pos+1];
            pos+=2;
        }
        if (loop->ticks!=ticks || loop->ctrl.cur!=loop->records+pos ||
            loop->sprite.cell!=(int)le16(24+le32(36)+loop->records[pos])) return 0;
    }
    return 1;
}
