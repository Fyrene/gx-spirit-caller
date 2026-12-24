#pragma once
#include "ov018_core.h"
typedef struct { int step, unk04, nameFirst; } CharaScene;
typedef struct { u16 hair,face,clothes,disk; int changed; } CharaMakePlayer;
typedef struct { int row,column,toKeyboard,dialog; char name[21]; } CharaMakeMenu;
extern CharaScene gOv014_Scene;
extern CharaMakePlayer gOv014_Player;
extern CharaMakeMenu gOv014_Menu;
enum { LOOKS_FACE_SHIFT=5, LOOKS_CLOTHES_SHIFT=10, LOOKS_DISK_SHIFT=15, LOOKS_TITLE_SHIFT=25 };
enum { ROW_NAME,ROW_HAIR,ROW_FACE,ROW_OK };
enum { STEP_INIT,STEP_UPDATE,STEP_FINISH,STEP_END,STEP_KEYBOARD,STEP_INIT_AGAIN };
typedef int (*SceneStep)(void);
extern SceneStep gOv014_CharaMakeSteps[];
int Ov014_RunCharaMakeScene(void);
int Ov014_InitCharaMake(void);
int Ov014_UpdateCharaMake(void);
int Ov014_FinishCharaMake(void);
int func_ov005_021acfb0(void);
u32 Ov014_GetLooks(CharaMakePlayer *);
