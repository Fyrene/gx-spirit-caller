#pragma once
#include <stdint.h>

// Views in 021b3314, 021b342c, 021b3474 and 021b3544 describe one object.
// Keep slot/size bits in their original order, widen source and callback.
typedef struct {
    int x,y,z;
    char *source;
    unsigned offset;
    void (*draw)(void *,char *,uintptr_t,int,int,int);
    int which;
    unsigned enabled:1,dirty:1,font:4,width:6,height:6,style:6,slot:6,reserved:2;
    unsigned palette:4,colorA:4,colorB:4,mode:2;
} ChoiceWidget;
void func_ov000_021b3314(ChoiceWidget *,int,int,int,int,int,int,int,int,int);
void func_ov000_021b3544(ChoiceWidget *);
extern ChoiceWidget choice_widget;
void func_ov000_021ae2cc(int n);
