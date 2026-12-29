/* Check EUR masks directly against the shared save owner on each ABI. */
#include "game/ov011_core.h"
#include "story_code.h"
#include <stdio.h>
#include <string.h>
#include <stddef.h>

_Static_assert(sizeof(ScriptWork)==32 && offsetof(ScriptWork,scriptRef)==0 &&
    offsetof(ScriptWork,nextScene)==4 && offsetof(ScriptWork,chapterScript)==8 &&
    offsetof(ScriptWork,flags)==16 && offsetof(SystemWork,storyStep)==0x918 &&
    offsetof(SystemWork,spiritDuel)+12==0x938 && sizeof(DuelistRecord)==24,"EUR event");
_Static_assert(SCRIPT_NOBTL==0 && SCRIPT_BEBTL==1 && SCRIPT_FASTINP==5 &&
               SCRIPT_FLAG_200==0x200,"EUR story choices");
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} }while(0)
extern int Duelist_GetPerson(int);
static Save expected;
static void replace_word(unsigned off,unsigned mask,unsigned value){
    unsigned word;
    unsigned char *p=(unsigned char *)&expected+12+off;
    memcpy(&word,p,4);
    word=(word&~mask)|(value&mask);
    memcpy(p,&word,4);
}
#define FIELD(member,val,off,mask,shift) do { \
    replace_word(off,mask,(unsigned)(val)<<(shift)); \
    (member)=(val); \
    CHECK(!memcmp(&expected,&gSave,sizeof expected)); \
}while(0)
int main(void){
    SystemWork *sys=SYSTEM_WORK();
    ScriptWork *event=SCRIPT_WORK();
    CHECK((char *)sys==(char *)&gSave+12 && (char *)event==(char *)sys+0x810);
    static Instruction marker;
    for(unsigned pattern=0;pattern<256;pattern++){
        memset(&gSave,pattern,sizeof gSave);
        expected=gSave;
        unsigned v=pattern^255;
        FIELD(event->trigger,v&15,0x81c,15,0);
        FIELD(event->duelist,v,0x824,255,0);
        FIELD(event->duelKind,v&31,0x82c,31u<<16,16);
        FIELD(event->chapterLoaded,v&1,0x828,1u<<25,25);
        FIELD(event->yourPack,v,0x828,255u<<16,16);
        FIELD(event->noEvent,v&1,0x828,1u<<24,24);
        FIELD(sys->showWindow,v&1,0x8e8,1u<<19,19);
        FIELD(sys->hideWindow,v&1,0x8e8,1u<<20,20);
        for(int id=1;id<=95;id++){
            int person=Duelist_GetPerson(id);
            DuelistRecord *state=Duelist_GetState(id);
            CHECK(person>0 && person<=86 && (char *)state==(char *)sys+24*(person-1));
            FIELD(state->talkedHere,0,24*(person-1)+8,0x100,8);
        }
        replace_word(0x810,~0u,0);
        pc_queue_story_code(&marker);
        CHECK(!memcmp(&expected,&gSave,sizeof expected));
        CHECK(pc_take_story_code()==&marker && !pc_take_story_code());
        CHECK(!memcmp(&expected,&gSave,sizeof expected));
    }
    puts("Story: 256 save patterns, 95 duelists, eight bit fields, one-shot script transfer");
    return 0;
}
