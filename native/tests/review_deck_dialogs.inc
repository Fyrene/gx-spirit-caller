#include "script_data.h"
#include "script_player.h"
_Static_assert(sizeof(DialogLayout)==20 && PC_CARD_DIALOG==91,"EUR dialog tables");
static int solo_dialogs(int lang){
    Dialog *d=&gOv006_Dialog;
    int opened=0,clipped=0,longest=0;
    Text_SetLanguage(lang);
    Text_LoadFonts(0xa4);
    CHECK(ScriptPlayer_Init() && ScriptPlayer_SetOption(0,1));
    CHECK(ScriptPlayer_SetObjectLimit(OBJECT_SPRITE,168));
    CHECK(Ov006_InitDialog(d));
    for(int id=4000;id<7040;id++){
        char *name=Card_GetName(id);
        int n=Runtime_GetStringLength(name);
        CHECK(n>=0 && (size_t)n==strlen(name));
        if(n>longest) longest=n;
        int w=Text_GetWidthWithSpaces(name,12,5);
        for(int limit=156;limit<=192;limit+=limit==156?24:12){
            if(w<=limit && (!n || w>0)) continue;
            char cut[36];
            int len=n<34?n:34;
            do {
                CHECK(len>0);
                --len;
                memcpy(cut,name,len);
                cut[len]=0;
            } while(Text_GetWidthWithSpaces(cut,12,5)>limit-12);
            CHECK(len+2<36 && !memcmp(cut,name,len));
            clipped++;
        }
    }
    for(int number=0;number<DIALOGS;number++){
        if(number==DIALOG_SEND_RECIPE || number==DIALOG_CHOOSE_PLACE ||
           number==DIALOG_FINISH_TRADE || number==DIALOG_TRADE_FULL ||
           number==DIALOG_TIME_UP) continue;
        const DialogLayout *layout=&gOv006_Dialogs[number];
        DialogLayout raw;
        CHECK(card_overlay_data(6,0x21cee4e - 0x21b2280+number*20,&raw,sizeof raw));
        CHECK(!memcmp(&raw,layout,sizeof raw));
        int card=layout->argument==DIALOG_WITH_CARD?4507:0;
        CHECK(layout->argument==(card?DIALOG_WITH_CARD:DIALOG_ONLY_TEXT));
        if(layout->text){
            char *fmt=GameText_Get(layout->text);
            char *spec=strchr(fmt,'%');
            if(card){
                CHECK(spec && spec[1]=='s' && !strchr(spec+2,'%'));
                CHECK(strlen(fmt)-2+longest<256);
            }else CHECK(!spec && strlen(fmt)<256);
        }
        CHECK(Ov006_SetDialogWindowTiles(d,802,13) && Ov006_SetDialogTextTiles(d,2,14));
        CHECK(Ov006_OpenDialog(d,number,card));
        CHECK(d->number==number && d->card==card && !d->recipe && d->script);
        CHECK(d->script->script==duel_script_header(PC_CARD_DIALOG));
        CHECK(d->width==raw.width && d->height==raw.height);
        CHECK(Ov006_CloseDialog(d) && !d->script);
        opened++;
    }
    CHECK(opened==24 && clipped && Ov006_FinishDialog(d) && ScriptPlayer_Finish());
    Text_FreeFonts();
    printf("language %d: %d solo dialogs, longest %d bytes, %d clipped names\n",lang,opened,longest,clipped);
    return 0;
}
