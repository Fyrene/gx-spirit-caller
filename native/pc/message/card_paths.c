/* EUR 022b88c4. The owner supplies its own timer on both host ABIs. */
#include "views.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern int gOv002_MiniMonsterFrameOrder3[], gOv002_MelchidFrameSequence[], gOv002_MiniMonsterDefaultFrames[];
extern char gOv002_MiniMonsterFixedAttackSuffix[];
extern char gOv002_MiniMonsterOpposingAttackSuffix[];
extern char gOv002_MiniMonsterOpposingAttackFormat[];
extern char gOv002_MiniMonsterFirstFrameSuffix[];
extern char gOv002_MiniMonsterOwnAttackCycleSuffix[];
extern char gOv002_MiniMonsterOwnAttackFormat[];
extern char gOv002_MiniMonsterDefenceSuffix[];
extern char gOv002_MiniMonsterOpposingDefenceSuffix[];
extern char gOv002_MiniMonsterOpposingDefenceFormat[];
extern char gOv002_MiniMonsterOwnDefenceAlt[];
extern char gOv002_MiniMonsterOwnDefenceFormat[];
extern char gOv002_MiniMonsterPathFormat[];
int Ov002_MakeMiniMonsterPath(BoardMessage *ctx, int id, int active, int side, char *out, int arg6, int slotOrForced)
{
    char buf[8];
    const BoardAnimation *entry;
    int result = -1;
    int count;
    int frame;
    entry = Ov002_GetMiniMonsterInfo(id, 1, arg6, slotOrForced);
    /* Once the lookup is complete the slot argument holds the override flag. */
    if (active == 0 && (entry->flags & 1)) slotOrForced = 1;
    else slotOrForced = 0;
    if (active != 0 || slotOrForced != 0) {
        if (side != 0) {
            int flags = entry->flags;
            if (flags & 4) {
                if (ctx->tick % 40 == 0) {
                    snprintf(buf, sizeof buf, "%s", gOv002_MiniMonsterFixedAttackSuffix);
                    result = 256;
                }
            } else if (flags & 16) {
                if (ctx->tick % 40 == 0) {
                    snprintf(buf, sizeof buf, "%s", gOv002_MiniMonsterOpposingAttackSuffix);
                    result = ctx->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->a;
                if (count == 3) {
                    frame = -1;
                    switch (id) {
                    case 0x12ac:
                        if (ctx->tick % 30 == 0) frame = gOv002_MiniMonsterFrameOrder3[ctx->tick / 30 % 3];
                        break;
                    case 0x161c:
                        if (ctx->tick % 10 == 0) frame = gOv002_MiniMonsterFrameOrder3[ctx->tick / 10 % 3];
                        break;
                    case 0x179c: case 0x18f1: case 0x18f4:
                        if (ctx->tick % 20 == 0) frame = gOv002_MiniMonsterFrameOrder3[ctx->tick / 20 % 3];
                        break;
                    case 0x13e7:
                        if (ctx->tick % 20 == 0) frame = gOv002_MelchidFrameSequence[ctx->tick / 20 % 4];
                        break;
                    default:
                        if (ctx->tick % 20 == 0) frame = gOv002_MiniMonsterDefaultFrames[ctx->tick / 20 % 4];
                        break;
                    }
                    if (frame >= 0) {
                        if (slotOrForced != 0 && (flags & 2)) frame = 0;
                        sprintf(buf, gOv002_MiniMonsterOpposingAttackFormat, frame + 1);
                        if (frame == 0 && (entry->flags & 2)) strcat(buf, gOv002_MiniMonsterFirstFrameSuffix);
                        result = 0;
                    }
                } else if (ctx->tick % 40 == 0) {
                    frame = ctx->tick / 40 % count;
                    if (slotOrForced != 0 && (flags & 2)) frame = 0;
                    sprintf(buf, gOv002_MiniMonsterOpposingAttackFormat, count == 1 ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & 2)) strcat(buf, gOv002_MiniMonsterFirstFrameSuffix);
                    result = 0;
                }
            }
        } else {
            int flags = entry->flags;
            if (flags & 4) {
                if (ctx->tick % 40 == 0) {
                    snprintf(buf, sizeof buf, "%s", gOv002_MiniMonsterFixedAttackSuffix);
                    result = 257;
                }
            } else if (flags & 32) {
                if (ctx->tick % 40 == 0) {
                    snprintf(buf, sizeof buf, "%s", gOv002_MiniMonsterOwnAttackCycleSuffix);
                    result = ctx->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->b;
                if (count == 3) {
                    frame = -1;
                    switch (id) {
                    case 0x12ac:
                        if (ctx->tick % 30 == 0) frame = gOv002_MiniMonsterFrameOrder3[ctx->tick / 30 % 3];
                        break;
                    case 0x161c:
                        if (ctx->tick % 10 == 0) frame = gOv002_MiniMonsterFrameOrder3[ctx->tick / 10 % 3];
                        break;
                    case 0x179c: case 0x18f1: case 0x18f4:
                        if (ctx->tick % 20 == 0) frame = gOv002_MiniMonsterFrameOrder3[ctx->tick / 20 % 3];
                        break;
                    case 0x13e7:
                        if (ctx->tick % 20 == 0) frame = gOv002_MelchidFrameSequence[ctx->tick / 20 % 4];
                        break;
                    default:
                        if (ctx->tick % 20 == 0) frame = gOv002_MiniMonsterDefaultFrames[ctx->tick / 20 % 4];
                        break;
                    }
                    if (frame >= 0) {
                        if (slotOrForced != 0 && (flags & 2)) frame = 0;
                        sprintf(buf, gOv002_MiniMonsterOwnAttackFormat, frame + 1);
                        if (frame == 0 && (entry->flags & 2)) strcat(buf, gOv002_MiniMonsterFirstFrameSuffix);
                        result = 0;
                    }
                } else if (ctx->tick % 40 == 0) {
                    frame = ctx->tick / 40 % count;
                    if (slotOrForced != 0 && (flags & 2)) frame = 0;
                    sprintf(buf, gOv002_MiniMonsterOwnAttackFormat, count == 1 ? frame : frame + 1);
                    if (frame == 0 && (entry->flags & 2)) strcat(buf, gOv002_MiniMonsterFirstFrameSuffix);
                    result = 0;
                }
            }
        }
    } else {
        if (side != 0) {
            if (entry->flags & 8) {
                if (ctx->tick % 40 == 0) {
                    snprintf(buf, sizeof buf, "%s", gOv002_MiniMonsterDefenceSuffix);
                    result = 256;
                }
            } else if (entry->flags & 64) {
                if (ctx->tick % 40 == 0) {
                    snprintf(buf, sizeof buf, "%s", gOv002_MiniMonsterOpposingDefenceSuffix);
                    result = ctx->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->c;
                if (count == 3) {
                    if (ctx->tick % 20 == 0) {
                        sprintf(buf, gOv002_MiniMonsterOpposingDefenceFormat, gOv002_MiniMonsterDefaultFrames[ctx->tick / 20 % 4] + 1);
                        result = 0;
                    }
                } else if (ctx->tick % 40 == 0) {
                    frame = ctx->tick / 40 % count;
                    sprintf(buf, gOv002_MiniMonsterOpposingDefenceFormat, count == 1 ? frame : frame + 1);
                    result = 0;
                }
            }
        } else {
            if (entry->flags & 8) {
                if (ctx->tick % 40 == 0) {
                    snprintf(buf, sizeof buf, "%s", gOv002_MiniMonsterDefenceSuffix);
                    result = 257;
                }
            } else if (entry->flags & 128) {
                if (ctx->tick % 40 == 0) {
                    snprintf(buf, sizeof buf, "%s", gOv002_MiniMonsterOwnDefenceAlt);
                    result = ctx->tick / 40 % 2 + 256;
                }
            } else {
                count = entry->d;
                if (count == 3) {
                    if (ctx->tick % 20 == 0) {
                        sprintf(buf, gOv002_MiniMonsterOwnDefenceFormat, gOv002_MiniMonsterDefaultFrames[ctx->tick / 20 % 4] + 1);
                        result = 0;
                    }
                } else if (ctx->tick % 40 == 0) {
                    frame = ctx->tick / 40 % count;
                    sprintf(buf, gOv002_MiniMonsterOwnDefenceFormat, count == 1 ? frame : frame + 1);
                    result = 0;
                }
            }
        }
    }
    if (result >= 0 && (unsigned)snprintf(out, 32, gOv002_MiniMonsterPathFormat, entry->id, buf) >= 32)
        abort();
    return result;
}
