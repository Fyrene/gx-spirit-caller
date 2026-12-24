#pragma once
#include <stdint.h>
#include "nitro/types.h"
typedef uint16_t u16;
typedef uint32_t u32;
#include "build/shared.h"
typedef SharedState Scene;
extern Scene data_021040ac;
typedef int (*Ov018Step)(void);
extern Ov018Step gOv018_TitleSteps[];
int Ov018_RunTitleScene(void);
int Ov018_InitTitle(void);
int Ov018_LoadTitleBackgrounds(void);
int Ov018_FadeInTitle(void);
int Ov018_RunTitle(void);
int Ov018_FadeOutTitle(void);
int Ov018_FinishTitle(void);
void Ov018_Rgb555ToHsv(int, int *, int *, int *);
u16 Ov018_HsvToRgb555(int, int, int);
void Ov018_DarkenColours(u16 *, u16 *, u32);
void Ov018_BrightenColours(u16 *, u16 *, u32);
enum { LANGUAGES = 6 };
extern const u16 gOv018_ContinueWidths[], gOv018_SelectedContinueWidths[];
extern const u16 gOv018_NewGameWidths[], gOv018_SelectedNewGameWidths[];
