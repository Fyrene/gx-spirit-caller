/* Compile the original translation units only in the differential harness.
 * Namespace the two distinct views. The tile argument is a scalar sentinel. */
#include "review_text_ref.h"
#include <stdlib.h>
#include <string.h>
#define gTextSettings latin_settings
#define func_02003f70 latin_layout
#include "../../src/main/func_02003f70.c"
#undef func_02003f70
#undef gTextSettings
Font latin_settings;

extern int func_02004684(unsigned char *);
static int punctuation(signed char *p) { return func_02004684((unsigned char *)p); }
#define func_02004684 punctuation
#define gTextSettings japan_settings
#define func_020048c0 japan_layout
#include "../../src/main/func_020048c0.c"
#undef func_020048c0
#undef gTextSettings
#undef func_02004684
FontData japan_settings;

static TextTrace *trace;
static void record(int code,int token,int x,int y,int size,int colour) {
    if (token!=42 || trace->count>=64) abort();
    int item[]={code,x,y,size,colour};
    memcpy(trace->glyph[trace->count++],item,sizeof item);
}
static void draw_latin(Text *t,int c,int arg,int x,int y,int size) {
    record(c,arg,x,y,size,t->color);
}
static void draw_japan(TextState *t,int c,int arg,int x,int y,int size) {
    record(c,arg,x,y,size,t->color);
}
void text_reference(int latin,char *s,unsigned char *width,int size,TextTrace *out) {
    trace=out;
    if (latin) {
        Text t={0};
        latin_settings.widths[size-8]=width;
        latin_settings.colour=out->ink;
        memcpy(&t,out->state,sizeof out->state);
        latin_layout(&t,s,42,1,2,size,draw_latin);
        memcpy(out->state,&t,sizeof out->state);
        out->rest=t.end-s;
        out->ink=latin_settings.colour;
    } else {
        TextState t={0};
        japan_settings.fonts[(size-8)/2].widths=width;
        japan_settings.color=out->ink;
        memcpy(&t,out->state,sizeof out->state);
        japan_layout(&t,(signed char *)s,42,1,2,size,draw_japan);
        memcpy(out->state,&t,sizeof out->state);
        out->rest=(char *)t.end-s;
        out->ink=japan_settings.color;
    }
}
