/* Compile the original bodies unchanged. The typed calls below retain
 * partially written words and give both sides the same stat provider. */
#define Ov002_ComputeFaceUpCardStats eur_visible
#define Ov002_AiEstimateCardStats eur_hidden
#define Ov002_ComputeCardStats eur_compute
#include "../../src/overlay002/Ov002_ComputeFaceUpCardStats.c"
#include "../../src/overlay002/Ov002_AiEstimateCardStats.c"
#undef Ov002_ComputeCardStats
#define Ov002_AiGetHighestAttackAndDefense eur_maxima
#define Ov002_AiGetMonsterStats eur_info
#include "../../src/overlay002/Ov002_AiGetHighestAttackAndDefense.c"
#define Ov002_AiPredictRemovalByEffect eur_match
#include "../../src/overlay002/Ov002_AiPredictRemovalByEffect.c"
#include "game/ov002_core.h"
#include <string.h>
extern void Ov002_ComputeCardStats(int,int,Ov002CardStats *);
extern int gOv002_AiState;
void eur_compute(int player,int slot,int *out){
    Ov002CardStats stats;
    memcpy(&stats,out,sizeof stats);
    Ov002_ComputeCardStats(player,slot,&stats);
    memcpy(out,&stats,sizeof stats);
}
void eur_info(int player,int slot,struct Info *out){
    int words[11]={0};
    if(player==gOv002_AiState)eur_visible(player,slot,words);
    else eur_hidden(player,slot,words);
    memcpy(out,words,sizeof words);
}
