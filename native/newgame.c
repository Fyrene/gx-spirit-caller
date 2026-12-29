#include "card_context.h"
#include "game/newgame.h"
#include <stddef.h>
#include <string.h>
#include <assert.h>
#include <stdlib.h>

CharacterAssets art;
static unsigned char *save_at(size_t offset) {
    return (unsigned char *)&data_02104f4c+offset;
}
char *GetSystemWork(void) { return (char *)save_at(12); }
void func_02018be8(void);
typedef struct {
    u32 n0,n1,n2;
    u16 a0[80],a1[15],a2[31];
} Out;
typedef struct { char pad[8]; u16 n0,data[42]; } Src;
#ifndef GX_PROTOTYPE
#define func_02006c0c starter_deck_file
#endif
Src *func_02006c0c(int id,int mode,int heap) {
    (void)id; (void)mode; (void)heap;
    return (Src *)art.deck;
}
void Memory_Free(void *file) { (void)file; }
int func_02011b9c(Out *,int);
// Host owner profile. Language 2 is French on European hardware.
void OS_GetOwnerInfo(void *out) {
    memset(out,0,0x50);
    *(unsigned char *)out=2;
#ifndef GX_PROTOTYPE
    // Optional ASCII firmware nickname, converted by the original 02007278.
    const char *name=getenv("GX_OWNER");
    if (name && strlen(name)<=10) {
        u16 text[11]={0};
        for (int i=0;name[i];i++) {
            if ((unsigned char)name[i]<32 || (unsigned char)name[i]>126) return;
            text[i]=name[i];
            text[10]++;
        }
        memcpy((char *)out+4,text,sizeof text);
    }
#endif
}
extern int func_02007e8c(void);
extern u16 func_02019034(void);
extern int func_0202adf8(int *);
extern char *func_0202c0c0(int);
extern const char gDefaultOwnerNameJapanese[],gDefaultOwnerName[];
#define gSave_PlayerTitleBits data_02104f4c.titles
#define gSave_OwnedCardCounts (save_at(0xc74))
#define gSave_CardMarks (save_at(0xf6c))
// Localised text and card data are resident for the session.
#define func_0202ae1c(language) ((void)0)
#define func_0202c070(language) ((void)0)
#define func_0202c1ac() ((void)0)
#define func_0202af40() ((void)0)
#include "build/save.inc"
_Static_assert(offsetof(EventData,index)==0x1aa6,"Event ring");
