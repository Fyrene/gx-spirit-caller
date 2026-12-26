extern int Ov002_CountFreeMonsterZones(int player);

/* The original tail call discards the card pointer. */
int Ov002_CountFreeMonsterZonesFor(void *card, int player)
{
    (void)card;
    return Ov002_CountFreeMonsterZones(player);
}
