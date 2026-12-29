#pragma once
#include "list_owner.h"

int pc_chain_highlight(PcTrigger *);
int pc_chain_dispatch(PcTrigger *, PcTrigger *, int);
int Ov002_AnswerLinkStartEffectRequest(void);
int Ov002_AnswerLinkChooseTargetsRequest(void);
int Ov002_AnswerLinkResolveEffectRequest(void);
extern u8 gOv002_LinkHandlerStep[2], gOv002_LinkAnswerSteps[2];
int Ov002_StartSummonResponseChain(void);
int Ov002_ResolveMillOpponentDeck(PcTrigger *self);
