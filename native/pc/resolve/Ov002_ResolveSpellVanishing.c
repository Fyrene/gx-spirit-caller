#include "game/ov002_duel.h"

struct Node { u16 kind; u16 owner:1; u16 rest:15; };
struct Self022101c4Arg;
struct State { char pad[0x5a8]; int mode; };
extern struct State gOv002_Chain;

extern void Ov002_SendHandCardToGrave(int, void *, int);
extern void Ov002_SendDeckCardsToGraveOrRemoveById(int player,int id,int all,int flag);
extern void Ov002_QueueSetHandOpen(int self_thing, int arg1);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_ResolveNegateAndDestroyEffect(void *, struct Self022101c4Arg *);
extern void Ov002_RequestShowOtherDeck(int arg0);
int Ov002_ResolveSpellVanishing(struct Node *self, u16 *arg) {
 switch(gOv002_Chain.mode) {
 case 0x80: Ov002_ResolveNegateAndDestroyEffect(self,(struct Self022101c4Arg *)arg); return 0x7f;
 case 0x7f: Ov002_QueueSetHandOpen(1-self->owner,1); return 0x7e;
 case 0x7e: {
 int player=1-self->owner;
 unsigned i;
 unsigned id;
 unsigned count=gOv002_Duel.players[player & 1].handCount;
 i=0;
 if (i<count) {
 id=*arg;
 do {
 if (gOv002_Duel.players[player & 1].hand[i].id==id) {
 Ov002_SendHandCardToGrave(player,&gOv002_Duel.players[player & 1].hand[i],1);
 return 0x7e;
 }
 i++;
 } while(i<count);
 }
 return 0x7d;
 }
 case 0x7d: Ov002_SendDeckCardsToGraveOrRemoveById(1-self->owner,*arg,1,1); return 0x7c;
 case 0x7c: Ov002_RequestShowOtherDeck(self->owner); return 0x7b;
 case 0x7b: Ov002_QueueSetHandOpen(1-self->owner,0); return 0x7a;
 case 0x7a: Ov002_QueueDeckShuffle(1-self->owner); return 0;
 }
 return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveSpellVanishing, 1)
