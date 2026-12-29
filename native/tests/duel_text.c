#include "card_context.h"
#include "duel_text.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { fprintf(stderr,"failure at %d\n",__LINE__); exit(1); } } while(0)
static unsigned char *read_blob(FILE *file,size_t *size) {
    uint32_t bytes;
    CHECK(fread(&bytes,4,1,file)==1 && bytes && bytes<1000000);
    unsigned char *buf=malloc(bytes);
    CHECK(buf && fread(buf,1,bytes,file)==bytes);
    *size=bytes;
    return buf;
}
int main(void) {
    FILE *file=fopen("duel-text.bin","rb");
    CHECK(file);
    size_t n[5];
    void *raw[5];
    for (int i=0;i<5;i++) raw[i]=read_blob(file,&n[i]);
    CHECK(fgetc(file)==EOF);
    fclose(file);
    CHECK(n[0]==596*4 && n[4]==3040*2);
    CHECK(!card_bind_dialog(raw[0],n[0]-1,raw[1],n[1]));
    CHECK(!card_bind_dialog(raw[0],n[0],raw[1],1));
    CHECK(card_bind_dialog(raw[0],n[0],raw[1],n[1]));
    CHECK(card_bind_names(raw[2],n[2],raw[3],n[3]));
    card_bind_tables(raw[4],NULL);
    char actual[1024],expect[1024];
    unsigned formats=0;
    for (uintptr_t i=0;i<596;i++) {
        const char *msg=(char *)raw[1]+((uint32_t *)raw[0])[i];
        CHECK(func_0202b7cc(i)==msg && strlen(msg)<256);
        Ov002_CopyDialogText(actual,(const char *)i);
        CHECK(!strcmp(actual,msg));
        Ov002_AppendDialogText(actual,(const char *)i);
        CHECK(strlen(actual)==2*strlen(msg) && !strcmp(actual+strlen(msg),msg));
        const char *marker=strstr(msg,"%s");
        if (!marker) continue;
        formats++;
        for (int k=0;k<3040;k++) {
            uint16_t slot=((uint16_t *)raw[4])[k];
            CHECK(slot<1460);
            const char *name=(char *)raw[3]+((uint32_t *)raw[2])[2*slot];
            CHECK(name==func_0202b100(4000+k) && strlen(name)<96);
            snprintf(expect,sizeof expect,"%.*s%s%s",(int)(marker-msg),msg,name,marker+2);
            func_ov002_0229ce5c(actual,(const char *)i,func_0202b100(4000+k));
            CHECK(!strcmp(actual,expect));
        }
    }
    CHECK(formats==56 && (uintptr_t)actual>UINT32_MAX);
    Ov002_FormatDialogNumber(actual,"[%d]",12345);
    CHECK(!strcmp(actual,"[12345]"));
    Ov002_StripDialogColourCodes(actual,"A@4B@2C");
    CHECK(!strcmp(actual,"ABC"));
    card_clear_names();
    *data_0219a93c=(struct GameText){0};
    for (int i=0;i<5;i++) free(raw[i]);
    puts("596 DLG records, 56 x 3040 name substitutions and tagged strings passed");
    return 0;
}
