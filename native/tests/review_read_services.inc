#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "effect_audio.h"
extern int func_02088d7c(void);
#include "nitro/fs.h"
extern int OS_IsThreadAvailable(void);
extern unsigned func_020931e8(void),OS_IsAlarmAvailable(void);
extern int File_Read(void *,void *,int);

static void ready(unsigned expected){
    assert((unsigned)OS_IsThreadAvailable()==expected);
    assert(func_020931e8()==expected && OS_IsAlarmAvailable()==expected);
}
int main(int argc,char **argv){
    assert(argc==2);
    ready(0);
    card_begin_batch();ready(0);
    card_finish_frame();ready(0);
    assert(!card_open_eur(NULL));ready(0);
    assert(card_open_eur(argv[1]));ready(1);
    FILE *rom=fopen(argv[1],"rb");assert(rom);
    _Alignas(int) unsigned char file[0x48]={0};
    FS_InitFile(file);
    assert(FS_OpenFile(file,"bin/CARD_Prop.bin"));
    int pos;memcpy(&pos,file+0x2c,4);
    assert(pos>0 && !fseek(rom,pos,SEEK_SET));
    unsigned char expected[2048],actual[1536];
    assert(fread(expected,1,sizeof expected,rom)==sizeof expected);
    fclose(rom);
    int reads=0;
    static const unsigned char bank[116]={
        [0]='S','D','A','T',[8]=116,[24]=64,[28]=40,[32]=104,[36]=12,
        [64]='I','N','F','O',[104]='F','A','T',' '
    };
    assert(!func_02088d7c() && pc_effect_attach(bank,sizeof bank));
    for(int pass=0;pass<3;pass++)for(int stage=0;stage<5;stage++){
        if(pass==1 && !stage)assert(func_020379f8(0));
        if(pass==2 && !stage)pc_effect_detach();
        assert(func_02088d7c()==(pass==1));
        if(stage==1 || stage==3)card_begin_batch();
        if(stage==2)card_submit();
        if(stage==4)card_finish_frame();
        ready(1);
        for(int i=0;i<512;i++){
            int len=513+i;
            assert(FS_SeekFile(file,i,0));
            memset(actual,0,sizeof actual);
            assert(File_Read(file,actual,len)==len);
            assert(!memcmp(expected+i,actual,len) && !actual[len]);
            ready(1); reads++;
        }
    }
    assert(FS_CloseFile(file));
    printf("read services %d EUR reads across five batch states before, during and after capture\n",reads);
}
