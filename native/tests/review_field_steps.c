#include "field_setup.h"
#include "game/scene2d.h"
#include "bg_banks.h"
#include "records.h"
#include "card.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>
extern u8 host_palette[2048],extended_obj[2][8192],host_sub_bg_ext[0x8000];
void eur_022a37c4(int *),eur_022aacc0(void *),eur_0229f57c(PcMenu *);
_Static_assert(offsetof(PcFieldSequence,index)==4 && offsetof(PcFieldSequence,step)==8 &&
               offsetof(PcFieldSequence,timer)==12 && sizeof(PcFieldSequence)==16,"phase words");
_Static_assert(offsetof(PcMenu,entries)==0x68 && offsetof(PcMenu,ids)==0x78 &&
               offsetof(PcMenu,options)==0x194+12 && offsetof(PcMenu,buttons)==0x198+12 &&
               sizeof(PcMenuButton)==32 && offsetof(PcMenuButton,state)==24,"menu");
#define CHECK(x) do { if(!(x)) {fprintf(stderr,"field:%d %s\n",__LINE__,#x);return 1;} } while(0)
static u8 snapshot[2][sizeof host_io+sizeof host_vram+sizeof host_obj_tiles+
                       sizeof host_palette+sizeof extended_obj+sizeof host_sub_bg_ext];
extern u8 data_ov002_022d016c[];
void eur_022aa7b8(void *),Ov002_LoadDuelField(void *);
int main(int argc,char **argv)
{
    CHECK(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    u8 *regions[]={host_io,host_vram,host_obj_tiles[0],host_palette,extended_obj[0],host_sub_bg_ext};
    size_t sizes[]={sizeof host_io,sizeof host_vram,sizeof host_obj_tiles,
                    sizeof host_palette,sizeof extended_obj,sizeof host_sub_bg_ext};
    int used=duel_live_bytes(0),runs=0;
    for(int test=0;test<4;test++)for(int n=0;n<(test==3?400:16);n++){
        PcMenu menu[2];
        int sequence[]={1,2,3,n};
        PcFieldSequence f={1,2,3,n};
        for(int variant=0;variant<2;variant++){
            memset(menu+variant,0,sizeof *menu);
            menu[variant].entries=menu[variant].ids=menu[variant].scratch=sequence;
            menu[variant].active=menu[variant].options=3;
            memset(menu[variant].buttons,0xa5,sizeof menu[variant].buttons);
            for(int i=0;i<6;i++)memset(regions[i],i?0x83+n:0,sizes[i]);
            host_io[0x1008]=(n*37)&255;
            host_io[0x1009]=n*79;
            host_io[0x1010]=host_io[0x1013]=0xff;
            static u8 before[sizeof snapshot[0]];
            size_t start=0;
            for(int i=0;i<6;i++){
                memcpy(before+start,regions[i],sizes[i]);
                start+=sizes[i];
            }
            if(test==0){
                if(variant)Ov002_InitDuelBanners(&f);
                else eur_022a37c4(sequence);
            }else if(test==1)(variant?Ov002_InitCardInfoGraphics:eur_022aacc0)(NULL);
            else if(test==3){
                int spell=n>=200?4336:0;
                memcpy(data_ov002_022d016c+0xdc,&spell,4);
                gSharedState.unkb84=n%200/4;
                *((u8 *)&gSave+4)=(n%4)<<3;
                (variant?Ov002_LoadDuelField:eur_022aa7b8)(NULL);
            }else (variant?Ov002_InitDialogGraphics:eur_0229f57c)(&menu[variant]);
            size_t pos=0;
            for(int i=0;i<6;i++){
                memcpy(snapshot[variant]+pos,regions[i],sizes[i]);
                pos+=sizes[i];
            }
            CHECK(memcmp(before,snapshot[variant],sizeof before));
            CHECK(duel_live_bytes(0)==used && pos==sizeof snapshot[0]);
        }
        CHECK(!memcmp(&f,sequence,sizeof f) && !memcmp(menu,menu+1,sizeof *menu));
        CHECK(!memcmp(snapshot[0],snapshot[1],sizeof snapshot[0]));
        runs++;
    }
    printf("%d full display and owner comparisons (%zu bytes each)\n",runs,sizeof snapshot[0]);
}
