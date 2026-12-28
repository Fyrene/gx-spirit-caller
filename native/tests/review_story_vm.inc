#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "game/ov000_story.h"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
static int id,arity,answer,called,base;
static StoryCommand gOv000_Commands[COMMANDS];
static int observe(int *args){
    CHECK(args==gOv000_Script.stack+base && !called++);
    for(int i=0;i<arity;i++)CHECK(args[i]==i+1000);
    return answer;
}
static StoryCommand resolve(int n){
    CHECK(id==n && pc_story_command(n)!=NULL);
    return observe;
}
/* EUR */
#define Ov000_StepScript port_step
#define pc_story_command resolve
#include "pc/Ov000_StepScript.c"
int main(int argc,char **argv){
    CHECK(argc==2);
    FILE *f=fopen(argv[1],"rb");
    CHECK(f);
    unsigned char token[3];
    int runs=0;
    while(fread(token,1,3,f)==3){
        id=token[1];arity=token[2];base=runs%32;
        CHECK(gOv000_CommandNames[id].argumentCount==arity && arity<32);
        gOv000_Commands[id]=observe;
        Instruction code[]={{OP_PUSH,0,0},{token[0],0,id},{OP_OPERATE,OPERATE_REST,0}};
        for(int variant=0;variant<4;variant++){
            answer=variant==0?0:variant==1?-7:1;
            static unsigned char ref[sizeof(Script)];
            for(int pc=0;pc<2;pc++){
                memset(&gOv000_Script,0,sizeof(Script));
                ScriptState *s=&gOv000_Script.state;
                s->code=code;s->pc=1;s->sp=base+arity;s->waitTime=variant==3;
                for(int i=0;i<arity;i++)gOv000_Script.stack[base+i]=1000+i;
                called=0;
                (pc?port_step:eur_step)();
                CHECK(called==(variant!=3));
                CHECK(s->pc==(variant==3?1:token[0]==OP_FUNCTION?3:answer?2:1));
                if(!pc)memcpy(ref,&gOv000_Script,sizeof ref);
                else CHECK(!memcmp(ref,&gOv000_Script,sizeof ref));
            }
            runs++;
        }
    }
    CHECK(feof(f) && !fclose(f) && runs==112132);
    printf("%d story dispatch pairs\n",runs);
}
