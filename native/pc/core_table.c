/* EUR 022ca988. The four entries are verified against the overlay
 * relocations, including the null result state. */
extern int Ov002_SkipInitialDuelStep(void);
extern int Ov002_RunDuelPlayStep(void);
extern int Ov002_RunDuelResultStep(void);

int (*gOv002_DuelSteps[])(void) = {
    Ov002_SkipInitialDuelStep, Ov002_RunDuelPlayStep, Ov002_RunDuelResultStep, 0
};
