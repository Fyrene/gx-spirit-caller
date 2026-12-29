#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "resources.h"
#include "model_loader.h"
#include "card_model.h"
#include "script_data.h"
static void *archive;
static const char gModelPathFormat[]="ARC:/%s";
static struct {int flags,reserved;} state3d;
#define gObject3dState state3d
static PcCardObject *related(int i){(void)i;assert(0);return NULL;}
static int Object3d_CheckFileFits(const char *s){return s!=NULL;}
static void *Object3d_LoadFile(const char *s){return archive=duel_try_load(s,4,0);}
static int mount(void *p){return p && p==archive;}
static void *Archive_GetFileAddress(const char *s){
    size_t n;return duel_arc_member(archive,duel_block_length(archive),s,&n);
}
#define Script_SetSharedValue(i,v) assert((i)==28 && !(v))
static int decode(void *data){
    assert(data && !memcmp(data,"YIMD",4));return 2;
}
static int read_operand(void *s,int mode,int val){assert(s && mode==0);return val;}
/* SOURCE */
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_script_data_load("pc-scripts.bin"));
    unsigned count;
    const PcScriptPart *parts=duel_script_parts(12,&count);
    assert(parts && count && parts[0].kind==3);
    unsigned *cmd=(unsigned *)parts[0].commands;
    assert(cmd[0]==0xf200000a && cmd[1]==0x42000015 && cmd[2]==0x020dcfc0);
    PcCardInput input;
    assert(pc_decode_card_input(cmd+2,21,&input));
    assert(!strcmp(input.file,"/effect/e0009_back.narc.LZ"));
    assert(!strcmp(input.animations[0],"e0009_back_mdlanm.bin"));
    assert(!strcmp(input.animations[1],"e0009_back_matanm.bin"));
    assert(input.animations[2] && !input.animations[3] && !input.animations[4]);
    PcCardObject a={.state={.pc=cmd+1}},b=a;
    assert(eur_model(&a,&input,-1,-1)==2);
    size_t bytes;
    void *member=duel_arc_member(archive,duel_block_length(archive),"ARC:/e0009_back_mdl.bin",&bytes);
    assert(member==a.resources[3] && bytes>=32);
    Result *model=duel_model_open(member,bytes);
    assert(model);
    Memory_FreeBlock(model);
    assert(!Archive_GetFileAddress("ARC:/e0009_back_mdlanm.bin"));
    assert(!Archive_GetFileAddress("ARC:/e0009_back_matanm.bin"));
    assert(Archive_GetFileAddress("ARC:/e0009_back_texanm.bin"));
    assert(observe(&b)==-1 && b.state.pc==cmd+1 && (b.flags&1) && !b.target);
    assert(b.resources[3] && !memcmp(b.resources[3],a.resources[3],32));
    duel_free(a.resources[0]);duel_free(b.resources[0]);
    puts("Group 12 model 21: EUR model decode requested, PC preflight stopped");
}
