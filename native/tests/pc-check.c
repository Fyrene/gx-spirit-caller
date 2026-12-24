/* Exercise the production C modules against unmodified readers and
 * writers from overlay 2, with a separate test-owned duel state. */
#include "duel.h"
#include "input.h"
#include <stdio.h>
#include <stdlib.h>

Ov002Duel data_ov002_022cf16c;
struct { int mode, player; } data_ov002_022cd73c;

extern void func_ov002_022592b8(int kind);
extern int func_ov002_0225929c(void);
extern int func_ov002_022ae718(unsigned short *active);

#define CHECK(test) do { if (!(test)) { \
    fprintf(stderr, "line %d failed %s\n", __LINE__, #test); exit(1); \
} } while (0)

static void check_keys(void)
{
    PcKeys k = {.rapid_delay=10, .rapid_rate=3};
    pc_keys_update(&k, 0xc001);
    CHECK(k.pressed==1 && k.repeat==1 && k.rapid==1);
    for (int i=1; i<=32; ++i) {
        pc_keys_update(&k,1);
        CHECK(k.current==1 && k.previous==1 && k.pressed==0);
        CHECK(k.repeat==(i>=20 && (i-20)%6==0));
        CHECK(k.rapid==(i>=10 && (i-10)%3==0));
    }
    pc_keys_update(&k,3);
    CHECK(k.pressed==2 && k.repeat==2 && k.repeat_count==0);
    pc_keys_update(&k,0);
    CHECK(k.previous==3 && !k.current && !k.pressed);
}

static void check_selection(int side)
{
    Ov002Duel *d=&data_ov002_022cf16c;
    unsigned short visible=1;
    data_ov002_022cd73c.player=side;
    d->duelStep=1;
    d->turnStep=1;
    d->stepState=5;
    d->linkEnded=13;
    d->selectionActive=0;
    d->actionRunning=1;
    func_ov002_022592b8(1);
    CHECK(!d->actionRunning && !d->selectionDone && d->selectionPlayer==side);
    CHECK(!func_ov002_0225929c());
    d->selectionActive=1;
    CHECK(func_ov002_0225929c()==1 && func_ov002_022ae718(&visible));
    Ov002CardWord card={.id=4123, .index=112, .player=side};
    pc_select_card(d,side,13,0,12,card,0);
    CHECK(!func_ov002_0225929c() && !func_ov002_022ae718(&visible));
    CHECK(d->selectionDone && !d->actionRunning && d->selectedAction==12);
    CHECK(d->selectedCopy==224+side && d->selectedId==4123);
    CHECK(d->selectedPlayer==side && d->selectedArea==13);
    CHECK(d->duelStep==1 && d->turnStep==1 && d->stepState==5 && d->linkEnded==13);
    pc_draw_selection(d);
    CHECK(d->stepState==6 && !d->actionRunning);
    d->stepState=5;
    func_ov002_022592b8(2);
    CHECK(func_ov002_0225929c()==2 && !func_ov002_022ae718(&visible));
    pc_select_card(d,side,2,1,11,card,4567);
    pc_draw_selection(d);
    CHECK(d->stepState==4 && d->actionRunning);
    d->stepState=5;
    func_ov002_022592b8(1);
    pc_draw_selection(d);
    CHECK(d->stepState==4 && !d->actionRunning);
    CHECK(d->selectedId==4567 && d->selectedIndex==1 && d->selectedCopy==224+side);
}

int main(void)
{
    CHECK(sizeof(void *)==8);
    check_keys();
    check_selection(0);
    check_selection(1);
    puts("PC x64 input and selection, both players, original readers OK");
    return 0;
}
