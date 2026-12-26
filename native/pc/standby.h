#ifndef GX_PC_STANDBY_H
#define GX_PC_STANDBY_H
#include "duel.h"
typedef int (*StandbyCheck)(int player);
extern const StandbyCheck pc_standby_checks[4];
extern const StandbyCheck pc_standby_effects[67];
int pc_standby_scan(void);
typedef int (*TargetFilter)(int player, int area, int index);
typedef struct {
    void (*ask)(const char *message);
    void (*select_target)(TargetFilter filter);
} StandbyActions;
void pc_ask_card(const StandbyActions *actions,int message,int id,int cost);
int pc_standby_phase(const int controllers[2], int *pending, const StandbyActions *actions);
#endif
