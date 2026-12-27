#pragma once
#include "nitro/g2.h"
#include <stdint.h>
void NNS_G2dInitOamManagerModule(void);
int NNS_G2dGetNewOamManagerInstance(void *,uint16_t,uint16_t,uint16_t,uint16_t,int);
#ifdef GX_DIRECT
int NNS_G2dGetOamManagerOamCapacity(void *manager);
#endif
int NNS_G2dEntryOamManagerOam(void *,const void *,int);
uint16_t NNS_G2dEntryOamManagerAffine(void *,const void *);
void NNS_G2dApplyOamManagerToHW(void *);
void NNS_G2dResetOamManagerBuffer(void *);
