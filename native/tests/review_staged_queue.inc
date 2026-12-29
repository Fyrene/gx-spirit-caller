#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "script_request.h"
static struct { Requests queue; } gScriptShared;
#define Q gScriptShared.queue
static PcRequestTarget targets[2];
static void *staged[2];
static int items[6],arg;
static char gMiniMonsterImagePath[]="pictures";
typedef struct {int n,e[32][4];} Trace;
static Trace trace;
static void mark(int a,int b,int c){
    int row[]={a,b,c,Q.start};assert(trace.n<32);
    memcpy(trace.e[trace.n++],row,sizeof row);
}
static int String_Find(const void *p,const void *q){return strstr(p,q)?0:-1;}
static void *File_Load(const void *p,int a,int b){assert(a==4 && !b);mark(1,*(const char *)p,0);return items;}
static void *Card_LoadTexture16(int id){mark(2,id,0);return items+1;}
static void *Card_LoadTexture128(int id){mark(3,id,0);return items+2;}
static void *Card_LoadSmallPicture(int id){mark(4,id,0);return items+3;}
static int MonsterPicture_Find(const char *s){assert(!strcmp(s,"/monmini/test"));return 5;}
static void *read_part(char *p,int at,int n){assert(p==gMiniMonsterImagePath);mark(5,at,n);return items+4;}
static void *MonsterPicture_Load(const char *s){return read_part(gMiniMonsterImagePath,MonsterPicture_Find(s)*0x1024,0x1024);}
static void Texture_Load(void *p,int a,int b){mark(10+((int *)p-items),a,b);}
void pc_upload_request(PcRequestTarget *t,void *p){
    mark(20+((int *)p-items),t->a,t->b);t->pad12=31;
}
static void Memory_FreeBlock(void *p){mark(30,(int *)p-items,0);}
static void Memory_Free(void *p){Memory_FreeBlock(p);}
/* SOURCE */
static int nested,pc;
static void callback(void *p){
    assert(p==&arg && !Q.entries[Q.start].data);
    mark(31,Q.end,nested);
    if(nested){
        nested=0;
        Request next={.name="new",.a=616,.b=32};
        assert(pc_submit_request(&Q,&next,Memory_FreeBlock));
        assert((pc?LoadQueue_Run(1):eur(1))==1);
    }
}
static const char *names[]={"normal","/card16/0000","/card128/7039","/monmini/test","bg","sprite","/card24/1459"};
static int pairs;
static void check(int mode){
    Requests before=Q;
    PcRequestTarget prev[2],after[2];
    memcpy(prev,targets,sizeof prev);
    int prior=nested;
    pc=0;trace=(Trace){0};
    int a=eur(mode);
    Trace expected=trace;
    Requests end=Q;
    memcpy(after,targets,sizeof after);
    Q=before;memcpy(targets,prev,sizeof prev);
    pc=1;trace=(Trace){0};nested=prior;
    int b=LoadQueue_Run(mode);
    assert(a==b && !memcmp(&expected,&trace,sizeof trace));
    assert(!memcmp(&end,&Q,sizeof Q) && !memcmp(targets,after,sizeof after));
    pairs++;
}
int main(void){
    for(int start=0;start<144;start++)for(int k=0;k<7;k++)
    for(int mode=0;mode<3;mode++)for(int opts=0;opts<16;opts++){
        memset(staged,0,sizeof staged);
        memset(targets,0,sizeof targets);
        Q=(Requests){.start=start,.end=start};check(mode);
        targets[0].a=100;targets[0].b=32;
        Request r={.type=k<4?0:k==4?1:2,.a=100,.b=32,.sub=targets,
                   .callback=(opts&1)?callback:NULL,.arg=&arg};
        strcpy((char *)r.name,names[k]);
        nested=!!(opts&2);
        assert(pc_submit_request(&Q,&r,Memory_FreeBlock));
        check(2);
        if(opts&4)check(1);
        if(opts&8){
            if(opts&2){
                Query q={0,&arg,2};pc_cancel_request(&Q,&q);
            }else{
                strcpy((char *)r.name,"changed");
                assert(pc_submit_request(&Q,&r,Memory_FreeBlock));
            }
        }
        check(mode);
        for(int i=0;i<4;i++)check(i%2?0:2);
        assert(Q.start==Q.end);
        /* Recycle the same slot after wrap with a different destination. */
        Q.start=Q.end=start;
        r.sub=targets+1;r.callback=NULL;
        assert(pc_submit_request(&Q,&r,Memory_FreeBlock));
        check(1);check(2);assert(Q.start==Q.end);
    }
    Q=(Requests){0};
    for(int lap=0;lap<3;lap++)for(int j=0;j<144;j++){
        Request r={.type=1,.name="loop",.sub=targets+(lap&1)};
        assert(Q.start==j && pc_submit_request(&Q,&r,Memory_FreeBlock));
        check(1);check(2);assert(Q.start==Q.end);
    }
    printf("staged queue %d paired calls\n",pairs);
}
