/* Ov002_CanSummonElementalHeroNeoBubbleman: 0 unless query 0x15a3 holds (Ov002_CountInHand); then
 * delegate to Ov002_HasRequiredSummonMonster. */
extern int Ov002_CountInHand(int a, int b);
extern int Ov002_HasRequiredSummonMonster(int a, int b);
int Ov002_CanSummonElementalHeroNeoBubbleman(int arg0, int arg1) {
    if (Ov002_CountInHand(arg0, 0x15a3) == 0) return 0;
    return Ov002_HasRequiredSummonMonster(arg0, arg1);
}
