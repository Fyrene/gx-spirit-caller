#include "game/scene2d.h"
#include "life_hud.h"
#include "card.h"
#include "resources.h"
#include "records.h"
#include "effect_audio.h"
#include <nnsys/g2d.h>
#include <stdio.h>
#include <string.h>
extern u8 host_oam[2048],host_obj_tiles[2][0x40000],host_palette[2048],gOv002_BoardOamManager[];
extern int gOv002_DuelInfo[];
extern void eur_022b02d4(int *),Ov002_DrawPhaseBar(int *);
extern void eur_022b005c(void *,int,int),Ov002_SetPhaseBar(void *,int,int);
extern void eur_022b3784(char *,int,int,int);
#define CHECK(x) do { if(!(x)) {fprintf(stderr,"bar:%d %s\n",__LINE__,#x);return 1;} } while(0)
static u8 tiles[sizeof host_obj_tiles],pal[sizeof host_palette],sprites[sizeof host_oam];
int main(int argc,char **argv)
{
    CHECK(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    int baseline=duel_live_bytes(0);
    for(unsigned n=0;n<512;n++){
        unsigned opts=0x5a5a5ae7u^(n&3)<<3^((n&256)?0xffffffe7u:0);
        memcpy((char *)&gSave+4,&opts,4);
        int state[]={0,(int)((n>>2)&7)-1,(int)((n>>5)&7)-1};
        for(int variant=0;variant<2;variant++){
            NNS_G2dInitOamManagerModule();
            CHECK(NNS_G2dGetNewOamManagerInstance(gOv002_BoardOamManager,0,128,0,32,1));
            (variant?Ov002_DrawPhaseBar:eur_022b02d4)(state);
            NNS_G2dApplyOamManagerToHW(gOv002_BoardOamManager);
            if(!variant)memcpy(sprites,host_oam,sizeof sprites);
            else CHECK(!memcmp(sprites,host_oam,sizeof sprites));
        }
    }
    int phases=0;
    for(int local=0;local<2;local++)for(int old=-1;old<2;old++)for(int player=0;player<2;player++)
    for(int prev=0;prev<8;prev++)for(int phase=0;phase<8;phase++){
        if(phase==6 || prev==6)continue;
        gOv002_DuelInfo[1]=local;
        int expected[5];
        for(int variant=0;variant<2;variant++){
            int state[]={old,prev,23,42,37};
            memset(host_obj_tiles,0xa5,sizeof tiles);
            (variant?Ov002_SetPhaseBar:eur_022b005c)(state,player,phase);
            if(!variant){memcpy(expected,state,sizeof state);memcpy(tiles,host_obj_tiles,sizeof tiles);}
            else CHECK(!memcmp(expected,state,sizeof state)&&!memcmp(tiles,host_obj_tiles,sizeof tiles));
            CHECK(duel_live_bytes(0)==baseline);
        }
        phases++;
    }
    void *sdat=func_02006c0c("sound/sound_data.sdat",4,0);
    void *sounds=func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sdat && sounds && pc_effect_attach(sdat,card_length(sdat)));
    int values[]={0,-8000,-1,1,8000};
    for(int i=0;i<5;i++)for(int side=0;side<2;side++)for(int mode=0;mode<6;mode++){
        PcLifeHud expected;
        int status[3];
        for(int variant=0;variant<2;variant++){
            CHECK(pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
            PcLifeHud h;
            memset(&h,0x33,sizeof h);
            memset(host_obj_tiles,0x46,sizeof tiles);
            memset(host_palette,0x65,sizeof pal);
            if(!variant)eur_022b3784((char *)&h,side,values[i],mode);
            else Ov002_StartLifePointChange(&h,side,values[i],mode);
            int now[]={Sound_GetStatus(0x39),Sound_GetStatus(0x4b),Sound_GetStatus(0x40)};
            if(!variant){
                int changed=0;
                for(int j=0;j<1024;j++)changed|=(host_obj_tiles[0][0x4780+j]!=0x46);
                CHECK(!!changed==(values[i]!=0 && mode!=5));
                for(int j=0;j<3;j++)CHECK(!!now[j]==(values[i]!=0 &&
                    (j==0?(mode==1 || mode==2):j==1?mode==3:mode==0)));
                expected=h;
                memcpy(status,now,sizeof status);
                memcpy(tiles,host_obj_tiles,sizeof tiles);
                memcpy(pal,host_palette,sizeof pal);
            }else{
                CHECK(!memcmp(&expected,&h,sizeof h)&&!memcmp(status,now,sizeof status));
                CHECK(!memcmp(tiles,host_obj_tiles,sizeof tiles)&&!memcmp(pal,host_palette,sizeof pal));
            }
            pc_sound_close();
            CHECK(duel_live_bytes(0)==baseline);
        }
    }
    pc_effect_detach();
    printf("512 OAM, %d phase transitions, 60 LP HUD comparisons\n",phases);
}
