#pragma once
#include <stdint.h>
const char *func_0202b100(int);
char *func_0202b7cc(int);
void func_ov002_0229cd88(void *,const char *);
void func_ov002_0229cdb8(void *,const char *);
void func_ov002_0229cde8(void *,int);
void func_ov002_0229ce5c(char *,const char *,const char *);
void func_ov002_0229cf10(char *,const char *,int);
void func_ov002_0229cfa0(char *,const char *);
#ifdef GX_TEXT_CALLER
void func_ov002_021ae400(int,intptr_t);
int func_ov002_021ae484(intptr_t);
int func_ov002_021ae4a0(intptr_t,int);
// Values below 0x20000 are message IDs. Keep all higher pointer bits.
#define GX_TEXT_ARG(x) ((const char *)(uintptr_t)(x))
#define func_ov002_0229ce5c(d,f,s) func_ov002_0229ce5c(d,GX_TEXT_ARG(f),GX_TEXT_ARG(s))
#define func_ov002_0229cd88(d,s) func_ov002_0229cd88(d,GX_TEXT_ARG(s))
#define func_ov002_0229cdb8(d,s) func_ov002_0229cdb8(d,GX_TEXT_ARG(s))
#define func_ov002_0229cf10(d,f,n) func_ov002_0229cf10(d,GX_TEXT_ARG(f),n)
#define func_ov002_0229cfa0(d,s) func_ov002_0229cfa0(d,GX_TEXT_ARG(s))
#endif
