#pragma once
#include "chain.h"
int Ov002_AiChooseEventReply(int player, PcTrigger *card);
int Ov002_AiChooseChainReply(int player, PcTrigger *card);
int Ov002_RunEventReplies(void);
int Ov002_AnswerLinkReplyRequest(void);
int pc_continue_reply(LegacyEvents *events, Ov002Duel *duel);
