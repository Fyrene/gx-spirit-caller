/* Compile the original bodies unchanged. The typed calls below retain
 * partially written words and give both sides the same stat provider. */
#define func_ov002_0227aee0 eur_visible
#define func_ov002_0227af30 eur_hidden
#define Ov002_ComputeCardStats eur_compute
#include "../../src/overlay002/func_ov002_0227aee0.c"
#include "../../src/overlay002/func_ov002_0227af30.c"
#undef Ov002_ComputeCardStats
#define func_ov002_02280a1c eur_maxima
#define func_ov002_0227b090 eur_info
#include "../../src/overlay002/func_ov002_02280a1c.c"
#define func_ov002_02283908 eur_match
#include "../../src/overlay002/func_ov002_02283908.c"
#include "game/ov002_core.h"
#include <string.h>
extern void Ov002_ComputeCardStats(int,int,Ov002CardStats *);
extern int data_ov002_022cd524;
void eur_compute(int player,int slot,int *out){
    Ov002CardStats stats;
    memcpy(&stats,out,sizeof stats);
    Ov002_ComputeCardStats(player,slot,&stats);
    memcpy(out,&stats,sizeof stats);
}
void eur_info(int player,int slot,struct Info *out){
    int words[11]={0};
    if(player==data_ov002_022cd524)eur_visible(player,slot,words);
    else eur_hidden(player,slot,words);
    memcpy(out,words,sizeof words);
}
