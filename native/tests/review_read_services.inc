#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card.h"
#include "effect_audio.h"
#include "review_impulse_bank.h"
extern int func_02037ab8(void *);
extern int func_02088d7c(void);
#include "nitro/fs.h"
extern int OS_IsThreadAvailable(void);
extern unsigned func_020931e8(void),OS_IsAlarmAvailable(void);
extern int File_Read(void *,void *,int);
extern int func_02038984(int *,void *,int,int);

extern int func_01ff8000(int *,int,void *,int);
static void check_spans(FILE *rom){
    uint32_t table[2],ranges[5176][2];
    assert(!fseek(rom,72,SEEK_SET) && fread(table,1,8,rom)==8 && table[1]==sizeof ranges);
    assert(!fseek(rom,table[0],SEEK_SET) && fread(ranges,1,sizeof ranges,rom)==sizeof ranges);
    int reads=0;
    for(unsigned i=0;i<5176;i++)for(int j=0;j<2;j++){
        int pos=ranges[i][j];
        unsigned char expected[1026],got[1028];
        assert(pos>=513 && !fseek(rom,pos-513,SEEK_SET));
        assert(fread(expected,1,sizeof expected,rom)==sizeof expected);
        memset(got,0x55,sizeof got);
        assert(func_01ff8000(&pos,-513,got+1,sizeof expected));
        assert(pos==(int)ranges[i][j] && !memcmp(got+1,expected,sizeof expected));
        assert(got[0]==0x55 && got[1027]==0x55);
        reads++;
    }
    int pos=0x8000000;
    unsigned char byte=7;
    assert(func_01ff8000(&pos,0,NULL,0));
    assert(!func_01ff8000(&pos,0,&byte,1) && !func_01ff8000(&pos,0,&byte,-1));
    assert(!func_01ff8000(&pos,0x7fffffff,&byte,1));
    pos=0;
    assert(!func_01ff8000(&pos,-1,&byte,1) && byte==7);
    printf("raw EUR boundaries %d matched\n",reads);
}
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
    check_spans(rom);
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
        if(!stage){
            int end=0x8000000-512;
            unsigned char tail[513]={0};
            int status=func_02038984(&end,tail,513,1);
            assert(status==(pass==1?-1:0) && !tail[512]);
        }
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
    for(int wait=0;wait<2;wait++){
        attach_impulses(32728);
        PcSoundRecord r={.kind=4};
        PcSoundDriver driver=pc_effect_driver();
        int16_t out[2*370];
        assert(driver.load(&r,0,0x8000,0,0));
        assert(!func_02037ab8(NULL));
        assert(pc_audio_stereo(out,370)==370);
        assert(func_02037ab8(NULL));
        assert(func_02038984(&pos,actual,sizeof actual,wait)==(int)sizeof actual);
        assert(!func_02037ab8(NULL) && !memcmp(actual,expected,sizeof actual));
        pc_effect_detach();
    }
    assert(FS_CloseFile(file));
    printf("read services %d EUR reads across five batch states before, during and after capture\n",reads);
}
