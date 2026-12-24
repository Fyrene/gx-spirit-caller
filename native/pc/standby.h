#ifndef GX_PC_STANDBY_H
#define GX_PC_STANDBY_H
#include "duel.h"
typedef int (*StandbyCheck)(int player);
extern const StandbyCheck pc_standby_checks[4];
extern const StandbyCheck pc_standby_effects[67];
int pc_standby_scan(void);
#endif
