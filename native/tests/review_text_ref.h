#pragma once
typedef struct {
    unsigned state[10];
    int rest,ink,count;
    int glyph[64][5];
} TextTrace;
void text_reference(int latin,char *text,unsigned char *width,int size,TextTrace *out);
