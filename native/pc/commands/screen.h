#pragma once
/* Scalar screen commands keep exactly three 32-bit arguments. The
 * prompt overload of 49 passes a native string to the same menu. */
int func_ov002_0229ade0(int command,int a,int b,int c);
void func_ov002_0229cd70(void *dst,const void *src,int bytes);
void pc_show_prompt_text(int mode,const char *text,int option);
