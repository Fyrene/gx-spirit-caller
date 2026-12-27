/* Export the observable script entry contracts for a private comparison. */
#include "script_data.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
int main(int argc,char **argv) {
    CHECK(argc==2 && duel_script_data_load(argv[1]));
    for (unsigned i=0;i<PC_SCRIPT_COUNT;i++) {
        unsigned *header=duel_script_header(i);
        unsigned n=0;
        const PcScriptPart *p=duel_script_parts(i,&n);
        int count=0;
        if (i>=2 && i<80) {
            PcEffectDefinition *def=&data_ov002_022cd090[i-2];
            CHECK(def->resource==header);
            count=def->count;
        }
        CHECK(!!header==!!n && !!n==!!p && n<=128);
        for (unsigned j=0;header && j<i;j++) CHECK(header!=duel_script_header(j));
        printf("%u %u %d %u",i,header?*header:0,count,n);
        for (unsigned j=0;j<n;j++) {
            unsigned word;
            CHECK(p[j].commands && p[j].kind<7);
            memcpy(&word,p[j].commands,4);
            printf(" %u %u",p[j].kind,word);
        }
        puts("");
    }
    unsigned fake=0xf1000000;
    CHECK(!Script_Open(NULL) && !Script_Open(&fake));
    PcScriptPlayer *player=&data_02194340;
    for (unsigned i=0;i<8;i++) player->slots[i].script=duel_script_header(i&1);
    PcScriptPlayer before;
    memcpy(&before,player,sizeof before);
    CHECK(!Script_Open(duel_script_header(0)) && !memcmp(player,&before,sizeof before));
    return 0;
}
