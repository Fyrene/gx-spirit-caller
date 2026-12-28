#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "card.h"
#include "card_assets.h"
#include "resources.h"
#define CardData_SetWork unused_legacy_set_work
#include "game/ov005_local.h"
#include "display_regs.h"
/* EUR */
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
extern DuelCardTables *gCardData;
int main(int argc,char **argv){
    CHECK(argc==4 && card_open_eur(argv[1]));
    FILE *f=fopen(argv[3],"wb");
    CHECK(f);
    int pc=atoi(argv[2]),runs=0;
    DuelCardTables tables={0};
    gCardData=&tables;
    Text_LoadHalfWidthFonts(12);
    for(int lang=0;lang<6;lang++){
        gSave.language=tables.language=lang;
        Text_SetLanguage(lang);
        for(int loaded=0;loaded<2;loaded++){
            if(loaded)GameText_Load(lang);
            char *ok=GameText_Get(TEXT_OK);
            CHECK(strlen(ok)<32 && !strchr(ok,'%'));
            for(int look=0;look<=16;look+=16)for(int button=0;button<3;button++){
                for(int id=TEXT_YES;id<=TEXT_OK;id++){
                    char label[128];
                    CHECK(strlen(GameText_Get(id))<sizeof label);
                    strcpy(label,GameText_Get(id));
                    memset(host_io,0,sizeof host_io);
                    memset(host_vram,0x55,0xa4000);
                    memset(host_palette,0x55,sizeof host_palette);
                    REG_DB_BG1CNT=0x100;
                    int before=duel_live_bytes(0);
                    CHECK((pc?Ov005_OpenDialog:eur_open)(&gOv005_Dialog,look|button,label));
                    CHECK(duel_live_bytes(0)==before && gOv005_Dialog.flags==(look|button));
                    CHECK(fwrite(&gOv005_Dialog,sizeof gOv005_Dialog,1,f)==1);
                    CHECK(fwrite(host_io,sizeof host_io,1,f)==1);
                    CHECK(fwrite(host_palette,sizeof host_palette,1,f)==1);
                    CHECK(fwrite(host_vram,0xa4000,1,f)==1);
                    runs++;
                }
            }
            GameText_Free();
        }
    }
    Text_FreeFonts();
    CHECK(!fclose(f) && runs==216);
    printf("%d dialogs\n",runs);
}
