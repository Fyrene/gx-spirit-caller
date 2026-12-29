#include "script_request.h"
#include <limits.h>
extern void *Script_GetSharedHandle(int);
extern int pc_deck_load_tables(void);
_Static_assert((int)RECIPE_CARDS==(int)PC_SCRIPT_PATHS && PC_RECIPE_FRAME==88 &&
    PC_RECIPE_LIST==90 && PC_RECIPE_CARDS==93,"recipe script roots and path capacity");
_Static_assert(offsetof(RecipeRequest,b)==8 && sizeof(RecipeRequest)==16,"native deck reference");

static int wide_number(int number){
    char digits[16];
    int n=snprintf(digits,sizeof digits,"%d",number);
    CHECK(n>0 && n<=11);
    for(int align=0;align<2;align++){
        _Alignas(u16) u8 bytes[26];
        memset(bytes,0x55,sizeof bytes);
        u8 *out=bytes+2-align;
        CHECK(Ov006_PrintWideNumber(NULL,out,number));
        CHECK(out[-1]==0x55 && out[2*n]==0 && out[2*n+1]==0x55);
        for(int i=0;i<n;i++){
            CHECK(out[2*i]==(digits[i]=='-'?0x81:0x82));
            CHECK(out[2*i+1]==(digits[i]=='-'?0x7c:0x4f+digits[i]-'0'));
        }
    }
    return 0;
}
static int recipe_rows(void){
    static RecipePage page;
    CHECK(pc_deck_load_tables());
    for(int n=-32768;n<=32767;n++) CHECK(!wide_number(n));
    CHECK(!wide_number(INT_MIN) && !wide_number(INT_MAX));
    for(int i=0;i<RECIPE_CARDS;i++){
        page.cardPaths[i][0]=(char)(i+1);
        CHECK(Script_SetPath(i,page.cardPaths[i]));
    }
    for(int i=0;i<RECIPE_CARDS;i++){
        CHECK(Script_GetSharedHandle(i)==page.cardPaths[i] && page.cardPaths[i][0]==i+1);
        CHECK(Script_SetPath(i,NULL));
    }
    for(int k=0;k<2;k++) for(int i=0;i<(k?SAMPLE_RECIPES:OWN_RECIPES);i++){
        page=(RecipePage){.kind=k,.purpose=RECIPES_TO_VIEW};
        page.places[k].first=i/6*6;
        page.places[k].row=i%6;
        page.request=(RecipeRequest){RECIPE_REQUEST_CHOOSE,17,
            Ov006_GetRecipe(&gOv006_CardStore,k,i)};
        CHECK(page.request.b==(k?gOv006_CardStore.sampleRecipes+i:gOv006_CardStore.ownRecipes+i));
        CHECK(Ov006_RunRecipeRequest(&page) && page.result==RECIPE_RESULT_CHOSEN && page.leaves);
        CHECK(page.chosen==((unsigned)k<<16|(unsigned)i));
        CHECK(page.request.kind==RECIPE_REQUEST_NONE && !page.request.a && !page.request.b);
        CHECK(!Ov006_RunRecipeRequest(&page));
    }
    puts("131076 wide decimal writes, 125 host paths and 82 recipe selections");
    return 0;
}
