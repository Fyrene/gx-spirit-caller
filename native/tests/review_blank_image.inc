#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "card.h"
#include "card_storage.h"
#include "resources.h"
#define pc_backup_read read_memory
#define pc_backup_write write_memory
#define pc_backup_flush flush_memory
#define pc_backup_writable writable_memory
#include "pc/save/game_save.c"

static unsigned char media[PC_BACKUP_SIZE],initial[PC_BACKUP_SIZE],expected[PC_BACKUP_SIZE];
static unsigned char fresh[PC_SAVE_BYTES],actual[PC_SAVE_BYTES],guest[64];
static int writes,flushes,allow,fail;
int read_memory(unsigned at,void *to,size_t n){
    assert(at<=sizeof media && n<=sizeof media-at);
    memcpy(to,media+at,n);
    return 1;
}
int write_memory(unsigned at,const void *from,size_t n){
    assert(allow && at<=sizeof media && n<=sizeof media-at);
    if(++writes==fail)return 0;
    memcpy(media+at,from,n);
    return 1;
}
int flush_memory(void){assert(allow);flushes++;return fail!=60;}
int writable_memory(void){return allow;}
static struct {unsigned error;int f_c;} gSaveState;
static int edits;
static int CARD_IsEnabled(void){return 1;}
static int OS_GetLockID(void){return 3;}
static void Cartridge_LockBackup(int id){assert(id==3);}
static void Cartridge_UnlockBackup(int id){assert(id==3);}
static void OS_ReleaseLockID(int id){assert(id==3);}
static int Save_HasError(void){return gSaveState.error;}
static void ErrorScreen_HaltOnWrite(void){assert(0);}
static int CARDi_RequestStreamCommand(uintptr_t p,uintptr_t at,int n,int a,int b,int c,int cmd,int tries,int mode){
    assert(!a && !b && !c);
    if(cmd==6){assert(!p && n==4 && tries==1 && !mode);return read_memory(0,(void *)at,n);}
    assert(cmd==7 && tries==10 && mode==2);
    return write_memory(at,(void *)p,n);
}
static int unused_checksum(void *p,void *n){(void)p;(void)n;assert(0);return 0;}
static void DC_StoreRange(void *p,int n){(void)p;(void)n;assert(0);}
static void Recipe_DoNothing(void){}
static unsigned gSave_Recipes[2][2];
/* RECIPE */
static void mark(int rec,int i,int value){
    assert(!rec && i==edits/2 && value==1-(edits&1));
    change_bit(rec,i,value);
    memcpy((unsigned char *)&gSave+0xc64,gSave_Recipes,sizeof gSave_Recipes);
    edits++;
}
/* Share the completed local guest bytes, never the device or slot decision. */
static int Wifi_EnsureUserData(void){
    memcpy((unsigned char *)&gSave+0xc24,guest,sizeof guest);
    memcpy(gSave_Recipes,(unsigned char *)&gSave+0xc64,sizeof gSave_Recipes);
    return 1;
}
/* EUR */
static void setup(unsigned mask,int damaged){
    pc_save_detach();
    writes=flushes=edits=0;
    memset(media,0xa5,sizeof media);
    Header header={.version=0x20};
    memcpy(header.name,gSaveHeaderMagic,8);
    memcpy(media,&header,sizeof header);
    for(unsigned i=0;i<8;i++)if(mask>>i&1){
        unsigned char *p=media+address(i)+sizeof(Block);
        memset(p,i+1,PC_SAVE_BYTES);
        Block h={MAGIC,100+i,PC_SAVE_BYTES,Save_GetChecksum(p,PC_SAVE_BYTES)};
        memcpy(media+address(i),&h,sizeof h);
        if(damaged)p[0]^=1;
    }
    memcpy(initial,media,sizeof media);
    pc_restore_snapshot(media+0x10000);
}
static void check_guest(void){
    unsigned words[16];
    memcpy(words,actual+0xc24,sizeof words);
    assert(words[0]==64 && words[9]==0x4159584a);
    assert(words[15]==Save_GetChecksum(actual+0xc24,60));
    memcpy(guest,words,sizeof guest);
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]));
    static DuelCardTables db;
    pc_bind_card_tables(&db);
    const uint16_t name[]={'D','e','S','m','u','M','E'};
    gSharedState.version=2;
    allow=1;
    for(unsigned mask=0;mask<256;mask++){
        assert(pc_set_owner(1+mask%5,name,7));
        setup(mask,0);
        int last=-1;
        for(int i=0;i<8;i++)if(mask>>i&1)last=i;
        assert(Save_CheckBackup() && slot==last && Save_Exists()==!!mask);
        assert(!writes && !flushes);
        assert(Save_DeleteAll() && !Save_Exists() && slot==-1);
        assert(writes==59*!!mask && flushes==!!mask);
        pc_save_snapshot(actual);
        check_guest();
        memcpy(expected,media,sizeof media);
        memcpy(media,initial,sizeof media);
        pc_restore_snapshot(initial+0x10000);
        writes=0;
        gSaveState.f_c=last;
        assert(original() && gSaveState.f_c==-1 && writes==59*!!mask);
        assert(edits==100*!!mask && !memcmp(expected,media,sizeof media));
        pc_save_snapshot(fresh);
        assert(!memcmp(fresh,actual,sizeof fresh));
        assert(Save_CheckBackup() && !Save_Exists());
    }
    for(unsigned mask=1;mask<256;mask++){
        setup(mask,1);
        assert(!Save_CheckBackup() && !Save_Exists() && !checked && slot==-1);
        assert(!writes && !flushes && !memcmp(initial,media,sizeof media));
    }
    /* EUR read failure clears the slot before calling the reset body. */
    gSaveState.f_c=7;
    assert(recover()==1 && gSaveState.f_c==-1 && !edits && !writes);
    assert(!memcmp(initial,media,sizeof media));
    pc_save_snapshot(fresh);
    assert(!memcmp(fresh,actual,sizeof fresh));
    /* Failed writes are terminal for both title call sites. Compare
     * only the committed prefix, including untouched surrounding bytes. */
    for(fail=1;fail<=60;fail++){
        setup(255,0);
        assert(Save_CheckBackup() && slot==7);
        assert(!Save_DeleteAll() && slot==7);
        assert(writes==(fail==60?59:fail) && flushes==(fail==60));
        memcpy(expected,initial,sizeof expected);
        for(int i=0;i<fail-1;i++){
            unsigned off=i<8?0x20000+i*0x4000:i==8?0x8000:0x10000+(i-9)*512;
            memset(expected+off,0,i<8?16:4);
        }
        assert(!memcmp(expected,media,sizeof media));
    }
    fail=0;
    allow=0;
    setup(255,0);
    assert(Save_CheckBackup() && Save_Exists());
    pc_save_snapshot(fresh);
    assert(!Save_DeleteAll() && Save_Exists() && !writes && !flushes);
    pc_save_snapshot(actual);
    assert(!memcmp(fresh,actual,sizeof fresh) && !memcmp(initial,media,sizeof media));
    puts("256 reset image pairs, 255 damaged mounts refused, EUR recovery without writes, 60 terminal faults, read-only preserved");
}
