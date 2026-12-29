/* EUR 022b394c. The animated life totals remain separate from the
 * authoritative player values until the command finishes. */
#include "life_hud.h"
/* EUR 022b3434 has two guards and no subsequent action in this release. */
void Ov002_UpdateTurnPlayerStub(PcLifeHud *hud, int unused) {
    (void)unused;
    if (hud->visible == 0) return;
    if (hud->first == 0) return;
}
extern unsigned int Touch_IsHeld(void);
extern int Ov002_IsWaitingForPlayer(int player);
extern int gOv002_DuelInfo[];
extern unsigned short gKeys[];

void Ov002_UpdateDuelStatus(PcLifeHud *self) {
    int i;
    if (self->enabled == 0) return;
    if (self->visible != 0 && self->progress < 4) self->progress++;
    else if (self->visible == 0 && self->progress > 0) self->progress--;
    self->frames++;
    if (self->visible != 0) {
        for (i=0; i<2; i++) {
            if (self->timer[i]>0) {
                if (--self->timer[i]==0) Ov002_LoadDuelistPortrait(self,i,0);
            }
        }
    }
    if (Ov002_IsWaitingForPlayer(gOv002_DuelInfo[1]) == 0) self->held=0;
    else if (Touch_IsHeld()!=0 || gKeys[0x29]!=0) self->held=1;
    if (self->delay!=0) { self->delay--; return; }
    if (self->scale>128) {
        self->scale-=8;
        if (self->scale==128) self->delay=32;
    } else if (self->scale==128 && (self->delta[0]!=0 || self->delta[1]!=0)) {
        for (i=0;i<2;i++) {
            int delta=self->delta[i];
            if (delta!=0) {
                int amount=delta>=0 ? delta : -delta;
                if (amount>=100) amount=100;
                if (delta>0) {
                    if (self->mode!=0 || self->life[i]!=0) self->life[i]+=amount;
                    self->delta[i]-=amount;
                } else {
                    int value=self->life[i]-amount;
                    if (value<=0) {
                        self->life[i]=0;
                        self->delta[i]=0;
                    } else {
                        self->life[i]= value<0 ? 0 : value;
                        self->delta[i]+=amount;
                    }
                }
            }
        }
    } else if (self->scale!=0) {
        if (self->mode==5) self->scale=0;
        else self->scale-=16;
        if (self->scale==0) { self->change[1]=0; self->change[0]=0; }
    }
    if (self->scale!=0) {
        switch(self->mode) {
        case 0:
            for(i=0;i<2;i++) if(self->delta[i]!=0) Ov002_SetDuelistExpression(self,i,1);
            break;
        case 1: case 2:
            for(i=0;i<2;i++) if(self->delta[i]!=0) Ov002_SetDuelistExpression(self,i,2);
            break;
        }
    }
    if (self->slide[0]!=0) {
        if (self->slide[0]==128) Ov002_UpdateTurnPlayerStub(self,self->first);
        self->slide[0]-=4;
    }
    if (self->slide[1]!=0) {
        if (self->slide[1]==128) Ov002_LoadStatusPhase(self,self->second);
        self->slide[1]-=8;
    }
}
