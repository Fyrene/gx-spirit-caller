#pragma once
#include "pick/target.h"
#include "game/ov002_duel.h"

void func_ov002_0226b094(int player, int card);
void func_ov002_0226b034(int player, int card, int source);
int func_ov002_0226a928(void);
int func_ov002_0226b400(int, int, int);
int func_ov002_0226b73c(int, int, int, int);
int func_ov002_0226bbb8(int, int, int);
int func_ov002_0226bfa8(int, int);
int func_ov002_0226c368(int, int, int);
int func_ov002_0226c988(int, int, int);
void Ov002_DiscardHandCardForHandLimit(int, int);
void func_ov002_021d7a1c(int, int);
void func_ov002_021d7c40(int, int);
void Ov002_SendHandCardToGrave(int, Ov002CardWord *, int);
int pc_request_reference(TargetFilter filter);
TargetFilter pc_request_filter(int kind, int reference);
void pc_request_text(int player, const char *text);
void pc_request_name(int player, const char *name);
void pc_request_number(char out[256], const char *format, int value);
