typedef unsigned short u16;
typedef unsigned int u32;
struct Self { u16 id; u16 player:1; u16 rest:15; char pad[16]; unsigned unused:18; unsigned amount:2; unsigned tail:12; };
struct SelfDE04;
struct State { char pad[0x5b8]; int state; unsigned count; };
struct Slot { unsigned pad:13; unsigned side:1; unsigned mid:8; unsigned index:8; unsigned end:2; };
extern struct State gOv002_Chain;
extern char data_ov002_022d016c[];
#include "dialog_text.h"
#include "resolve/adapter.h"
extern void pc_request_number(char out[256], const char *format, int value);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int Ov002_GetChosenListArea(void);
extern void Ov002_SelectListCardByOrder(int id);
extern u32 *Ov002_GetListCardByOrder(int id);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern void Ov002_AddListTarget(struct SelfDE04 *self, int arg1, int arg2, int arg3);
extern int Ov002_CountListableCards(int self, int arg1, int arg2);
extern int Ov002_CanActivateEffect(void *p, void *q);
extern void pc_request_text(int player, const char *text);
int Ov002_ChooseMultipleListTargets(struct Self *self, void *arg) {
    char buf[256];
    int phase;
    int fmt = 0x37;
    struct Slot *slot;
    int value;
    switch (self->id) {
    case 0x1359: phase=0x2a; break;
    case 0x156a: fmt=0x11d; phase=8; break;
    case 0x148b: case 0x1714: case 0x17f1: case 0x1974: case 0x1a26: phase=8; break;
    case 0x149e: fmt=0x5a; phase=9; break;
    case 0x14e7: case 0x1630: fmt=0x4e; phase=8; break;
    case 0x16a8: case 0x17f7: fmt=0x4c; phase=8; break;
    case 0x16d6: fmt=0x116; phase=8; break;
    case 0x1788:
        value=Ov002_CountFreeMonsterZones(self->player)>4 ? 4 : Ov002_CountFreeMonsterZones(self->player);
        fmt=0x11d;
        phase=(value>=32 ? 32 : value)+0x27;
        break;
    case 0x1864: phase=(self->amount>=32 ? 32 : self->amount)+6; break;
    case 0x196f: fmt=0x4c; phase=0xb; break;
    case 0x1b1d: fmt=0x5a; phase=0x2a; break;
    case 0x1b22: fmt=0x4c; phase=0x2a; break;
    case 0x1b62: fmt=0x4e; phase=8; break;
    default: pc_bad_effect_id(__func__, self->id);
    }
    switch (gOv002_Chain.state) {
    case 0:
        if (phase>=6 && phase<=0x26) {
            if (Ov002_CountListableCards(self->player,self->id,0)<phase-6) return 1;
        }
        if (!Ov002_CanActivateEffect(self,arg)) return 1;
        pc_request_number(buf,DialogText_Get(fmt),phase-6);
        pc_request_text(self->player,buf);
        gOv002_Chain.state++;
        return 0;
    case 1:
        Ov002_OpenCardList(self->player,phase,self->id,0);
        gOv002_Chain.state++;
        gOv002_Chain.count=0;
        return 0;
    case 2:
        if (gOv002_Chain.count++ < *(unsigned *)(data_ov002_022d016c+0xd44)) {
            slot=(struct Slot *)Ov002_GetListCardByOrder(gOv002_Chain.count);
            Ov002_SelectListCardByOrder(gOv002_Chain.count);
            value=Ov002_GetChosenListArea();
            Ov002_AddListTarget((struct SelfDE04 *)self,slot->side,value,slot->index*2+slot->side);
            return 0;
        }
        gOv002_Chain.state++;
        return 0;
    default: return 1;
    }
}


#include "adapter.h"
GX_RECORDS(Ov002_ChooseMultipleListTargets, 0)
