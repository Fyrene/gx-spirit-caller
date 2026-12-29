extern int Ov002_UpdateEndPhaseTurnCounter(int, int, int);
int Ov002_EndPhaseCrushCardVirus(int player) { return Ov002_UpdateEndPhaseTurnCounter(player, 0x123b, 3); }
int Ov002_EndPhaseDeckDevastationVirus(int player) { return Ov002_UpdateEndPhaseTurnCounter(player, 0x188c, 3); }
int Ov002_EndPhasePikerusSecondSight(int player) { return Ov002_UpdateEndPhaseTurnCounter(player, 0x18d5, 2); }
