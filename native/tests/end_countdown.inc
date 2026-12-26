extern int func_ov002_02264fcc(int);
extern int func_ov002_02264fe4(int);
extern int func_ov002_02264ffc(int);
static int check_countdowns(void)
{
    Ov002Duel *duel=&data_ov002_022cf16c;
    PcCommandQueue *queue=&data_ov002_022ce950;
    static const struct { int (*call)(int); int id, turns; } cases[]={
        {func_ov002_02264fcc,0x123b,3},
        {func_ov002_02264fe4,0x188c,3},
        {func_ov002_02264ffc,0x18d5,2}
    };
    for (int side=0;side<2;side++) {
        for (unsigned i=0;i<sizeof cases/sizeof *cases;i++) {
            memset(duel,0,sizeof *duel);
            queue->count=0;
            duel->players[side].slots[11].chain=1;
            duel->nodes[1].pair=cases[i].id;
            duel->nodes[1].kind=1;
            duel->nodes[1].unk2High=1;
            VERIFY(cases[i].call(side^1)==1 && !queue->count);
            VERIFY(cases[i].call(side)==1 && queue->count==1);
            PcCommand c=queue->entries[0];
            VERIFY(c.number==(0x3b|(side<<15)) && c.kind==cases[i].id);
            VERIFY(c.id==1 && c.flags==cases[i].turns-1);
        }
    }
    queue->count=0;
    memset(duel,0,sizeof *duel);
    return 0;
}
