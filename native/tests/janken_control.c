/* A unit test of the real gameplay update. Deliberately excludes the
 * top-level loader and scene transition. Never called by the game. */
#include "../janken_control.c"
#include <string.h>
extern void *func_02006c0c(const char *,int,int);
extern void host_touch(int,int,int),duel_release_group(unsigned);
extern int duel_live_bytes(unsigned);
#define VERIFY(x) do { if(!(x)) {fprintf(stderr,"Janken failed at %d: %s\n",__LINE__,#x);return 0;} }while(0)
static void press(unsigned keys) {
    gKeys.pressed=gKeys.repeated=gKeys.held=keys;
}
extern int (*next_scene)(void);
extern int scene_request_matches(int,int,int,unsigned);
static int bind_set(AnimationBank **bank,CellBank **cells,CellAnimation **sprites,void **files,
                    char *base,int count,int offset,int palette,int engine) {
    char names[4][64];
    SpriteFiles paths={names[0],names[1],names[2],names[3]};
    Ov003_WriteSpritePaths(&paths,base);
    const unsigned char *anim=func_02006c0c(paths.nanr,4,0);
    VERIFY(anim && anim[24]==count && !anim[25]);
    SpriteSet_Load(bank,cells,sprites,offset,palette,engine,&paths,0,count==3 || count==4?0x40:0x20,files);
    VERIFY(*bank && *cells && files[0] && files[1]);
    for(int i=0;i<count;i++) VERIFY(sprites[i] && sprites[i]->control.sequenceIndex==(unsigned)i);
    return 1;
}
#define BIND(set,base,n,off,pal,engine) VERIFY(bind_set(&(set).animationBank,&(set).cellBank,(set).sprites,(set).files,base,n,off,pal,engine))
int check_janken_control(void) {
    Janken *j=&gOv003_Janken;
    JankenData *d=&gOv003_SceneState;
    Touch_Init();
    memset(&gSharedState,0,sizeof gSharedState);
    gSharedState.controls[1]=CONTROL_COMPUTER;
    gSharedState.firstPlayer=FIRST_PLAYER_WINNER;
    VERIFY(!duel_live_bytes(0));
    for (int i=0;i<HANDS;i++) {
        Touch_Init();
        press(0);
        JankenButton *button=&gOv003_Buttons.list[i];
        host_touch(1,button->x+1,button->y+1);
        VERIFY(!Ov003_ChooseHand(j) && j->hand==i);
        host_touch(0,0,0);
        VERIFY(Ov003_ChooseHand(j) && d->playerHand==i);
    }
    Touch_Init();
    press(KEY_RIGHT);
    VERIFY(!Ov003_ChooseHand(j) && j->hand==0);
    press(KEY_LEFT);
    VERIFY(!Ov003_ChooseHand(j) && j->hand==2);
    unsigned outcomes=0;
    for (unsigned seed=0;seed<=20;seed++) {
        memset(j,0,sizeof *j);
        memset(d,0,sizeof *d);
        memset(&gSharedState,0,sizeof gSharedState);
        gSharedState.player=seed&1;
        gSharedState.controls[1-gSharedState.player]=CONTROL_COMPUTER;
        gSharedState.firstPlayer=FIRST_PLAYER_WINNER;
        gSave.looks=gSharedState.opponentLooks=0x52008442;
        gSharedState.unkbbc[1]=69;
        gSharedState.unkbc4[1]=123;
        next_scene=NULL;
        VERIFY(!Duel_RunScene() && scene_request_matches(3,1,3,0x021ca1fc));
        VERIFY(gSharedState.duelStep==2);
        CardData_SetWork(gOv003_GameText);
        CardData_Load(3);
        GameText_Load(3);
        VERIFY(gCardData==&d->gameText && gCardData->text && !d->playerHand);
        SpriteList_Create(ENGINE_MAIN|ENGINE_SUB);
        for(int side=0;side<2;side++) {
            int engine=SIDE_ENGINE(side);
            Ov003_LoadFigure(j,side);
            BIND(j->coins[side].cursor,gOv003_PathCoinCursor,4,CURSOR_PICTURE,CURSOR_COLOURS,engine);
            BIND(j->orders[side].bar,gOv003_PathSenkouBar,4,ORDER_BAR_PICTURE,ORDER_BAR_COLOURS,engine);
            BIND(j->orders[side].cursor,gOv003_PathSenkouBarCursor,4,ORDER_CURSOR_PICTURE,ORDER_CURSOR_COLOURS,engine);
            BIND(j->coins[side].coin,gOv003_PathCoinObj,10,COIN_PICTURE,COIN_COLOURS,engine);
            BIND(j->coins[side].shine,gOv003_PathCoinKati,1,SHINE_PICTURE,SHINE_COLOURS,engine);
        }
        BIND(j->clock,gOv003_PathTimeObj,3,CLOCK_PICTURE,CLOCK_COLOURS,ENGINE_SUB);
        REG_BG0CNT=REG_DB_BG0CNT=BG_MAP(26);
        /* Isolated replay from the first update after loading. */
        int replay=seed==20;
        j->figureX=-176;
        if(replay) gSharedState.frame=43558;
        func_020a9950(replay?gSharedState.frame:seed);
        int ended=0,hands=0,selected=0;
        for(int frame=0;frame<2000;frame++) {
            press(0);
            if(replay) {
                if((43441+frame-43100)%90==0) { press(KEY_A); hands++; }
            } else if(j->step==STEP_CHOOSE_HAND) { press(KEY_A); hands++; }
            if(!replay && j->step==STEP_CHOOSE_ORDER && d->result>0) {
                if((seed&1) && !selected) { press(KEY_DOWN); selected=1; }
                else press(KEY_A);
            }
            gSharedState.frame++;
            ended=Ov003_UpdateJanken();
            if(replay && getenv("GX_JANKEN_TRACE")) {
                extern char data_02102aa0[4];
                unsigned rng;
                memcpy(&rng,data_02102aa0,4);
                unsigned words[]={gSharedState.frame,gSharedState.duelStep,gSharedState.firstPlayer,rng,
                    gSave.looks,j->state,j->step,j->phase,j->timer,j->hand,j->opponentHand,j->figureX,
                    d->playerHand,d->opponentHand,d->order,d->result};
                printf("update %d",43441+frame);
                for(unsigned k=0;k<sizeof words/sizeof *words;k++) printf(" %u",words[k]);
                puts("");
            }
            if(j->step==STEP_RESULT) outcomes|=1u<<(1+d->result);
            if(frame==62) VERIFY(j->state==JANKEN_WIPE_IN);
            if(frame==63) VERIFY(j->state==JANKEN_PLAY);
            if(ended) break;
        }
        VERIFY(ended && hands && j->state==JANKEN_WIPE_OUT && d->result!=0);
        VERIFY(d->order==0 || d->order==1);
        if(d->result>0) VERIFY(d->order==selected);
        VERIFY(gSharedState.firstPlayer==FIRST_PLAYER_WINNER);
        for(int i=0;i<768;i++) VERIFY(G2_GetBG0ScrPtr()[i]==0x280a && G2S_GetBG0ScrPtr()[i]==0x200a);
        unsigned char *scene=(unsigned char *)&gSharedState;
        memset(scene+0xb6c,0x5a,16);
        unsigned guard=0x1234abcd;
        memcpy(scene+4,&guard,4);
        VERIFY(Ov003_FinishJanken()==1 && next_scene==Duel_RunScene);
        VERIFY(gSharedState.firstPlayer==(gSharedState.player^d->order));
        for(int k=0;k<16;k++) VERIFY(!scene[0xb6c+k]);
        VERIFY(!memcmp(scene+4,&guard,4));
        VERIFY(!j->clock.files[0] && !j->coins[1].coin.sprites[0]);
        VERIFY(next_scene()==0 && scene_request_matches(2,-1,2,0x0229ad88));
        VERIFY(gSharedState.duelStep==3);
        gCardData=NULL;
        VERIFY(!duel_live_bytes(0));
    }
    VERIFY(outcomes==7);
    memset(j,0,sizeof *j);
    puts("Original Janken update, 20 seeds, win/draw/loss, both wipes, keyboard, touch, release, original return to duel OK");
    return 1;
}
