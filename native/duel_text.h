#pragma once
#include <stdint.h>
const char *func_0202b100(int);
char *func_0202b7cc(int);
void Ov002_CopyDialogText(void *,const char *);
void Ov002_AppendDialogText(void *,const char *);
void Ov002_AppendDialogNumber(void *,int);
void func_ov002_0229ce5c(char *,const char *,const char *);
void Ov002_FormatDialogNumber(char *,const char *,int);
void Ov002_StripDialogColourCodes(char *,const char *);
#ifdef GX_TEXT_CALLER
void Ov002_ShowPrompt(int,intptr_t);
int func_ov002_021ae484(intptr_t);
int Ov002_AskForReply(intptr_t,int);
// Values below 0x20000 are message IDs. Keep all higher pointer bits.
#define GX_TEXT_ARG(x) ((const char *)(uintptr_t)(x))
#define func_ov002_0229ce5c(d,f,s) func_ov002_0229ce5c(d,GX_TEXT_ARG(f),GX_TEXT_ARG(s))
#define Ov002_CopyDialogText(d,s) Ov002_CopyDialogText(d,GX_TEXT_ARG(s))
#define Ov002_AppendDialogText(d,s) Ov002_AppendDialogText(d,GX_TEXT_ARG(s))
#define Ov002_FormatDialogNumber(d,f,n) Ov002_FormatDialogNumber(d,GX_TEXT_ARG(f),n)
#define Ov002_StripDialogColourCodes(d,s) Ov002_StripDialogColourCodes(d,GX_TEXT_ARG(s))
#endif
