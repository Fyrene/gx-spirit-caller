#include "duel.h"
#include "story.h"
#include "game/ov002_duel.h"
#include "game/newgame.h"
#include <stdio.h>
#include <string.h>
#define duel gOv002_Duel
#define me duel.players[0]
#define foe duel.players[1]
extern u16 func_0202b0b4(int id);
extern int func_0202b8f0(int id),func_0202b920(int id);
extern int command(int op,int side,int n);
extern int Ov002_DecideDuelWinner(void);
extern int Ov002_RemoveFromHand(int side,int *card);
extern void deal(u32 seed,int actor);
extern int card_level(int id),card_kind(int id);
static int selected, attacker, summoned, target;
static const char *notice;

static u32 colour(u16 c) {
    return ((c&31)*255/31<<16)|(((c>>5)&31)*255/31<<8)|((c>>10)&31)*255/31;
}
static u32 mix(u16 a,u16 b,int weight) {
    u32 value=0;
    for (int bit=0;bit<15;bit+=5)
        value|=((((a>>bit)&31)*weight+((b>>bit)&31)*(8-weight))/8)<<bit;
    return colour(value);
}

void card_picture(int id,int x,int y,int size) {
    const Texture *t=&db.cards[func_0202b0b4(id)];
    for (int j=0;j<size;j++) for (int i=0;i<size;i++) {
        int u=i*128/size,v=j*128/size;
        int block=(v>>2)*32+(u>>2);
        int ink=(t->blocks[block]>>((v&3)*8+(u&3)*2))&3;
        int info=t->info[block], mode=info>>14, base=(info&16383)*2;
        if (base+3>=4096 || (mode<2 && ink==3)) continue;
        const u16 *p=t->colours+base;
        u32 rgb;
        if (ink<2 || !(mode&1)) rgb=colour(p[ink]);
        else rgb=mix(p[0],p[1],mode==1?4:ink==2?5:3);
        pixels[(y+j)*W+x+i]=rgb;
    }
}

static int power(int side,int pos) {
    Ov002Player *p=&duel.players[side];
    int id=p->slots[pos].card.id;
    return func_0202b8f0(id)+p->slots[pos].value+(id==4522?300*p->handCount:0);
}
static int strongest(int side) {
    int pos=-1;
    for (int i=0;i<5;i++)
        if (duel.players[side].slots[i].active && (pos<0 || power(side,i)>power(side,pos))) pos=i;
    return pos;
}
static void check_end(void) {
    if (Ov002_DecideDuelWinner())
        notice=duel.winner==1?"Victoire":duel.winner==2?"Defaite":"Egalite";
}
static void damage(int side,int points) {
    Ov002Player *p=&duel.players[side];
    p->lifePoints-=points;
    if (p->lifePoints<=0) p->lifePoints=0;
    check_end();
}
static void draw(int side) {
    command(85,side,1);
    check_end();
}
static void destroy(int side,int pos) {
    Ov002Player *p=&duel.players[side];
    p->grave[p->graveCount++]=p->slots[pos].card;
    p->slots[pos]=(Ov002Slot){0};
}

static int tribute_count(int id) {
    int level=card_level(id);
    return (level>4)+(level>6);
}
static int monsters(int side) {
    int n=0;
    for (int i=0;i<5;i++) n+=!!duel.players[side].slots[i].active;
    return n;
}
static int summon(int side,int hand) {
    Ov002Player *p=&duel.players[side];
    Ov002CardWord card=p->hand[hand];
    int cost=tribute_count(card.id);
    if (card_kind(card.id)>1 || cost>monsters(side) || (!cost && monsters(side)==5)) return 0;
    if (!Ov002_RemoveFromHand(side,(int *)&card)) return 0;
    while (cost--) {
        int weak=-1;
        for (int i=0;i<5;i++) if (p->slots[i].active &&
            (weak<0 || power(side,i)<power(side,weak))) weak=i;
        destroy(side,weak);
    }
    int pos=0;
    while (p->slots[pos].active) pos++;
    p->slots[pos].card=card;
    p->slots[pos].active=1;
    p->slots[pos].serial=++duel.serial;
    return 1;
}

static void battle(int side,int src,int dst) {
    if (duel.over || !duel.turnCount) return;
    Ov002Slot *unit=&duel.players[side].slots[src];
    if (!unit->active || unit->card.used) return;
    unit->card.used=1;
    int atk=power(side,src);
    if (dst<0) {
        damage(1-side,atk);
        return;
    }
    int diff=atk-power(1-side,dst);
    if (diff>=0) destroy(1-side,dst);
    if (diff<=0) destroy(side,src);
    if (diff) damage(diff>0?1-side:side,diff>0?diff:-diff);
}

static void begin_turn(int side) {
    command(2,side,0);
    duel.phase=0;
    summoned=0;
    attacker=target=-1;
    for (int i=0;i<5;i++) duel.players[side].slots[i].card.used=0;
    draw(side);
}
static void end_turn(void) {
    command(4,duel.turnPlayer,0);
    begin_turn(1);
    if (duel.over) return;
    int best=-1;
    for (unsigned i=0;i<foe.handCount;i++) {
        int id=foe.hand[i].id;
        if (card_kind(id)>1 || tribute_count(id)>monsters(1)) continue;
        if (best<0 || func_0202b8f0(id)>func_0202b8f0(foe.hand[best].id)) best=i;
    }
    if (best>=0) summon(1,best);
    for (int i=0;i<5 && !duel.over;i++) {
        int dst=strongest(0);
        if (foe.slots[i].active && (dst<0 || power(1,i)>=power(0,dst))) battle(1,i,dst);
    }
    if (duel.over) return;
    command(4,duel.turnPlayer,0);
    begin_turn(0);
    selected=0;
    if (!duel.over) notice="Votre tour";
}

static void play_card(void) {
    if (!me.handCount) return;
    Ov002CardWord card=me.hand[selected];
    int id=card.id;
    if (card_kind(id)<=1) {
        if (summoned) { notice="Invocation deja faite"; return; }
        if (!summon(0,selected)) { notice="Sacrifice ou place requis"; return; }
        summoned=1;
        notice="Invocation";
    } else {
        if (id!=4346 && id!=4350 && id!=4890 && id!=4815) {
            notice="Effet non porte"; return;
        }
        int unit=strongest(0);
        if ((id==4890 || id==4815) && unit<0) { notice="Pas de monstre"; return; }
        if (!Ov002_RemoveFromHand(0,(int *)&card)) return;
        me.grave[me.graveCount++]=card;
        notice="Magie";
        if (id==4346) me.lifePoints+=600;
        if (id==4350) damage(1,500);
        if (id==4890) me.slots[unit].value+=700;
        if (id==4815) {
            extern unsigned func_ov002_021b00d0(unsigned);
            int bonus=100*(1+func_ov002_021b00d0(6));
            for (int i=0;i<5;i++) if (me.slots[i].active) me.slots[i].value+=bonus;
        }
    }
    selected=0;
}

int start_match(u32 seed,int actor) {
    // Character 95 shares the record of 58 in func_02019210.
    if (actor==95) actor=58;
    if ((unsigned)actor>=96 || !db.enemy[actor][0]) return 0;
    deal(seed,actor);
    command(0,0,0);
    selected=0; attacker=target=-1; summoned=0;
    notice="Duel - regles partielles";
    begin_turn(0);
    stage=DUEL;
    return 1;
}

void start_duel(u32 seed) { (void)start_match(seed,1); }

static void render(void) {
    char text[64];
    box(0,0,W,2*H,0x0b2045);
    image(0,db.field[0]);
    box(0,0,W,19,0x0b2045);
    snprintf(text,sizeof text,"ADV %d     %u cartes",foe.lifePoints,foe.deckCount);
    label(6,4,text,0xffffff);
    for (int side=0;side<2;side++) for (int i=0;i<5;i++) {
        int x=5+50*i,y=side?24:105;
        Ov002Slot *unit=&duel.players[side].slots[i];
        box(x,y,46,61,(side?target:attacker)==i?0xeabc38:0x263e5a);
        if (unit->active) {
            card_picture(unit->card.id,x+2,y+2,42);
            snprintf(text,sizeof text,"%4d",power(side,i));
            label(x+6,y+46,text,unit->card.used?0xa9aac0:0xffffff);
        }
    }
    box(0,170,W,22,0x0b2045);
    snprintf(text,sizeof text,"VOUS %d     %u cartes",me.lifePoints,me.deckCount);
    label(6,175,text,0xffffff);
    if (me.handCount) {
        int id=me.hand[selected].id;
        card_picture(id,4,H+4,112);
        snprintf(text,sizeof text,"Main %d/%u",selected+1,me.handCount);
        label(125,H+8,text,0xf5ab39);
        if (card_kind(id)<=1) {
            snprintf(text,sizeof text,"Niv.%d  %d/%d",card_level(id),func_0202b8f0(id),func_0202b920(id));
            label(123,H+24,text,0xffffff);
        } else label(125,H+24,card_kind(id)==13?"Magie":"Piege",0xffffff);
        button(122,42,60,30,"<",0); button(188,42,60,30,">",0);
        button(122,79,126,35,"Jouer",1);
        label(5,H+119,db.names[func_0202b0b4(id)],0xffffff);
    }
    label(5,H+137,notice,0xf5ab39);
    if (duel.over) button(7,155,242,32,"Retour",1);
    else {
        button(5,155,120,32,attacker<0?"Attaquer":"Confirmer",0);
        button(131,155,120,32,attacker<0?"Fin du tour":"Cible >",0);
    }
}

static void attack(void) {
    if (!duel.turnCount) { notice="Premier tour"; return; }
    if (attacker>=0) {
        battle(0,attacker,target);
        attacker=target=-1;
        if (!duel.over) notice="Combat resolu";
        return;
    }
    for (int i=0;i<5;i++) if (me.slots[i].active && !me.slots[i].card.used &&
        (attacker<0 || power(0,i)>power(0,attacker))) attacker=i;
    target=strongest(1);
    notice=attacker<0?"Aucun attaquant":target<0?"Attaque directe":"Choisir la cible";
}

int duel_tick(Input p) {
    int touch=p.touch,x=p.x,y=p.y;
    if (duel.over) {
        if (p.pressed || touch) story_duel_result(duel.winner==1);
    } else if (p.pressed&2) {
        if (attacker>=0) { attacker=target=-1; notice="Annule"; }
        else story_duel_result(0);
    } else if (attacker>=0 && ((p.pressed&16) || (touch && y>=155 && x>=128))) {
        if (target>=0) do { target=(target+1)%5; } while (!foe.slots[target].active);
    } else if ((p.pressed&64) || (touch && y>=155 && x<128) || (attacker>=0 && p.pressed&1)) attack();
    else if (attacker<0) {
        if ((p.pressed&128) || (touch && y>=155 && x>=128)) end_turn();
        else if ((p.pressed&1) || (touch && x>=122 && y>=79 && y<=114)) play_card();
        else if (me.handCount) {
            if ((p.pressed&16) || (touch && x>=188 && y>=42 && y<=72)) selected=(selected+1)%me.handCount;
            if ((p.pressed&32) || (touch && x>=122 && x<182 && y>=42 && y<=72)) selected=(selected+me.handCount-1)%me.handCount;
        }
    }
    render();
    return 0;
}

static int valid_board(void) {
    for (int side=0;side<2;side++) {
        Ov002Player *p=&duel.players[side];
        if (p->deckCount+p->handCount+p->graveCount+monsters(side)!=40) return 0;
        int seen[41]={0};
        for (int i=0;i<5;i++) if (p->slots[i].active) {
            unsigned k=p->slots[i].card.index;
            if (!k || k>40 || seen[k]++) return 0;
        }
        Ov002CardWord *lists[]={p->deck,p->hand,p->grave};
        unsigned counts[]={p->deckCount,p->handCount,p->graveCount};
        for (int j=0;j<3;j++) for (unsigned i=0;i<counts[j];i++) {
            Ov002CardWord c=lists[j][i];
            if (!c.id || !c.index || c.index>40 || seen[c.index]++ ||
                c.player!=side || duel.records[c.index*2+side].id!=c.id) return 0;
        }
    }
    return 1;
}

static int simulate(int controls) {
    for (int turns=0;turns<42 && !duel.over;turns++) {
        int best=-1;
        for (unsigned i=0;i<me.handCount;i++) {
            int id=me.hand[i].id;
            if (card_kind(id)>1 || tribute_count(id)>monsters(0)) continue;
            if (best<0 || func_0202b8f0(id)>func_0202b8f0(me.hand[best].id)) best=i;
        }
        if (controls) {
            if (best>=0) {
                for (int n=0;n<40 && selected!=best;n++) game_tick((Input){.pressed=16});
                if (selected!=best) return 35;
                game_tick((Input){.pressed=1});
            }
            if (duel.turnCount) for (int i=0;i<5 && !duel.over;i++) {
                game_tick((Input){.pressed=64});
                if (attacker<0) break;
                if (target>=0 && power(0,attacker)<power(1,target)) {
                    game_tick((Input){.pressed=2});
                    break;
                }
                game_tick((Input){.pressed=1});
            }
            if (!duel.over) game_tick((Input){.pressed=128});
            if (stage!=DUEL || !valid_board()) return 22;
            continue;
        }
        if (best>=0) { selected=best; play_card(); }
        for (int i=0;i<5 && !duel.over;i++) {
            int dst=strongest(1);
            if (me.slots[i].active && (dst<0 || power(0,i)>=power(1,dst))) battle(0,i,dst);
        }
        if (!duel.over) end_turn();
        if (!valid_board()) return 22;
    }
    if (!duel.over) return 23;
    return 0;
}

int duel_auto(void) { return simulate(1); }

int duel_test(void) {
    int won=0,lost=0;
    for (int seed=1;seed<=32;seed++) {
        start_duel(seed);
        if (!valid_board() || me.handCount!=6 || foe.handCount!=5 ||
            me.lifePoints!=8000 || foe.lifePoints!=8000) return 21;
        if (seed==1) {
            duel_tick((Input){.pressed=16});
            duel_tick((Input){.pressed=32});
        }
        int error=simulate(0);
        if (error) return error;
        if (duel.winner==1) won++; else lost++;
    }
    printf("duel checks: wins=%d losses=%d, 80 unique copies maintained\n",won,lost);
    return !won || !lost;
}
