#include "card_storage.h"
#include "card_readers.h"
#include <stddef.h>
extern char *Card_GetRubyName(int);
extern void Text_DrawWithRuby(signed char *,char *,int,int,int);
extern void eur_ruby(signed char *,char *,int,int,int);
_Static_assert(offsetof(TextState,x)==8,"EUR ruby cursor");
#define REQUIRE_RUBY(x) do { if(!(x)){fprintf(stderr,"ruby check %d %s\n",__LINE__,#x);return 1;} }while(0)
static int ruby_names(void){
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=0;
    CardData_Load(0);
    Text_SetLanguage(0);
    unsigned char seen[1460]={0};
    int marked=0,rows=0;
    Text_LoadHalfWidthFonts(0x24);
    unsigned char prefix[4096];
    memcpy(prefix,gTextSettings.lc,sizeof prefix);
    Text_LoadFonts(0x24);
    REQUIRE_RUBY(pc_font_bytes(gTextSettings.mono[0][1])>=sizeof prefix);
    REQUIRE_RUBY(!memcmp(gTextSettings.mono[0][1],prefix,sizeof prefix));
    /* Only the native wrapper reads the 512-glyph prefix. The EUR
       drawing routine still sees the entire independently loaded LC08. */
    REQUIRE_RUBY(!gTextSettings.lc);
    gTextSettings.lc=prefix;
    for(int id=4000;id<7040;id++){
        int idx=Card_GetIndex(id);
        REQUIRE_RUBY((unsigned)idx<sizeof seen);
        if(seen[idx])continue;
        seen[idx]=1;
        char *name=Card_GetRubyName(id);
        size_t n=strlen(name)+1;
        REQUIRE_RUBY(n<=512);
        marked+=strstr(name,"$R")!=NULL;
        signed char a[512],b[512];
        memcpy(a,name,n);

        _Alignas(8) char ref[0x1800],actual[0x1800];
        memset(ref,0x52,sizeof ref);
        memcpy(actual,ref,sizeof ref);
        Text_InitArea(&gTextState,64,3);
        Text_SetColours(15,0);
        eur_ruby(a,ref,1,1,12);
        TextState result=gTextState;
        /* Reuse the same input address so a retained rest pointer must
           agree byte for byte even if layout stopped before the end. */
        memcpy(b,a,n);
        memcpy(a,name,n);
        Text_InitArea(&gTextState,64,3);
        Text_SetColours(15,0);
        Text_DrawWithRuby(a,actual,1,1,12);
        if(memcmp(a,b,n)||memcmp(ref,actual,sizeof ref)||memcmp(&result,&gTextState,sizeof result)){
            fprintf(stderr,"ruby mismatch id %d, pixels %d state %d\n",id,memcmp(ref,actual,sizeof ref),memcmp(&result,&gTextState,sizeof result));
            return 1;
        }
        rows++;
    }
    gTextSettings.lc=NULL;
    Text_FreeFonts();
    CardData_Free();
    printf("Ruby: %d rows, %d annotated\n",rows,marked);
    return rows!=1460 || !marked;
}
