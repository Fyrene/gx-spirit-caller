#include "duel_video.h"
#include "card_assets.h"
#include "object_draw.h"
#include "resources.h"
#include <limits.h>
#include <stdlib.h>
#include <string.h>
extern struct M43 gScriptCameraMatrix;
extern DuelCardTables duelCardWork;
extern void *duelPictureIndex;

/* Host pointers cannot occupy the consecutive 60- and 4-byte EUR slots. */
void pc_bind_duel_tables(int language) {
    CardData_SetWork(&duelCardWork);
    CardData_Load(language);
    MonsterPicture_SetWork(&duelPictureIndex);
    MonsterPicture_LoadIndex();
}
void pc_release_duel_tables(void) {
    MonsterPicture_FreeIndex();
    CardData_Free();
}

void Object3d_Init(int count) {
    PcObject3dState *s = &gObject3dState;
    if (s->objects || count <= 0 || (size_t)count > INT_MAX / sizeof(Context))
        abort();
    s->count = count;
    int bytes = count * sizeof(Context);
    s->objects = Memory_AllocForGroup(bytes, _Alignof(Context), 0);
    memset(s->objects, 0, bytes);
    gScriptCameraMatrix = (struct M43){0};
    gObject3dFade = (FadeState){0};
    s->first = 0;
    s->limit = 64;
    s->field = 0;
    s->flags = s->reserved = 0;
}
void Object3d_Finish(void) {
    if (gObject3dState.objects) {
        Memory_FreeBlock(gObject3dState.objects);
        gObject3dState.objects = NULL;
    }
}
