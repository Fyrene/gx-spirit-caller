#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "message/attack.h"
#include "message/views.h"
#include "game/ov002_battle.h"
#include "game/ov002_duel.h"
#include "life_hud.h"
#include "script_lifecycle.h"
#include "attack/stats.h"
_Static_assert(PC_CUTIN_SCRIPT==82 && PC_SUPPORT_SCRIPT==81,"attack roots");
/* TYPES */
static Battle battle;
static Player players[2];
static SideField gOv002_BattleSides_Defending[2],gOv002_BattleStats_Attack[2],gOv002_BattleStats_Defense[2],gOv002_BattleDestroyed[2];
static LifeDisplay hud;
PcLifeHud gOv002_DuelStatus;
Ov002Battle gOv002_Battle;
Ov002Duel gOv002_Duel;
static Attack table[18];
static PcAttackEffect rows[18];
#define gOv002_AttackAnimations rows
static int gOv002_DuelInfo[2],pool,seed;
#define me_index gOv002_DuelInfo[1]
static struct {int slots;} gOv002_SpriteEffects;
static char gOv002_BoardView[1],gOv002_CardPictureNameFormat[]=/* FORMAT */;
static Card cards[2][11];
static CardView view;
static BoardView native_view;
static Obj scripts[2];
static int parts[20];
static int logbuf[2][384][6],phase,used[2];
static void event(int op,int a,int b,int c,int d,int e){
    int row[]={op,a,b,c,d,e};
    assert(used[phase]<384);
    memcpy(logbuf[phase][used[phase]++],row,sizeof row);
}
static void *open_slot(unsigned index){
    assert(index==81 || index==82);
    event(1,index,0,0,0,0);return scripts+(index-81);
}
#define duel_script_header(i) (i)
#define Script_Open(i) open_slot(i)
static int action(void *p,int op){event(op,(Obj *)p-scripts,0,0,0,0);return 1;}
#define Script_Start(p) action(p,2)
#define Script_Close(p) action(p,3)
static void *find(void *p,int k,int i){event(4,(Obj *)p-scripts,k,i,0,0);return parts+i;}
#define Script_FindObject find
#define ScriptObject_SetValue(p,k,v) event(5,(int *)(p)-parts,k,v,0,0)
#define Script_SetSharedValue(k,v) event(6,k,v,0,0,0)
#define Sound_PlayEffect(a,b,c,d) event(7,a,b,c,d,0)
#define Ov002_StartLifePointChange(h,s,v,m) event(8,s,v,m,(h)->showLoss,0)
#define Ov002_ComputeCardStats(p,t,s) event(9,p,t,0,0,0)
static int support(int p,int t,int a,int b){
    event(10,p,t,a,b,0);
    return ((a*11+b+seed/11+p)%22)<seed%23;
}
#define Ov002_GetSlotRelationKind(s,p,t,a,b) ((void)(s),support(p,t,a,b))
static void *Ov002_FetchBoardCardEntry(char *root,int a,int b,int c){
    assert(root==gOv002_BoardView);event(11,a,b,c,0,0);return &cards[a][b];
}
static CardView *get(int id,int fallback,int a,int b){
    event(12,id,fallback,a,b,0);view.id=id;
    view.kind=(seed+a)%20;memcpy(&native_view,&view,sizeof view);return &view;
}
#define ref_view(s,i,f,a,b) get(i,f,a,b)
#define Ov002_GetCardViewInfo(s,i,f,a,b) (get(i,f,a,b),&native_view)
#define ref_effect(p,i,v,a,b) ((void)(p),event(13,i,v,(a)->x,(a)->y,(a)->z))
#define Ov002_StartSpriteEffect(p,i,v,a,b) ((void)(p),event(13,i,v,(a)[0],(a)[1],(a)[2]))
static int ref_timing(State *s,int side,int t){
    for(int i=0;i<18;i++)if(table[i].effect==s->effect[side]){
        const short *v=rows[i].lists[s->strength[side]];
        for(;*v>=0;v++)if(*v==t)return 1;
        break;
    }
    return 0;
}
/* EUR */
/* PC */
int main(void){
    /* DATA */
    for(int i=0;i<18;i++)memcpy(&table[i],&rows[i],10);
    int frames=0;
    for(seed=0;seed<4096;seed++){
        State r={0};BoardMessage m={0};
        Ov002Battle *b=&gOv002_Battle;
        b->player=seed&1;b->other=1-b->player;b->direct=(seed>>1)&1;
        b->slot=2;b->otherSlot=4;me_index=(seed>>2)&1;
        for(int i=0;i<2;i++){
            int powers[]={1299,1300,2499,2500};
            gOv002_BattleSides_Defending[i].value=b->sides[i].mode=(seed>>(4+i))&1;
            gOv002_BattleStats_Attack[i].value=b->sides[i].atk=powers[(seed/13+i)%4];
            gOv002_BattleStats_Defense[i].value=b->sides[i].def=powers[(seed/7+i)%4];
            gOv002_BattleDestroyed[i].value=b->sides[i].destroy=(seed>>(6+i))&1;
            for(int j=0;j<11;j++){
                Card *c=&cards[i][j];c->id=300+i*100+j;
                c->active=(seed%3 || (j+i)%2==0);c->rotated=seed>>(10+i);
                players[i].slots[j].f4=gOv002_Duel.players[i].slots[j].serial=(seed%2?21-11*i-j:j%4);
            }
        }
        memcpy(&battle,b,sizeof battle);
        view=(CardView){1,2,3,4,5,6,7,8,9,10,11,12,13};
        hud.visible=gOv002_DuelStatus.visible=1;
        r.tasks[0]=r.tasks[1]=7;m.effects[0]=scripts;m.effects[1]=scripts+1;
        r.busy=m.mode=2;r.zone.b.player=m.selected.side=(seed>>3)&1;
        r.damage=(seed&256?65535u:0)|(seed&512?0xabcd0000u:0);m.value=(int)r.damage;
        r.pos=(Vec){52,-4,30};memcpy(m.position,&r.pos,sizeof r.pos);
        for(int frame=0;;frame++){
            assert(frame<240);
            if(frame==14){
                int side=m.selected.side;
                r.shownId=m.first=cards[side][side==b->player?2:4].id;
            }
            used[0]=used[1]=0;
            phase=0;int x=reference(&r);
            phase=1;int y=Ov002_UpdateBattleDamageEffect(&m);
            assert(x==y && used[0]==used[1] && !memcmp(logbuf[0],logbuf[1],used[0]*sizeof logbuf[0][0]));
            assert(hud.visible==gOv002_DuelStatus.visible && hud.showLoss==gOv002_DuelStatus.showLoss);
            for(int j=0;j<2;j++)assert((r.tasks[j]!=0)==(m.effects[j]!=NULL));
            assert(r.cutIn==m.cutIn && r.supports==m.supports && !memcmp(r.names,m.paths+56,80));
            assert(r.busy==m.mode && r.step==m.step && r.timer==m.timer && r.active==m.waiting &&
                r.waiting==m.tracking && r.answered==m.answered && r.delay==m.cooldown && r.hide==m.reserved3[0]);
            assert(!memcmp(r.hit,m.hit,8) && !memcmp(r.effect,m.attackEffect,8) &&
                !memcmp(r.sound,m.attackSound,8) && !memcmp(r.strength,m.strength,8));
            frames++;if(!x)break;
        }
    }
    printf("4096 attacks, %d paired frames\n",frames);
}
