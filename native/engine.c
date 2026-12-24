#include "duel.h"
#include "game/ov002_duel.h"
#include "game/newgame.h"
#include <string.h>
#include <stddef.h>

_Static_assert(sizeof(Ov002Player)==0x868 && sizeof(Ov002Duel)==0x1dc0, "EUR duel layout");
_Static_assert(offsetof(Ov002Duel,randomSeed)==0x1ce4,"EUR RNG offset");
DuelAssets db;

#define duel data_ov002_022cf16c
static int first_player;
static u32 initial_seed;
static struct Deck { u32 count,side,extra; u16 cards[95],fusion[80]; } decks[2];

// These symbols now share the original overlay's BSS and alias its subfields.
extern char data_ov002_022cd31c[],data_ov002_022ce950[];
extern unsigned func_0202b8d8(int),func_0202b8a8(int);
extern void func_ov002_021ae7b8(void);
extern void func_ov002_021ba834(int player,void *deck);
extern void func_ov002_021b91d0(int *,int *);
extern void func_ov002_021b91c4(int *,const int *);
extern u16 func_0202b0b4(int id);

extern int func_0202e2f8(int),func_0202de9c(int);
int card_kind(int id) { return func_0202b8d8(id); }
int card_level(int id) { return func_0202b8a8(id); }

static int extra_card(int side,Ov002CardWord card) {
    Ov002Player *player=&duel.players[side];
    if (player->extraCount>=30) return 0;
    player->extra[player->extraCount++]=card;
    return 1;
}
#include "queue.inc"
#include "build/engine.inc"

void deal(u32 seed,int actor) {
    initial_seed=seed;
    first_player=0;
    decks[0].count=decks[1].count=40;
    memcpy(decks[0].cards,(char *)&data_02104f4c+0xb28,80);
    memcpy(decks[1].cards,db.enemy[actor],80);
    func_ov002_021ae89c();
}

int command(int op,int side,int n) {
    if (op) func_ov002_021d479c(op|(side<<15),0,n,0);
    for (int i=0;i<256;i++) {
        int result=func_ov002_021d4f18();
        if (result<0) return 0;
        if (!result) return 1;
    }
    return 0;
}
