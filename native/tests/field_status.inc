#include <nitro/g2.h>
#include "field_status.h"
#include "game/ov002_duel.h"
static int check_field_status(void) {
    extern unsigned char data_ov002_022d0f2c[];
    extern char data_ov002_022d1410[], data_ov002_022d11bc[];
    int *mode = (int *)(data_ov002_022d0f2c + 0xd0), oldmode = *mode;
    PcMenu *menu = (void *)data_ov002_022d11bc;
    PcFieldMenu *board = (void *)data_ov002_022d1410;
    u16 previous = board->cursor;
    int oldmask = menu->choice;
    u8 *opts = (u8 *)&gSave + sizeof gSave.playTime, old = *opts;
    PcFieldStatus panel = {0};
    int *state = panel.words;
    u16 ctrl, cfg = 0x1c83;
    memcpy(&ctrl, host_io + 0x1008, 2);
    memcpy(host_io + 0x1008, &cfg, 2);
    u16 *map = G2S_GetBG0ScrPtr();
    u8 seen[1460] = {0};
    unsigned count = 0, scrolls = 0;
    *mode = 2;
    board->cursor = 10;
    for (int id = 3999; id < 7040; id++) {
        unsigned index = Card_GetIndex(id);
        if (seen[index])
            continue;
        seen[index] = 1;
        *opts = (old & ~24) | ((count % 4) << 3);
        menu->choice = id;
        func_ov002_022ab3e4(&panel);
        u16 *row = map + ((count & 2) ? 704 : 0);
        CHECK((u16)state[0] == id && row[0] == 1 && row[32] == 63);
        CHECK(state[7] > 0 && state[7] <= 32);
        if (state[4] > state[7] && scrolls < 8) {
            for (int i = 0; i < (state[7] + 1) * 8; i++)
                func_ov002_022ab3e4(&panel);
            CHECK(state[6] == 1 && row[0] == 2 && row[32] == 64);
            scrolls++;
        }
        count++;
    }
    CHECK(count == 1460 && scrolls == 8);
    *mode = 0;
    for (int i = 0; i < 8; i++) {
        board->cursor = 24 + i;
        func_ov002_022ab3e4(&panel);
        CHECK(state[0] < 0 && !state[4] && !state[5] && !state[6]);
    }
    /* Exercise the in-duel stat writer, separate from the catalog path. */
    extern char data_ov002_022d1910[];
    extern int Ov002_ComputeSlotLevel(int,int,int);
    u16 saved;
    memcpy(&saved,data_ov002_022d1910+0x90,2);
    Ov002Duel *duel=&data_ov002_022cf16c;
    static Ov002Duel before;
    before=*duel;
    memset(duel,0,sizeof *duel);
    for(int side=0;side<2;side++)for(int slot=0;slot<5;slot++){
        char *entry=data_ov002_022d1410+side*0xdc+slot*20;
        char backup[20];
        memcpy(backup,entry,20);
        int id=slot&1?4507:4007;
        unsigned short visible=0x4000|side;
        unsigned short location=side|(slot<<1);
        memcpy(data_ov002_022d1910+0x90,&location,2);
        entry[0]=1;
        memcpy(entry+10,&visible,2);
        memcpy(entry+12,&id,4);
        Ov002Slot *src=&duel->players[side].slots[slot];
        src->card=(Ov002CardWord){.id=id,.index=slot,.player=side};
        src->active=1;
        Ov002CardStats expected={0};
        Ov002_ComputeCardStats(side,slot,&expected);
        struct { int low; PcFieldStatus view; int high; } sample={.low=113,.high=227};
        sample.view.flag=1;
        func_ov002_022ab3e4(&sample.view);
        CHECK(sample.low==113 && sample.high==227 && sample.view.stats.id==id);
        CHECK(!memcmp(&sample.view.stats,&expected,sizeof expected));
        CHECK(sample.view.level==Ov002_ComputeSlotLevel(side,slot,1));
        memcpy(entry,backup,20);
    }
    *duel=before;
    memcpy(data_ov002_022d1910+0x90,&saved,2);
    puts("Field stats: 10 live panel records and neighbor guards OK");
    board->cursor = previous;
    menu->choice = oldmask;
    *mode = oldmode;
    *opts = old;
    memcpy(host_io + 0x1008, &ctrl, 2);
    puts("EUR field status: 1460 card names and icons, 8 scrolls and 8 pile labels OK");
    return 0;
}
