#pragma once

/* Wrappers forward a complete card. Each test reads its own prefix. */
int Ov002_AiAcceptsFieldDuplicate(void *card, int arg);
int Ov002_AiHasListableCards(void *card, int arg);
int Ov002_AiCanPayDiscard(void *card, int arg);
int Ov002_AiHasNoFittingOwnSlot(void *card, int arg);
int Ov002_AiHasEquipTargetWith1300Attack(void *card, int arg);
int Ov002_AiHasOwnEquipTarget(void *card, int arg);
