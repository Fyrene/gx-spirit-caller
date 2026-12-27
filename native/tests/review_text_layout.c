#include "review_text_ref.h"
#include "font.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void Text_LoadFonts(int);
extern void Text_FreeFonts(void);
static TextTrace actual;
static char tiles;
static void draw(TextState *t,int code,char *dst,int x,int y,int size) {
    if (dst!=&tiles || actual.count>=64) abort();
    int item[]={code,x,y,size,t->colour};
    memcpy(actual.glyph[actual.count++],item,sizeof item);
}
int main(int argc,char **argv) {
    if (argc!=2 || !card_open_eur(argv[1])) return 1;
    Text_LoadFonts(15);
    /* Pad past terminators for the legacy two-byte punctuation lookahead. */
    char cases[][80]={"","A B? C","Alpha@2Beta@7Z","A\nBC DE\nF","A /B-C.D, G",
        "AA ! BB : CC ; DD ?","Z(A)AR","  X   Y  ","A\tB\rC",
        "\x82\xa0\x81\x41\x82\xa2","\x81\x69\x82\xa0\x81\x42\x81\x6a",
        "\x82\xa0@3\x82\xa2\x81\x41\x81\x42"};
    unsigned tests=0,errors=0;
    for (int latin=0;latin<=1;latin++)
    for (int row=0;row<4;row++)
    for (int c=0;c<(latin?8:12);c++)
    for (int w=1;w<=16;w++)
    for (int k=0;k<64;k++) {
        char *s=cases[c];
        int size=8+row*2;
        TextState t;
        Text_InitArea(&t,w,2+(w%5));
        t.colour=9;
        t.marginRight=k%4;
        t.marginBottom=w%4;
        if (k&1) t.flags|=TEXT_ONE_LINE;
        if (k&2) t.fixed=1;
        if (k&4) { t.delay=1; t.cursor=3; }
        if (k&8) { t.flags|=PC_TEXT_CUSTOM_SPACE; t.space=3; }
        if (k&16) t.advance=5;
        if (k&32) t.lineHeight=10;
        TextTrace expected={.ink=9};
        memcpy(expected.state,&t,sizeof expected.state);
        text_reference(latin,s,gTextSettings.widths[row],size,&expected);
        Text_SetLanguage(latin);
        gTextSettings.colour=9;
        memset(&actual,0,sizeof actual);
        Text_Layout(&t,s,&tiles,1,2,size,draw);
        memcpy(actual.state,&t,sizeof actual.state);
        actual.rest=t.rest-s;
        actual.ink=gTextSettings.colour;
        tests++;
        if (memcmp(&actual,&expected,sizeof actual) && ++errors<=5)
            fprintf(stderr,"latin%d size%d case%d width%d mask%d rest %d/%d glyphs %d/%d\n",
                    latin,size,c,w,k,expected.rest,actual.rest,expected.count,actual.count);
    }
    Text_FreeFonts();
    printf("Text layout vs EUR C: %u differences in %u cases\n",errors,tests);
    return errors!=0;
}
