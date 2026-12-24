#pragma once
#include "platform.h"

enum { TITLE, STORY, CREATION, ROOM, ISLAND, DUEL, DECK, SCRIPT_ERROR };
typedef struct { int op,a,b; } Instruction;
enum { SCRIPT_COUNT=317, CODE_SIZE=52738, BG_COUNT=38, ACTOR_COUNT=46, LINE_COUNT=3611 };
typedef struct { u32 chapter,part,variant,start,count; } Script;
typedef struct {
    char magic[4];
    unsigned char bg_id[BG_COUNT],actor_id[ACTOR_COUNT];
    u16 bg[BG_COUNT][N], portrait[ACTOR_COUNT][6][N];
    char lines[LINE_COUNT][256], names[ACTOR_COUNT][32];
    Script scripts[SCRIPT_COUNT];
    Instruction code[CODE_SIZE];
} StoryAssets;
extern StoryAssets story;
extern int stage;
void story_duel_result(int won);
int story_valid(void);
void story_continue(void);
int story_tick(Input pad);
int story_line(void);
void image(int start,const u16 *pic);
void box(int x,int y,int w,int h,u32 colour);
void label(int x,int y,const char *s,u32 colour);
void button(int x,int y,int w,int h,const char *s,int selected);
enum { ROUTE_ROOM=-2, ROUTE_RETRY=-3 };
int route_next(int script,int outcome);
int script_id(u32 chapter,u32 part,u32 variant);
int checkpoint(u32 chapter,u32 part);
extern const char *story_save_path;
int encounters(void);
