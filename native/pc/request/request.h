#pragma once
#include "pick/target.h"
#include "game/ov002_duel.h"

void Ov002_RequestCardPrompt(int player, int card);
void Ov002_RequestChooseEffectTarget(int player, int card, int source);
int Ov002_RunPlayerRequest(void);
int Ov002_RunHandDiscardOrSendRequest(int, int, int);
int Ov002_RunRandomHandSendRequest(int, int, int, int);
int Ov002_RunChooseOtherHandCardRequest(int, int, int);
int Ov002_RunChooseHandCardRequest(int, int);
int Ov002_RunTributeChoiceRequest(int, int, int);
int Ov002_RunEffectTargetRequest(int, int, int);
void Ov002_DiscardHandCardForHandLimit(int, int);
void Ov002_DiscardHandCardAsCost(int, int);
void Ov002_SendHandCardAsCost(int, int);
void Ov002_SendHandCardToGrave(int, Ov002CardWord *, int);
int pc_request_reference(TargetFilter filter);
TargetFilter pc_request_filter(int kind, int reference);
void pc_request_text(int player, const char *text);
void pc_request_name(int player, const char *name);
void pc_request_number(char out[256], const char *format, int value);
