#pragma once

/* Chapter predicates share the widths of the EUR providers. The encounter
 * token is a serialized word, never an address to dereference on the PC. */
unsigned short SysWork_GetDay(void);
unsigned SysWork_GetDuelResult(void);
int SysWork_GetPlace(void);
unsigned Save_GetSchoolLevel(void);
unsigned Duel_GetOpponentSummonFlagForThreeCards(void);
void Card_GiveWithData(int card, int count);
void Spirit_Obtain(int id);
