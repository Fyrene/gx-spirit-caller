#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#define Sound_PlayEffect test_sound
/* PC */
static PcKeys keys;
static unsigned options;
static struct {unsigned pad:3,page:2,rest:27;} opts;
static int mode,busy;
static struct {u16 held,prev,pressed,repeat;} pad_input;
PcFieldStatus gOv002_CardInfo;
PcActions gOv002_ActionMenu;
int gOv002_DuelInfo[2],gOv002_Dialog[1];
char gOv002_DuelScene[216];
typedef struct {int n,v[32];} Trace;
static Trace trace;
static PcFieldMenu *menu;
static int seed;
static int call(int id,int arg){
    assert(trace.n<=30);
    trace.v[trace.n++]=id;trace.v[trace.n++]=arg;return seed&1;
}
PcKeys pc_read_keys(void){return keys;}
unsigned pc_field_layout(void){return options>>3&3;}
void Ov002_GetBoardPosition(Point *v,char *p,int a,int b,int c){
    assert(p==(char *)menu);call(1,a+2*b+64*c);v->x=seed&255;v->y=1;
}
int Ov002_GetHandIndexAtX(void *p,int x){call(2,x);return p==&menu->hands[0]?0:1;}
int Ov002_ScrollHandToCard(void *p,int i){return call(p==&menu->hands[0]?3:4,i);}
void Ov002_RefreshSelectableCards(char *p,int i){assert(p==(char *)menu);call(5,i);}
void Ov002_LoadDuelField(void *p){assert(p==menu);call(6,0);}
int Ov002_CanPickCursorCard(char *p){assert(p==(char *)menu);return call(7,0);}
int Ov002_OpenActionMenu(void *p,int i){assert(p==&gOv002_ActionMenu);return call(8,i);}
int Ov002_IsKind1SelectionActive(u16 *p){assert(p==&gOv002_ActionMenu.active);return call(9,0);}
int Ov002_IsDialogBlocking(int *p){assert(p==gOv002_Dialog);call(10,0);return seed&2;}
void Ov002_ConfirmFieldSelection(void *p){assert(p==&gOv002_ActionMenu);call(11,0);}
void Ov002_ToggleCardText(void *p){assert(p==&gOv002_ActionMenu);call(12,0);}
void Ov002_CancelFieldSelection(void *p){assert(p==&gOv002_ActionMenu);call(13,0);}
int test_sound(int a,int b,int c,int d){assert(a==56&&b==-1&&!c&&d==3);return call(14,0);}
/* EUR */
int main(void){
    int n=0;
    for(int loc=0;loc<30;loc++)
    for(int key=0;key<2048;key++)
    for(int j=0;j<16;j++){
        seed=loc*113+key*17+j;
        PcFieldMenu a={.cursor=loc|((seed%4)<<6)|0x4000};
        a.hands[0].count=j&1?5:0;a.hands[1].count=j&2?8:0;
        PcFieldMenu b=a;
        busy=j==15;mode=j&2;
        memcpy(gOv002_DuelScene+0xd4,&busy,4);memcpy(gOv002_DuelScene+0xc8,&mode,4);
        gOv002_DuelInfo[1]=(j>>2)&1;
        keys=(PcKeys){.previous=(j>>3),.current=key,.pressed=key&~(j>>3),.repeat=key};
        pad_input.held=keys.previous;pad_input.prev=keys.current;
        pad_input.pressed=keys.pressed;pad_input.repeat=keys.repeat;
        gOv002_ActionMenu.active=j!=0;
        options=(seed&3)*8+0xa5;
        memcpy(&opts,&options,4);
        unsigned char *save=(unsigned char *)&gSave+4;
        memcpy(save,&options,4);
        gOv002_CardInfo=(PcFieldStatus){.active=1};data_ov002_022d1910.value=0;
        menu=&a;trace=(Trace){0};eur_key((Board *)&a);
        Trace e=trace;PcFieldStatus status=gOv002_CardInfo;u16 v=data_ov002_022d1910.value;
        gOv002_CardInfo=(PcFieldStatus){.active=1};data_ov002_022d1910.value=0;
        menu=&b;trace=(Trace){0};Ov002_HandleBoardKeys((char *)&b);
        assert(!memcmp(&e,&trace,sizeof e)&&!memcmp(&a,&b,sizeof a));
        assert(!memcmp(&status,&gOv002_CardInfo,sizeof status)&&v==data_ov002_022d1910.value);
        assert(!memcmp(save,&opts,4));n++;
    }
    printf("%d key pairs\n",n);
}
