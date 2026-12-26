/* Single-player entry points of the three end-phase lists. The final
 * three unused ARM parameters are absent from the actual table calls. */
#include "duel.h"

extern int Ov002_ScanBothBackRowEffects(int);
extern int Ov002_ScanBothMonsterEffects(int, int);
extern int Ov002_ScanPlayerMonsterEffects(int, int);
extern int func_ov002_022633a0(int, int);
extern int func_ov002_02263c64(int, int);
extern int func_ov002_02263dec(u32, u16);
extern int func_ov002_02263f04(u32, int);

int func_ov002_02263428(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x1756); }
int func_ov002_0226343c(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x16c1); }
int func_ov002_02263450(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x1aad); }
int func_ov002_02263464(int player) { return Ov002_ScanBothMonsterEffects(player, 0x12a0); }
int func_ov002_02263478(int player) { return Ov002_ScanBothMonsterEffects(player, 0x1835); }
int func_ov002_0226348c(int player) { return Ov002_ScanBothMonsterEffects(player, 0x19c0); }
int func_ov002_0226349c(int player) { return Ov002_ScanBothMonsterEffects(player, 0x1643); }
int func_ov002_022634b0(int player) { return Ov002_ScanBothMonsterEffects(player, 0x17bc); }
int func_ov002_022634c4(int player) { return Ov002_ScanBothMonsterEffects(player, 0x1a1f); }
int func_ov002_022634d8(int player) { return Ov002_ScanBothMonsterEffects(player, 0x1a20); }
int func_ov002_022634ec(int player) { return Ov002_ScanBothMonsterEffects(player, 0x1a21); }
int func_ov002_02263500(int player) { return Ov002_ScanBothMonsterEffects(player, 0x1a40); }
int func_ov002_02263900(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x11cf); }
int func_ov002_02263914(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x12ac); }
int func_ov002_02263928(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x1644); }
int func_ov002_0226393c(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x1911); }
int func_ov002_02263dcc(int player) { return func_ov002_02263c64(player, 0); }
int func_ov002_02263ddc(int player) { return func_ov002_02263c64(player, 1); }
int func_ov002_02263edc(int player) { return func_ov002_02263dec(player, 0x1619); }
int func_ov002_02263ef0(int player) { return func_ov002_02263dec(player, 0x1a7b); }
int func_ov002_02263ff4(int player) { return func_ov002_02263f04(player, 0x1409); }
int func_ov002_02264008(int player) { return func_ov002_02263f04(player, 0x1337); }
int func_ov002_0226401c(int player) { return func_ov002_02263f04(player, 0x16ce); }
int func_ov002_0226407c(int player) { return func_ov002_02263f04(player, 0x16a4); }
int func_ov002_02264090(int player) { return func_ov002_02263f04(player, 0x1876); }
int func_ov002_022640a4(int player) { return func_ov002_02263f04(player, 0x1a31); }
int func_ov002_022640b8(int player) { return func_ov002_02263f04(player, 0x1af4); }
int func_ov002_022640cc(int player) { return func_ov002_02263f04(player, 0x1af5); }
int func_ov002_022640e0(int player) { return func_ov002_02263f04(player, 0x1b27); }
int func_ov002_02264750(int player) { return func_ov002_022633a0(player, 0x1466); }
int func_ov002_02264764(int player) { return func_ov002_022633a0(player, 0x16f9); }
int func_ov002_02264778(int player) { return func_ov002_022633a0(player, 0x1836); }
int func_ov002_0226478c(int player) { return func_ov002_022633a0(player, 0x19f7); }
int func_ov002_022647a0(int player) { return func_ov002_022633a0(player, 0x19f8); }
int func_ov002_022647b4(int player) { return func_ov002_022633a0(player, 0x1a9f); }
int func_ov002_02264988(int player) { (void)player; return Ov002_ScanBothBackRowEffects(0x17b2); }
int func_ov002_0226499c(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x12a3); }
int func_ov002_022649b0(int player) { (void)player; return Ov002_ScanBothBackRowEffects(0x12dc); }
int func_ov002_022649c4(int player) { (void)player; return Ov002_ScanBothBackRowEffects(0x17b6); }
int func_ov002_022649d8(int player) { (void)player; return Ov002_ScanBothBackRowEffects(0x1972); }
int func_ov002_022649ec(int player) { (void)player; return Ov002_ScanBothBackRowEffects(0x1802); }
