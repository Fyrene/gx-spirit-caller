/* Test-only access to the private tutorial view, with the production flags. */
#include "../pc/academy/lessons/ov010_tutorial.c"
#include "card.h"
#include "resources.h"
#include "effect_audio.h"
#include "controls.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d lang=%d id=%d %s\n",__LINE__,lang,id,#x);return 1;} } while(0)
int main(int argc,char **argv){
    int lang=0,id=0,total=0,shorter=0,prefetch=0,blank=0,maximum=0;
    CHECK(argc==2 && card_open_eur(argv[1]));
    void *sdat=func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    void *sounds=func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    int wrapped=0,wrapPrefetch=0,scrolls=0;
    for(lang=0;lang<6;lang++){
        gSave=(Save){.language=lang,.chapter=3,.part=1,.level=4};
        Text_SetLanguage(lang);
        pc_sample_controls(0,0,0,0);
        CHECK(Ov010_StartScene(MODE_TUTORIAL) && Ov010_LoadGraphics());
        Tutorial *t=&gOv010_Tutorial;
        for(id=1;id<=Ov005_GetTreeItemCount(t->tree);id++){
            if(Ov005_GetItemValue(t->tree,id) || Ov005_GetChildCount(t->tree,id))continue;
            TextPicture *p=&t->text;
            Ov010_OpenTutorialPage(id,&p->tiles);
            CHECK(p->tiles && p->width==26 && p->height);
            int h=p->height, rows=h<32?h:32, stride=p->width*64;
            char *vram=Vram_GetBankBaseCD();
            CHECK(!memcmp(p->tiles,vram+64,rows*stride));
            u16 *map=G2S_GetBG0ScrPtr();
            for(int y=0;y<32;y++){
                CHECK(p->rows[y]==(y<rows?y:-1));
                for(int x=0;x<26;x++){
                    CHECK((map[y*32+1+x]&1023)==(y<rows?1+y*26+x:0));
                }
            }
            int bottom=t->bar->max;
            CHECK(bottom>=0);
            if(bottom && bottom/8+19>=h)prefetch++;
            if(h<32 && (bottom+LIST_HEIGHT-1)/8>=h)blank++;
            if(h>=32 && bottom/8+19>=h)wrapPrefetch++;
            if(h>=32 && (bottom+LIST_HEIGHT-1)/8>=h)wrapped++;
            for(int step=0;step<=2*bottom;step++){
                int y=step<=bottom?step:2*bottom-step;
                int prev=p->y;
                Sprite sprites[128],*out=sprites;
                Ov015_SetScrollValue(t->bar,y);
                CHECK(Ov010_UpdateTutorialPage(&out)>=0);
                CHECK(p->y==y && out>=sprites && out<=sprites+128);
                CHECK(REG_DB_BG0OFS==(((unsigned)(prev-36)&511u)<<16));
                for(int k=0;k<64;k++) CHECK(!vram[k]);
                for(int r=prev/8;r<=(prev+150)/8;r++){
                    if(r>=h){
                        CHECK(h<32 && r<32);
                        for(int x=1;x<=26;x++) CHECK(!(map[32*r+x]&1023));
                    }else CHECK(p->rows[r&31]==r);
                }
                for(int r=y/8;r<y/8+20 && r<h;r++){
                    CHECK(p->rows[r&31]==r);
                    CHECK(!memcmp(p->tiles+r*stride,vram+64+(r&31)*stride,stride));
                }
                scrolls++;
            }
            if(h>maximum)maximum=h;
            shorter+=h<32;
            total++;
        }
        freePicture(&t->text);
        CHECK(Ov010_FinishScene());
        for(int i=0;i<3;i++)CHECK(!duel_live_bytes(i));
    }
    CHECK(total==1236 && shorter==1037 && !wrapped && wrapPrefetch==18);
    printf("%d scrolls, %d prefetched outside wrapped page, %d visible outside wrapped page\n",scrolls,wrapPrefetch,wrapped);
    printf("%d pages, %d short, %d prefetch, %d short pages with blank margin, max %d rows\n",total,shorter,prefetch,blank,maximum);
}
