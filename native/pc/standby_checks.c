/* Standby checks from 02267fd4. The original thunks consume only the
 * player argument. Keep the same callee and literal card and zone IDs. */
#include "standby.h"
#include "duel_commands.h"

extern int func_ov002_0226666c(int, int);
extern int func_ov002_0226674c(int, int);
extern int func_ov002_0226722c(unsigned, int);
extern int func_ov002_022678f8(int, int, int);
extern int func_ov002_02267a44(int, int);
extern int func_ov002_02267d14(int);
extern int func_ov002_02267338(unsigned);
extern int func_ov002_022669f0(int);
extern int func_ov002_02266a50(int);
extern int func_ov002_02266ad8(int);
extern int func_ov002_02266c38(int);
extern int func_ov002_02266ef8(int);
extern int func_ov002_022674d0(int);
extern int func_ov002_02267c04(int);
extern int func_ov002_02267644(unsigned);
extern int func_ov002_02266d48(int);
extern int func_ov002_02266ff0(int);
extern int func_ov002_022671b4(int);
extern int func_ov002_0226761c(int);
extern int func_ov002_022671cc(int);
extern int func_ov002_022671e4(int);
extern int func_ov002_0226719c(int);
extern int func_ov002_022671fc(int);
extern int func_ov002_0226713c(int);
extern int func_ov002_02267154(int);
extern int func_ov002_02267184(int);
extern int func_ov002_02267214(int);
extern int func_ov002_0226716c(int);
extern int func_ov002_02266844(int);
extern int func_ov002_022679e0(int);
extern int func_ov002_02266dec(int);
extern int func_ov002_02267bc0(int);
extern int func_ov002_02267bec(int);

static int side_func_ov002_02267338(int a) { return func_ov002_02267338((unsigned)a); }
static int func_ov002_02267310(int a) { return func_ov002_0226722c(a, 0x1181); }
static int func_ov002_02267324(int a) { return func_ov002_0226722c(a, 0x19cb); }
static int func_ov002_02266bfc(int a) { return func_ov002_0226666c(a, 0x1450); }
static int func_ov002_02266c10(int a) { return func_ov002_0226666c(a, 0x1451); }
static int func_ov002_02266c24(int a) { return func_ov002_0226666c(a, 0x1454); }
static int func_ov002_02266d24(int a) { return func_ov002_0226674c(a, 0x14c0); }
static int func_ov002_02266d88(int a) { return func_ov002_0226666c(a, 0x1757); }
static int func_ov002_02266db0(int a) { return func_ov002_0226666c(a, 0x19cd); }
static int func_ov002_02266dd8(int a) { return func_ov002_0226666c(a, 0x1637); }
static int func_ov002_022670ec(int a) { return func_ov002_0226674c(a, 0x13f0); }
static int func_ov002_02267100(int a) { return func_ov002_0226674c(a, 0x13f3); }
static int func_ov002_02267114(int a) { return func_ov002_0226674c(a, 0x14b2); }
static int func_ov002_022669b4(int a) { return func_ov002_0226674c(a, 0x1519); }
static int func_ov002_02266d9c(int a) { return func_ov002_0226666c(a, 0x191d); }
static int func_ov002_02266dc4(int a) { return func_ov002_0226666c(a, 0x19ce); }
static int func_ov002_02266d60(int a) { return func_ov002_0226666c(a, 0x16fe); }
static int func_ov002_02266d74(int a) { return func_ov002_0226666c(a, 0x18f8); }
static int func_ov002_02267da4(int a) { return func_ov002_0226666c(a, 0x11ea); }
static int func_ov002_02267db8(int a) { return func_ov002_0226666c(a, 0x158e); }
static int func_ov002_02267dcc(int a) { return func_ov002_0226666c(a, 0x1147); }
static int func_ov002_022669a0(int a) { return func_ov002_0226674c(a, 0x1494); }
static int func_ov002_022669c8(int a) { return func_ov002_0226674c(a, 0x1545); }
static int func_ov002_022669dc(int a) { return func_ov002_0226674c(a, 0x1738); }
static int func_ov002_022675e0(int a) { return func_ov002_0226666c(a, 0x154d); }
static int func_ov002_022675f4(int a) { return func_ov002_0226666c(a, 0x1645); }
static int func_ov002_02267634(int a) { return func_ov002_0226666c(a, 0x1740); }
static int func_ov002_02267608(int a) { return func_ov002_0226666c(a, 0x160e); }
static int side_func_ov002_02267644(int a) { return func_ov002_02267644((unsigned)a); }
static int func_ov002_02267d90(int a) { return func_ov002_0226666c(a, 0x1282); }
static int func_ov002_02266ab0(int a) { return func_ov002_0226666c(a, 0x11cf); }
static int func_ov002_02266ac4(int a) { return func_ov002_0226666c(a, 0x1578); }
static int func_ov002_02267980(int a) { return func_ov002_022678f8(a, 0xe, 0x156b); }
static int func_ov002_02267998(int a) { return func_ov002_022678f8(a, 0xe, 0x1522); }
static int func_ov002_022679b0(int a) { return func_ov002_022678f8(a, 0xe, 0x185c); }
static int func_ov002_02267de0(int a) { return func_ov002_0226666c(a, 0x1a03); }
static int func_ov002_02267a14(int a) { return func_ov002_022678f8(a, 0xe, 0x1a64); }
static int func_ov002_02267a2c(int a) { return func_ov002_022678f8(a, 0xe, 0x1a62); }
static int func_ov002_022679fc(int a) { return func_ov002_022678f8(a, 0xe, 0x17de); }
static int func_ov002_02267968(int a) { return func_ov002_022678f8(a, 0xe, 0x13c7); }
static int func_ov002_022679c8(int a) { return func_ov002_022678f8(a, 0xe, 0x188f); }
static int func_ov002_02266830(int a) { return func_ov002_0226674c(a, 0x13ff); }
static int func_ov002_02267128(int a) { return func_ov002_0226674c(a, 0x175d); }
static int func_ov002_02267bd8(int a) { return func_ov002_02267a44(a, 0x16d5); }
static int func_ov002_02266d34(int a) { return func_ov002_0226674c(a, 0x1628); }

const StandbyCheck pc_standby_checks[4] = {
    func_ov002_02267d14,
    side_func_ov002_02267338,
    func_ov002_02267310,
    func_ov002_02267324,
};

const StandbyCheck pc_standby_effects[67] = {
    func_ov002_022669f0,
    func_ov002_02266a50,
    func_ov002_02266ad8,
    func_ov002_02266bfc,
    func_ov002_02266c10,
    func_ov002_02266c24,
    func_ov002_02266c38,
    func_ov002_02266d24,
    func_ov002_02266d88,
    func_ov002_02266db0,
    func_ov002_02266dd8,
    func_ov002_02266ef8,
    func_ov002_022670ec,
    func_ov002_02267100,
    func_ov002_02267114,
    func_ov002_022669b4,
    func_ov002_02266d9c,
    func_ov002_02266dc4,
    func_ov002_02266d60,
    func_ov002_02266d74,
    func_ov002_02267da4,
    func_ov002_02267db8,
    func_ov002_02267dcc,
    func_ov002_022669a0,
    func_ov002_022669c8,
    func_ov002_022669dc,
    func_ov002_022674d0,
    func_ov002_022675e0,
    func_ov002_022675f4,
    func_ov002_02267c04,
    func_ov002_02267634,
    func_ov002_02267608,
    side_func_ov002_02267644,
    func_ov002_02267d90,
    func_ov002_02266d48,
    func_ov002_02266ab0,
    func_ov002_02266ff0,
    func_ov002_02266ac4,
    func_ov002_022671b4,
    func_ov002_0226761c,
    func_ov002_022671cc,
    func_ov002_022671e4,
    func_ov002_0226719c,
    func_ov002_022671fc,
    func_ov002_0226713c,
    func_ov002_02267154,
    func_ov002_02267184,
    func_ov002_02267214,
    func_ov002_0226716c,
    func_ov002_02266844,
    func_ov002_02267980,
    func_ov002_02267998,
    func_ov002_022679b0,
    func_ov002_02267de0,
    func_ov002_02267a14,
    func_ov002_02267a2c,
    func_ov002_022679fc,
    func_ov002_02267968,
    func_ov002_022679c8,
    func_ov002_022679e0,
    func_ov002_02266830,
    func_ov002_02267128,
    func_ov002_02266dec,
    func_ov002_02267bc0,
    func_ov002_02267bd8,
    func_ov002_02267bec,
    func_ov002_02266d34,
};

/* 02267fd4 case 1. Preserve the slot cursor when an effect blocks.
 * The four initial checks run again on each update. */
int pc_standby_scan(void)
{
    Ov002Duel *duel = &data_ov002_022cf16c;
    int player = duel->turnPlayer;
    for (unsigned i = 0; i < 4; ++i)
        if (!pc_standby_checks[i](player))
            return 0;
    while (duel->unk1d24 < 67) {
        if (!pc_standby_effects[duel->unk1d24](player))
            return 0;
        duel->scanIndex = 0;
        ++duel->unk1d24;
    }
    return 1;
}

/* 02267644. Read the player directly, avoiding the original conversion
 * of the entire address to a 32-bit unsigned intermediate. */
int func_ov002_02267644(unsigned player)
{
    Ov002Duel *duel = &data_ov002_022cf16c;
    const Ov002Player *p = &duel->players[player & 1];
    while (duel->scanIndex < 5) {
        unsigned i = duel->scanIndex;
        int id = Ov002_GetSlotCardId(player, i);
        switch (id) {
        case 0x17d1: case 0x17d5: case 0x17d9:
        case 0x1812: case 0x1814: case 0x1817:
        case 0x1822: case 0x185e: case 0x1ad6:
        case 0x1ad7: case 0x1adc: case 0x1add:
            if (p->slots[i].active) {
                const Ov002CardWord *card = &p->slots[i].card;
                func_ov002_021e30b4((player << 31) | 0x04200000u | (i << 16) | (u16)id,
                                    (u16)(card->player + (card->index << 1)), 0);
                ++duel->scanIndex;
                return 0;
            }
            break;
        }
        ++duel->scanIndex;
    }
    return 1;
}
