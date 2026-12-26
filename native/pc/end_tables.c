#include "duel.h"

typedef int (*EndEffect)(int player);
extern int func_ov002_02263428(int);
extern int func_ov002_0226343c(int);
extern int func_ov002_02263450(int);
extern int func_ov002_02263464(int);
extern int func_ov002_02263478(int);
extern int func_ov002_0226348c(int);
extern int func_ov002_0226349c(int);
extern int func_ov002_022634b0(int);
extern int func_ov002_022634c4(int);
extern int func_ov002_022634d8(int);
extern int func_ov002_022634ec(int);
extern int func_ov002_02263500(int);
extern int func_ov002_02263510(void);
extern int func_ov002_02263648(int);
extern int func_ov002_022636cc(int);
extern int func_ov002_02263754(int);
extern int func_ov002_02263858(int);
extern int func_ov002_02263900(int);
extern int func_ov002_02263914(int);
extern int func_ov002_02263928(int);
extern int func_ov002_0226393c(int);
extern int func_ov002_02263950(int);
extern int func_ov002_02263a1c(int);
extern int func_ov002_02263b54(int);
extern int func_ov002_02263dcc(int);
extern int func_ov002_02263ddc(int);
extern int func_ov002_02263edc(int);
extern int func_ov002_02263ef0(int);
extern int func_ov002_02263ff4(int);
extern int func_ov002_02264008(int);
extern int func_ov002_0226401c(int);
extern int func_ov002_02264030(int);
extern int func_ov002_0226407c(int);
extern int func_ov002_02264090(int);
extern int func_ov002_022640a4(int);
extern int func_ov002_022640b8(int);
extern int func_ov002_022640cc(int);
extern int func_ov002_022640e0(int);
extern int func_ov002_022640f4(u32);
extern int func_ov002_022641a8(u32);
extern int func_ov002_022642ac(int);
extern int func_ov002_022643e8(int);
extern int func_ov002_022644e4(int);
extern int func_ov002_022644fc(int);
extern int func_ov002_02264510(int);
extern int func_ov002_02264528(int);
extern int func_ov002_02264540(int);
extern int func_ov002_02264558(int);
extern int func_ov002_022645b4(int);
extern int func_ov002_02264750(int);
extern int func_ov002_02264764(int);
extern int func_ov002_02264778(int);
extern int func_ov002_0226478c(int);
extern int func_ov002_022647a0(int);
extern int func_ov002_022647b4(int);
extern int func_ov002_022647c8(int);
extern int func_ov002_022648c8(int);
extern int func_ov002_02264988(int);
extern int func_ov002_0226499c(int);
extern int func_ov002_022649b0(int);
extern int func_ov002_022649c4(int);
extern int func_ov002_022649d8(int);
extern int func_ov002_022649ec(int);
extern int func_ov002_02264a00(u32);
extern int func_ov002_02264b24(int);
extern int func_ov002_02264b84(u32);
extern int func_ov002_02264d54(int);
extern int func_ov002_02264da0(int);
extern int func_ov002_02264e14(u32);
extern int func_ov002_02264fcc(int);
extern int func_ov002_02264fe4(int);
extern int func_ov002_02264ffc(int);
extern int func_ov002_02265014(int);
extern int func_ov002_022650c0(int);
extern int func_ov002_02265130(int);
static int call_02263510(int player) { (void)player; return func_ov002_02263510(); }
static int call_022640f4(int player) { return func_ov002_022640f4(player); }
static int call_022641a8(int player) { return func_ov002_022641a8(player); }
static int call_02264a00(int player) { return func_ov002_02264a00(player); }
static int call_02264b84(int player) { return func_ov002_02264b84(player); }
static int call_02264e14(int player) { return func_ov002_02264e14(player); }

EndEffect data_ov002_022c841c[] = {
    func_ov002_02263a1c,
    func_ov002_0226349c,
    func_ov002_02263648,
    func_ov002_022636cc,
    func_ov002_02263754,
    func_ov002_02263858,
    call_02263510,
    func_ov002_02263dcc,
    func_ov002_02263ef0,
    func_ov002_022647c8,
    call_02264a00,
    func_ov002_02263428,
    func_ov002_02264b24,
    func_ov002_02263914,
    func_ov002_022649b0,
    func_ov002_02263928,
    func_ov002_02263900,
    func_ov002_02264558,
    call_02264b84,
    func_ov002_02263464,
    func_ov002_022642ac,
    func_ov002_022643e8,
    func_ov002_0226348c,
    func_ov002_02264008,
    func_ov002_0226401c,
    func_ov002_02263ff4,
    func_ov002_02263500,
    func_ov002_0226343c,
    func_ov002_02263450,
    call_02264e14,
    func_ov002_022644fc,
    func_ov002_022644e4,
    func_ov002_02264510,
    func_ov002_02264528,
    func_ov002_02264778,
    func_ov002_02264988,
    func_ov002_022649d8,
    func_ov002_02264540,
    func_ov002_0226478c,
    func_ov002_022647a0,
    func_ov002_0226499c,
    func_ov002_022649c4,
};

EndEffect data_ov002_022c8390[] = {
    func_ov002_022649ec,
    func_ov002_02264da0,
    func_ov002_0226393c,
    func_ov002_02263b54,
    func_ov002_02263a1c,
    func_ov002_02263ddc,
    func_ov002_022634b0,
    func_ov002_022634c4,
    func_ov002_022634d8,
    func_ov002_022634ec,
    func_ov002_02263950,
    func_ov002_02263edc,
    func_ov002_02263478,
    func_ov002_02263ff4,
    func_ov002_02264030,
    func_ov002_0226407c,
    func_ov002_02264090,
    func_ov002_022640a4,
    func_ov002_022640b8,
    func_ov002_022640cc,
    func_ov002_022640e0,
    call_022640f4,
    call_022641a8,
    func_ov002_022645b4,
    func_ov002_022647c8,
    func_ov002_022648c8,
    func_ov002_02264750,
    func_ov002_02263648,
    func_ov002_022636cc,
    func_ov002_02263754,
    func_ov002_02263858,
    func_ov002_02264764,
    func_ov002_022647b4,
    func_ov002_02265130,
    func_ov002_02264d54,
};

EndEffect data_ov002_022c8354[] = {
    func_ov002_02264fcc,
    func_ov002_02264fe4,
    func_ov002_02264ffc,
    func_ov002_02265014,
    func_ov002_022650c0,
};
