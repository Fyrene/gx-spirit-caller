#include "duel.h"
#include "room.h"
#include "story.h"
#include "game/newgame.h"
#include "game/ov013_core.h"
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

RoomAssets room;
int has_save;
static Save slot;
static u32 checksum(const Save *s) {
    u32 hash=2166136261u;
    const unsigned char *data=(const unsigned char *)s;
    for (size_t i=0;i<sizeof *s;i++) hash=(hash^data[i])*16777619u;
    return hash;
}

int load_slot(const char *path) {
    FILE *f=fopen(path,"rb");
    if (!f) return 0;
    Save s;
    char tag[4];
    u32 expected;
    int ok=fread(tag,1,4,f)==4 && !memcmp(tag,"GXP1",4) &&
           fread(&s,sizeof s,1,f)==1 && fread(&expected,4,1,f)==1 &&
           fgetc(f)==EOF && expected==checksum(&s);
    fclose(f);
    if (!ok || s.language!=3 || !s.name[0] || s.name[16] ||
        !checkpoint(s.chapter,s.part) ||
        !(s.looks&31) || (s.looks&31)>10 || !(s.looks&992) || ((s.looks>>5)&31)>10)
        return 0;
    u32 stack_depth;
    memcpy(&stack_depth,(char *)&s+0xa38,4);
    if (stack_depth>8) return 0;
    slot=s;
    return has_save=1;
}
int save_slot(const char *path) {
    char tmp[256];
    if (snprintf(tmp,sizeof tmp,"%s.tmp",path)>=(int)sizeof tmp) return 0;
    FILE *f=fopen(tmp,"wb");
    if (!f) return 0;
    u32 hash=checksum(&data_02104f4c);
    int ok=fwrite("GXP1",1,4,f)==4 && fwrite(&data_02104f4c,sizeof slot,1,f)==1 &&
           fwrite(&hash,4,1,f)==1;
    if (fclose(f) || !ok) return 0;
#ifdef _WIN32
    if (!MoveFileExA(tmp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)) return 0;
#else
    if (rename(tmp,path)) return 0;
#endif
    return load_slot(path);
}
void restore_slot_data(void) { data_02104f4c=slot; }
void resume_slot(void) {
    restore_slot_data();
    gOv014_Player=(CharaMakePlayer){slot.looks&31,(slot.looks>>5)&31,1,1,0};
    stage=ROOM;
}

static int choose(Input p,int count,int *selection) {
    if (p.pressed&64) *selection=(*selection+count-1)%count;
    if (p.pressed&128) *selection=(*selection+1)%count;
    if (p.touch && p.x>=12 && p.x<244 && p.y>=25 && p.y<25+39*count) {
        *selection=(p.y-25)/39;
        return 1;
    }
    return p.pressed&1;
}
static void list(const char *items[],int count,int selection) {
    for (int i=0;i<count;i++) button(12,25+i*39,232,34,items[i],i==selection);
}

static int dialog;
int room_picking(void) { return stage==ROOM && !dialog; }
int room_tick(Input p) {
    static int cursor,place;
    static const int pictures[]={8,4,3};
    Save *s=&data_02104f4c;
    int key=p.pressed;
    char stats[32];
    image(0,room.bg[0]);
    image(N,room.bg[1]);
    box(0,0,W,21,0x0b2045);
    label(6,5,s->name,0xffffff);
    snprintf(stats,sizeof stats,"Lv.%u  %u DP",s->level,s->points);
    label(138,5,stats,0xf5ab39);
    if (dialog && (key&2)) { dialog=0; cursor=0; return 0; }
    if (dialog==1) {
        const char *items[]={"Sauvegarder","Annuler"};
        list(items,2,cursor);
        if (choose(p,2,&cursor)) {
            dialog=cursor?0:(save_slot("gx.pc-save")?2:3);
            cursor=0;
        }
    } else if (dialog==2 || dialog==3) {
        button(8,80,240,32,dialog==2?"Partie sauvegardee":"Echec de la sauvegarde",1);
        if (p.touch || key) dialog=0;
    } else if (dialog==4) {
        const char *items[]={"Academie","Duel libre","Carte",s->chapter>2?"Continuer le scenario":s->part==4?"Visiter les dortoirs":"Aller en cours"};
        int count=s->chapter<44?4:3;
        list(items,count,cursor);
        if (choose(p,count,&cursor)) {
            if (cursor==3) story_continue();
            if (cursor==2) stage=ISLAND;
            dialog=cursor==0?5:cursor==1?7:0;
            cursor=0;
        }
    } else if (dialog==5) {
        const char *items[]={room.texts[19],room.texts[20],room.texts[21],"Retour"};
        image(0,room.bg[2]); image(N,room.bg[3]);
        list(items,4,cursor);
        if (choose(p,4,&cursor)) {
            place=cursor;
            dialog=cursor==3?0:6;
            cursor=0;
        }
    } else if (dialog==6) {
        int picture=Ov013_GetPlacePicture(place);
        if (picture==pictures[place]) image(0,room.bg[4+place]);
        image(N,room.bg[3]);
        button(12,40,232,38,room.texts[19+place],1);
        button(12,120,232,38,"Retour",0);
        if (p.touch || key) dialog=5;
    } else if (dialog==7) {
        extern int func_020a991c(void);
        dialog=0;
        start_duel(func_020a991c());
    } else if (dialog==8) {
        char summary[32];
        snprintf(summary,sizeof summary,"Cheveux %02d   Visage %02d",gOv014_Player.hair,gOv014_Player.face);
        button(12,68,232,36,summary,1);
        if (p.touch || key) dialog=0;
    } else {
        int selected=room_selection(p);
        if (selected) {
            if (selected==1) dialog=4;
            if (selected==2) stage=DECK;
            if (selected==3 || selected==5) dialog=8;
            if (selected==4) dialog=1;
            if (selected==6) dialog=7;
            cursor=0;
        }
    }
    return 0;
}
