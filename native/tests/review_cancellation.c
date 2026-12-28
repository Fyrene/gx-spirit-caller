/* Exercise release before and after the palette handoff and retained model archives. */
#include "pc/game/ov000_story.h"
int check_archive_refs(int);
#include "resources.h"
#include "card.h"
#include <nitro/gx.h>
#include <stdio.h>
#include <string.h>
extern unsigned char extended_obj[2][8192];
#define CHECK(x) do { if(!(x)) {fprintf(stderr,"cancel:%d %s\n",__LINE__,#x);return 1;} } while(0)
int main(int argc,char **argv)
{
    CHECK(argc==2 && card_open_eur(argv[1]));
    int baseline=duel_live_bytes(0);
    CHECK(!check_archive_refs(baseline));
    GX_SetBankForSubOBJExtPltt(256);
    for(int lang=0;lang<6;lang++){
        gSave.language=lang;
        CHECK(Ov000_InitPortraits());
        for(int id=1;id<=95;id++){
            int side=(lang+id)%2;
            Portrait *p=gOv000_Portraits+side,*other=gOv000_Portraits+1-side;
            unsigned char *dst=extended_obj[1]+(side+1)*512;
            memset(dst,0x5a,512);
            Ov000_LoadPortrait(other,id,512);
            int used=duel_live_bytes(0);
            Ov000_LoadPortrait(p,id,512);
            CHECK(p->coloursFile && p->coloursWaiting);
            CHECK(!Ov000_FreePortrait(p) && !p->coloursWaiting && !p->coloursFile && !p->colours);
            Ov000_SendPortraitColours(p);
            CHECK(duel_live_bytes(0)==used && other->coloursWaiting);
            for(int j=0;j<512;j++)CHECK(dst[j]==0x5a);
            Ov000_LoadPortrait(p,id%95+1,512);
            Ov000_LoadPortrait(p,id,512);
            CHECK(p->coloursWaiting && p->coloursFile);
            Ov000_SendPortraitColours(p);
            Ov000_SendPortraitColours(other);
            CHECK(!memcmp(dst,extended_obj[1]+(2-side)*512,512));
            CHECK(!Ov000_FreePortrait(p) && !Ov000_FreePortrait(other));
            CHECK(!Ov000_FreePortrait(p) && duel_live_bytes(0)==baseline);
        }
    }
    puts("64 retained archive combinations, 570 cancellations and replacements");
}
