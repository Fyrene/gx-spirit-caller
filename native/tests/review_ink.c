#include "font.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
extern void Text_LoadFonts(int),Text_FreeFonts(void);
extern void Text_DrawOwn(TextState *,char *,char *,int,int,int);
extern void eur_Text_DrawOwn(TextState *,char *,char *,int,int,int);
extern void eur_Text_DrawOwnWithOutline(TextState *,char *,char *,int,int,int);
extern void eur_Text_DrawOwnWithDropShadow(TextState *,char *,char *,int,int,int);
#include "review_ruby.inc"
int main(int argc,char **argv){
    if(argc!=2 || !card_open_eur(argv[1]))return 2;
    Text_LoadFonts(0x1e0);  /* only the four LC sizes, both columns */
    TextDraw ref[]={eur_Text_DrawOwn,eur_Text_DrawOwnWithOutline,eur_Text_DrawOwnWithDropShadow};
    TextDraw pc[]={Text_DrawOwn,Text_DrawOwnWithOutline,Text_DrawOwnWithDropShadow};
    char samples[][32]={"AB","A@3B","@4AB@2C","A\nBC","\x82\xa0\x82\xa2","\x82\xa0@3\x82\xa2"};
    int sizes[]={8,10,12,16};
    unsigned fail=0;
    for(int style=0;style<3;style++){
        unsigned total=0,bad=0;
        for(int lang=0;lang<2;lang++)for(int s=0;s<(lang?4:6);s++)
        for(int digit=0;digit<(s==1||s==2||s==5?10:1);digit++)
        for(int i=0;i<4;i++)for(int offset=0;offset<8;offset++)for(int ink=0;ink<16;ink++){
            samples[1][2]=samples[2][1]=samples[5][3]=(char)('0'+digit);
            Text_SetLanguage(lang);
            _Alignas(8) char a[32*8*32],b[sizeof a];
            memset(a,0x52,sizeof a);
            memcpy(b,a,sizeof a);
            TextState t={0};
            Text_InitArea(&t,32,8);
            Text_SetOwnColours(&t,ink,15-ink);
            TextState u=t;
            ref[style](&t,samples[s],a,8+offset,8,sizes[i]);
            u32 colour=gTextSettings.colour,shadow=gTextSettings.shadow;
            Text_SetOwnColours(&u,ink,15-ink);
            pc[style](&u,samples[s],b,8+offset,8,sizes[i]);
            if(memcmp(a,b,sizeof a)||memcmp(&t,&u,sizeof t)||colour!=gTextSettings.colour||shadow!=gTextSettings.shadow){
                if(!bad)fprintf(stderr,"first diff style %d lang %d sample %d size %d offset %d ink %d pixels %d state %d\n",style,lang,s,sizes[i],offset,ink,memcmp(a,b,sizeof a),memcmp(&t,&u,sizeof t));
                bad++;
            }
            total++;
        }
        printf("style %d: %u mismatches of %u\n",style,bad,total);
        fail+=bad;
    }
    Text_FreeFonts();
    return fail!=0 || ruby_names();
}
