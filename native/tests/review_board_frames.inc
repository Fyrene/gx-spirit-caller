#undef NDEBUG
#include <assert.h>
/* HEAD */
int gOv002_AreaNeighbours,gOv002_Duel_DuelKind,gOv002_DuelInfo[2];
char gOv002_PictureIndexByArea[98],gOv002_CardPictureNameFormat[]=/* 022ccfd8 */,gOv002_SharedCardEffectPath[]=/* 022ccfec */,gOv002_SmallCardPictureNameFormat[]=/* 022cd000 */;
static unsigned char zones[]={/* TABLE */};
static ref_Zone ref_data_ov002_022cccbc[17];
static Slot_ov002_022bdb88 ref_data_ov002_022d28fc[16];
static Board ref_data_ov002_022d1410;
PcFieldMenu gOv002_BoardView;
PcBoardEffects gOv002_SpriteEffects;
static PcCameraScript scene_camera;
static PcCardObject model_object;
static int objects[4][64],owners[4],seed,pass,values[2][32];
static int calls[2][600][4],count[2];
static void event(int op,int i,int k,int v){
    int row[]={op,i,k,v};assert(count[pass]<600);
    memcpy(calls[pass][count[pass]++],row,sizeof row);
}
static void advance(void *p,int mode){
    event(1,mode,0,0);
    if(seed&16){
        if(pass){BoardMessage *s=p;s->mode=0;s->step++;s->cooldown=12;s->reserved3[0]=1;}
        else{State *s=p;s->state=0;s->c60++;s->cc8=12;s->ccc=1;}
    }
}
static void *object(void *o,int kind,int idx){
    int owner=(int *)o-owners;
    assert(owner>=0 && owner<4 && idx>=0 && idx<64);
    if(kind==1)return &scene_camera;
    if(owner==1 && idx==10)return &model_object;
    return &objects[owner][idx];
}
static void set(void *p,int k,int v){
    int id=p==&scene_camera?300:p==&model_object?301:*(int *)p;
    event(2,id,k,v);
}
/* Link both callers to the production field and hand accessors. */
extern char *Ov002_ScrollToHandCardEntry(void *,int);
#include "game/ov002_duel.h"
Ov002Duel gOv002_Duel;
static int shifts[2];
int Ov002_IsCardVisible(int side,int kind,int index){
    assert(kind==11);return (index+side)&1;
}
void Ov002_InitBoardCard(void *entry,int card,void *position_bits){
    ref_Card *c=entry;
    c->active=1;c->id=card;memcpy((char *)c+10,position_bits,2);shifts[pass]++;
}
static void position(int a,int b,int c,void *out){
    int p[]={b*19-86,c*4,(a?90:-90)+b*5};memcpy(out,p,12);
}
static void *effect(int id,int i,int *p){
    event(3,i,id,p[0]);event(4,i,p[1],p[2]);return owners+2+i;
}
static int stats(int id,int rot,int side,char *name,int a,int b){
    event(5,id,rot,side);snprintf(name,32,"%d-%d-%d",a,b,id);return seed%4==0?-1:256+(seed&1);
}
static BoardView view={4998,3,4,5,6,7,8,9,10,11,0,2,4};
static BoardPopup pop_record={123,2,3,4,5,6,7,8,9,10,{0},11};
static struct { int active; } text_control;
#define gCardText text_control
#define Script_FindObject object
#define Script_IsOpen(p) ((p)!=&owners[3] || (seed&2))
#define Script_Close(p) event(6,(int *)(p)-owners,0,0)
#define ScriptObject_SetValue set
#define Script_GetSharedValue(i) values[pass][i]
#define Script_SetSharedValue(i,v) do{values[pass][i]=(v);event(7,i,0,values[pass][i]);}while(0)
#define Script_GetCameraVectors(scene,out,b,c) memcpy(out,&((PcCameraScript *)(scene))->eye,12)
#define Script_IsModelReady(p) ((void)(p),((seed&3)==3 && !(seed&4)))
#define Script_IsModelBusy(p) (seed&4)
#define ScriptObject_GetValueThunk(p,i) ((void)(p),((seed>>2)&0x900))
#define CardText_IsVisible() text_control.active
#define Ov002_IsDialogVisible(p) (seed&8)
#define Ov002_IsCursorOnOpponentCard(p) (seed&1)
#define Ov002_GetBoardCursorAlpha(p) (seed%258-1)
#define Ov002_GetDuelEffectPosition(s,a,b,c,p) ((void)(s),position(a,b,c,p))
#define Ov002_StartSpriteEffect(pool,id,i,p,t) effect(id,i,p)
#define Ov002_MakeMiniMonsterPath(s,id,r,f,n,a,b) stats(id,r,f,n,a,b)
#define ref_func_ov002_022b9420(s,id,f,a,b) ((Detail *)&view)
#define ref_func_ov002_022b94b8(s,id,f,a,b) ((Popup *)&pop_record)
#define Ov002_GetCardViewInfo(s,id,f,a,b) (&view)
#define Ov002_GetSummonView(s,id,f,a,b) (&pop_record)
#define Card_IsToon(id) (seed&2)
#define Ov002_GetFieldSpellSound(v) ((v)+1)
#define Sound_FadeOut(a,b) event(8,a,b,0)
#define Sound_SetVolume(a,b,c) event(9,a,b,c)
#define pc_board_music() 33
#undef Copy32
#define Copy32(a,b,n) memcpy(b,a,n)
/* EUR */
#undef SET
/* PC */
int main(void){
    memcpy(ref_data_ov002_022cccbc,zones,102);
    memcpy(&gOv002_AreaNeighbours,zones,4);
    memcpy(gOv002_PictureIndexByArea,zones+4,98);
    for(int i=0;i<4;i++)for(int j=0;j<64;j++)objects[i][j]=64*i+j;
    _Static_assert(offsetof(State,tasks)==offsetof(BoardMessage,effects),"owners");
    _Static_assert(offsetof(Board,selection)==offsetof(PcFieldMenu,cursor),"selection");
    int frames=0;
    for(seed=0;seed<8192;seed++)for(int mode=0;mode<=27;mode++){
        State r={0};BoardMessage m={0};
        unsigned x=seed*2654435761u;
        Board *board=&ref_data_ov002_022d1410;
        int area=(seed/2)%17,owner=seed&1;
        board->selection=(Packed){owner,area,area==11?(seed/3)%16:0,1,1};
        for(int i=0;i<2;i++){
            board->hands[i].count=area==11?16:seed%11;
            board->hands[i].fieldA0=i;
            for(int j=0;j<16;j++)gOv002_Duel.players[i].hand[j].id=5100+20*i+j;
            board->hands[i].start=area==11?4:board->hands[i].count>8?board->hands[i].count-8:0;
            for(int j=0;j<16;j++)for(int k=0;k<(j==11?8:1);k++){
                ref_Card *c=j==11?&board->hands[i].cards[k]:Ov002_FetchBoardCardEntry((char *)board,i,j,0);
                if(j<=4){
                    ref_Card *secondary=Ov002_FetchBoardCardEntry((char *)board,i,j,256);
                    secondary->active=(x>>(j+12))&1;
                    secondary->id=4777+10*i+j;
                }
                c->active=(seed%13 && (x>>j&1));c->faceUp=x>>(j+1);c->rotated=x>>(j+2);
                c->id=j%3?4998+j:6563;
                if(j>=12)board->players[i].piles[j-12].count=(seed+j)%60;
            }
        }
        memcpy(&gOv002_BoardView,board,offsetof(Board,selection)+2);
        gOv002_DuelInfo[1]=(seed>>1)&1;
        gOv002_Duel_DuelKind=seed%5;
        scene_camera.eye.x=(seed%100-50)*16;scene_camera.eye.z=16*(230+seed%55);
        model_object.flags=seed&3;
        text_control.active=seed&4;
        gOv002_SpriteEffects.slots[2].id=ref_data_ov002_022d28fc[2].idx=48;
        ref_data_ov002_022d28fc[2].obj=seed&32;
        gOv002_SpriteEffects.slots[2].script=seed&32?(void *)owners:NULL;
        r.main=(Obj *)owners;r.sub=(Obj *)(owners+1);
        r.state=mode;r.c60=seed%4;r.c40=seed%33;r.c48=seed&1;r.c50=seed%3;
        r.selected=board->selection;r.selected.a^=1;
        r.from=(Packed){owner,seed%5,0,0,0};r.to=(Packed){!owner,2,0,0,0};
        r.cc8=seed%4;r.ccc=(x>>21)%3;r.cd0=(x>>23)%3;r.cd4=seed%5;
        r.cdc=seed%257;r.ce0=owner;r.ce4=seed;r.ce8=owner;r.cec=x&2;
        r.cf0=x&4;r.cf8=x&8;r.d0c=x&16;r.d18=x&32;r.d1c=x&64;
        r.d24=x&128;r.d28=x&256;r.d2c=x&512;r.d30=x&1024;
        r.d34=x&2048;r.d38=x&4096;r.d3c=x&8192;r.d44=x&16384;
        for(int i=0;i<2;i++){
            r.current[i]=(Packed){i,seed%5,1,1,1};r.last[i].b=31;
            int k=(x>>(16+i*2))&3;
            r.tasks[i]=k==0?NULL:k==1?(Obj *)-1:(Obj *)(owners+i+2);
        }
        memset(values,0,sizeof values);
        values[0][0]=values[1][0]=seed%4;values[0][1]=values[1][1]=(seed>>3)%4;
        memcpy(&m,&r,sizeof r);
        for(int f=0;f<3;f++){
            count[0]=count[1]=0;
            pass=0;ref_func_ov002_022b595c(&r);
            pass=1;Ov002_UpdateDuelEffects(&m);
            if(count[0]!=count[1] || memcmp(calls[0],calls[1],count[0]*sizeof calls[0][0]) ||
               memcmp(&r,&m,sizeof r) || memcmp(values[0],values[1],sizeof values[0])){
                fprintf(stderr,"seed=%d mode=%d frame=%d events=%d/%d\n",seed,mode,f,count[0],count[1]);
                for(size_t j=0;j<sizeof r;j++)if(((unsigned char *)&r)[j]!=((unsigned char *)&m)[j]){
                    fprintf(stderr,"byte %zx\n",j);break;
                }
                for(int j=0;j<count[0];j++)if(memcmp(calls[0][j],calls[1][j],16)){
                    for(int i=0;i<4;i++)fprintf(stderr,"%d/%d ",calls[0][j][i],calls[1][j][i]);
                    fprintf(stderr,"\n");break;
                }
                return 1;
            }
            assert(!memcmp(board,&gOv002_BoardView,offsetof(Board,selection)+2));
            frames++;
        }
    }
    assert(shifts[0] && shifts[0]==shifts[1]);
    printf("%d paired board frames, %d refreshed hand entries\n",frames,shifts[0]);
}
