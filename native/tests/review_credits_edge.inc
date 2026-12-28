#include "game/ov021_core.h"
#include "story_scene.h"
#include "janken/entry.h"
#include "geometry_buffer.h"
#include "card.h"
#include "script_data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"credits %d %s\n",__LINE__,#x);exit(1);} }while(0)
static int calls, result;
static SceneStep target;
static int step(void){
    calls++;
    gOv021_Credits.step=(gOv021_Credits.step+1)%6;
    return result;
}
static void Overlay_Request(int n,int next,SceneStep p){
    CHECK(n==9 && next==-1 && p==Ov009_RunPasswordScene);
    target=p;
}
/* EUR */
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]) && duel_script_data_load("pc-scripts.bin"));
    int count=0;
    for(int k=0;k<6;k++){
        Ov021Step saved=gOv021_CreditsSteps[k];
        CHECK((saved==NULL)==(k==STEP_END));
        if(saved)gOv021_CreditsSteps[k]=step;
        for(int credit=0;credit<=1;credit++) for(result=0;result<=1;result++){
            gSharedState.creditsByPassword=credit;
            Credits start={k,0x7654,1};
            calls=0;
            target=NULL;
            gOv021_Credits=start;
            int value=eur_run();
            Credits expected=gOv021_Credits;
            CHECK(calls==(saved!=NULL));
            calls=0;
            Scene_SetFunction(Ov021_RunCreditsScene);
            pc_geometry_begin();
            gOv021_Credits=start;
            CHECK(Ov021_RunCreditsScene()==value);
            CHECK(!memcmp(&expected,&gOv021_Credits,sizeof expected) && calls==(saved!=NULL));
            CHECK(pc_current_scene()==(target?target:Ov021_RunCreditsScene));
            pc_geometry_release();
            count++;
        }
        gOv021_CreditsSteps[k]=saved;
    }
    printf("credits %d step and return cases\n",count);
}
