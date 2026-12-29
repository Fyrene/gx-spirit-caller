#include "records.h"
#define CardText_Draw draw_text
#define Ov002_IsDialogVisible touched
#define G3d_ResetDrawingState reset_matrix
#define G3i_OrthoW_ ortho
#define MI_SendGXCommand submit
#define Script_IsModelBusy hidden
#define ScriptObject_GetValueThunk variable0
#include "pc/func_ov002_022b84c0.c"
#include "pc/focus_draw.c"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
static PcScriptSlot storage,*slot=&storage;
static PcCardObject cards[64];
static int mode;
typedef struct {unsigned calls,words[64],count; int index;} Trace;
static Trace trace;
static void event(unsigned n){trace.calls=trace.calls*10+n;}
int draw_text(void){event(1);return mode&1;}
int touched(void *p){CHECK(p==gOv002_Dialog);event(2);return mode&2;}
int hidden(const PcCardObject *c){event(3);trace.index=(int)(c-cards);return mode&4;}
int variable0(void *p,int i){CHECK(!i && p==cards+trace.index);event(4);return mode&8?0x1ff:0xff;}
void reset_matrix(void){event(5);}
void ortho(int a,int b,int c,int d,int e,int f,int g,int h,int *p){
    CHECK(!a && b==0xc0000 && !c && d==0x100000 && e==-0x400000 && f==0x400000 &&
          g==0x400000 && h==1 && !p);
    event(6);
}
void submit(unsigned channel,const void *p,unsigned bytes){
    CHECK(channel==(unsigned)gGxDmaChannel && bytes==49*4 && !trace.count);
    memcpy(trace.words,p,bytes);trace.count=bytes/4;
}
/* Convert sequential DS port writes into opcode and parameter words.
 * Push, identity and end take no parameters. */
static unsigned left,last;
static void port(unsigned addr,unsigned value){
    unsigned op=(addr-0x4000400)/4;
    CHECK(trace.count<63);
    if(!left){
        trace.words[trace.count++]=last=op;
        if(op==0x11 || op==0x15 || op==0x41){CHECK(!value);return;}
        left=(op==0x1b || op==0x1c)?3:op==0x23?2:1;
    }
    CHECK(op==last);
    trace.words[trace.count++]=value;
    left--;
}
static int eur84c0(int *x,int *y)
/* 84c0 */
static int eur859c(PcScriptSlot **p)
/* 859c */
static void eur540c(unsigned *obj)
/* 540c */
int main(void){
    CHECK(duel_records_load("duel-records.bin"));
    for(int i=0;i<64;i++){
        slot->entries[2*i].type=2;
        slot->entries[2*i+1]=(PcScriptEntry){3,cards+i,NULL};
    }
    slot->count=128;
    gOv002_DuelEffects.scripts[0]=slot;
    int positions=0,draws=0;
    for(unsigned raw=0;raw<65536;raw++){
        unsigned area=(raw>>1)&31;
        if(area>=16)continue;
        unsigned short value=raw;
        memcpy(data_ov002_022d1910+0x90,&value,2);
        for(int first=0;first<(area==11?256:1);first++){
            memcpy(gOv002_BoardView+(raw&1)*0xcc+0x488,&first,4);
            int x,y;
            PcCardFocus focus={0};
            CHECK(eur84c0(&x,&y) && Ov002_GetCardPictureOffsets(NULL,&focus.texture,&focus.palette));
            CHECK(x==focus.texture && y==focus.palette);
            positions++;
            if(area==11 && first>(int)((raw>>6)&255))continue;
            int k=pc_focus_kind();
            if(k<0 || k>2)continue;
            for(mode=0;mode<16;mode++){
                unsigned obj[]={0,(unsigned)x,(unsigned)y};
                trace=(Trace){0};
                eur540c(obj);
                CHECK(!left && (trace.count==0 || trace.count==49));
                Trace ref=trace;
                trace=(Trace){0};
                Ov002_DrawCardText(&focus);
                CHECK(trace.calls==ref.calls && trace.count==ref.count && trace.index==ref.index);
                CHECK(!memcmp(trace.words,ref.words,sizeof ref.words));
                if((mode&3)==1)CHECK(trace.index==46+k);
                draws++;
            }
        }
    }
    CHECK(positions==555008 && draws==4702208);
    printf("focus %d positions %d draws\n",positions,draws);
}
