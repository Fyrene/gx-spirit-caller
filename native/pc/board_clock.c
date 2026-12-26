/* EUR 022aa338 and 022b02d4. Only the board uses a pointer argument
 * in the pair of routines originally called by 022a8c90. */
#include "game/scene2d.h"
#include <nnsys/g2d.h>
#include <string.h>

extern unsigned char data_ov002_022d0f98[];
extern int data_ov002_022cd73c[];
extern int func_ov002_021ca6f8(int);
extern int pc_turn_frames(void);
extern const int data_ov002_022ca510[];
typedef struct { u32 attributes; u16 tile, padding; } ClockSprite;

static unsigned orientation(void)
{
    u32 settings;
    memcpy(&settings,(const char *)&gSave+sizeof gSave.playTime,sizeof settings);
    return (settings >> 3) & 3;
}

static void place(ClockSprite *sprite,int x,int y)
{
    sprite->attributes = (sprite->attributes & 0xfe00ff00u)
                       | (((u32)x&511)<<16) | ((u32)y&255);
    NNS_G2dEntryOamManagerOam(data_ov002_022d0f98,sprite,1);
}

static void draw_time(int x,int y,int seconds,int blink,int show_tens)
{
    int minutes = seconds/60;
    int digits[] = {show_tens && minutes>=10 ? minutes/10 : -1, minutes%10,
                    (seconds%60)/10, seconds%10};
    ClockSprite sprite = {0};
    for (int i=0; i<4; ++i) {
        if (digits[i]<0) continue;
        sprite.tile = ((13+blink)<<12) | (0x8980/128+digits[i]);
        place(&sprite,x+i*5+(i>=2 ? 2 : 0),y);
    }
}

void pc_draw_clock(void)
{
    if (!gSharedState.timedDuel) return;
    unsigned mode = orientation();
    int x = mode&1 ? 0 : 224;
    int offset = mode&1 ? 2 : 9;
    int y = 40 - (mode/2)*16;
    if (gSharedState.timeLimit>0 && gSharedState.duelType!=2) {
        int seconds = gSharedState.timeLimit/60;
        int blink = seconds<60 && (gSharedState.frame&8);
        draw_time(x+offset,y+11,seconds,blink,1);
    }
    int frames = pc_turn_frames();
    int seconds = frames>0 ? frames/60 : 0;
    int blink = func_ov002_021ca6f8(data_ov002_022cd73c[1]) &&
                (gSharedState.frame & (seconds<60 ? 8 : 32));
    draw_time(x+offset,y+22,seconds,blink,0);
    ClockSprite background = {.attributes=0x80000000u,.tile=0xc10f};
    place(&background,x,y);
}

void func_ov002_022b02d4(int *selection)
{
    unsigned mode = orientation();
    int x = mode&1 ? 231 : 0;
    int y = mode&2 ? 0 : 16;
    ClockSprite sprite = {.attributes=0x80002000u};
    for (int i=0; i<6; ++i) {
        int tile = i==selection[2] ? 0x60 : i==selection[1] ? 0x58 : (0x1400+i*1024)/128;
        sprite.tile = 0x1400 | tile;
        place(&sprite,x,y);
        y += data_ov002_022ca510[i];
    }
}
