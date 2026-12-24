/* Isolated tests with volatile in-memory saves. This is a separate target
 * and never changes the game executable or the natural input trace. */
#define main replay_application
#include "main.c"
#undef main
#include <stdlib.h>
#define CHECK(expr) do { if (!(expr)) { fprintf(stderr,"failed at %d %s\n",__LINE__,#expr); exit(1); } } while(0)
extern int load_placement(void), Story_GetChapter(void), Story_GetPart(void);
extern int SysWork_GetTimeSlot(void),func_020190c0(void),func_02019210(int);
extern void Area_ClearAllDuelists(void),Area_PlaceAllDuelists(void),SysWork_SetTime(unsigned);
extern void *native_random_state(void);
extern unsigned char *native_save_base(void);
extern unsigned char native_schedule[];
extern void *Duelist_GetState(int);
static unsigned run_case(int chapter,int part,int day,int slot,unsigned long long seed) {
    unsigned long long rng[]={seed,0x5d588b656c078965ULL,0x269ec3};
    memcpy(native_random_state(),rng,sizeof rng);
    memset(&data_02104f4c,0,sizeof data_02104f4c);
    unsigned char *sys=native_save_base()+12;
    data_02104f4c.chapter=chapter;
    data_02104f4c.part=part;
    memcpy(sys+0x8d4,&day,2);
    SysWork_SetTime(slot*16);
    CHECK(Story_GetChapter()==chapter && Story_GetPart()==part);
    CHECK(SysWork_GetTimeSlot()==slot && func_020190c0()==day%7);
    Area_ClearAllDuelists();
    Area_PlaceAllDuelists();
    unsigned count=0;
    for (int i=1;i<=95;i++) {
        unsigned char *row=Duelist_GetState(i);
        CHECK(row==sys+(func_02019210(i)-1)*24);
        unsigned id;
        memcpy(&id,row+8,4);
        if (!row[8] || ((id>>9)&255)!=(unsigned)i) continue;
        int weekend=day%7==0 || day%7==6;
        unsigned char *schedule=native_schedule+20*(2*i+weekend);
        short start,end;
        memcpy(&start,schedule,2);
        memcpy(&end,schedule+2,2);
        CHECK(chapter*100+part>=start && chapter*100+part<=end);
        CHECK(row[8]==schedule[4+slot]);
        count++;
    }
    CHECK(count==sys[0x8f8]);
    Area_ClearAllDuelists();
    CHECK(!sys[0x8f8]);
    for (int i=0;i<86;i++) CHECK(!sys[i*24+8]);
    return count;
}
int main(void) {
    CHECK(load_placement());
    CHECK(!run_case(1,1,1,0,0x2b2));
    unsigned long long state;
    memcpy(&state,native_random_state(),8);
    CHECK(state==0x43b51c70b6435503ULL);
    unsigned max=0,total=0;
    for (int day=1;day<=7;day++) for (int slot=0;slot<16;slot++) {
        unsigned n=run_case(2,1,day,slot,0x2b2);
        total+=n;
        if (n>max) max=n;
    }
    CHECK(max>1);
    printf("112 schedule cases, %u assignments, maximum %u, clear verified\n",total,max);
    return 0;
}
