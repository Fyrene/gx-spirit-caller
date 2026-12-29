#ifndef GX_PC_BOARD_MESSAGE_H
#define GX_PC_BOARD_MESSAGE_H
#include <stdint.h>

int pc_board_music(void);
void pc_set_board_music(int);
typedef struct { uint16_t side:1, slot:5, index:8, rest:2; } BoardCard;
typedef struct { char name[32]; int id, value; } BoardPath;
enum { BOARD_ACTIVATION=58, BOARD_FRAME=59, BOARD_PRIMARY=67, BOARD_SECONDARY=68 };
typedef struct {
    void *scripts[2];
    int reservedHandles[2], tick;
    BoardPath paths[69];
    char slots[10][32];
    int ids[2][3];
    int first, second, index, pending, stage, enabled, flag, other;
    int mode, value, card_id, step, timer;
    BoardCard selected, source, destination;
    BoardCard priorChoice;
    union { uint16_t focus; BoardCard detail; };
    BoardCard cursor;
    BoardCard active[2], previous[2];
    int reserved2;
    int position[3], from[3], to[3];
    int motion[3];
    int recentCards[5], nextCard;
    int cooldown, reserved3[2];
    int duration;
    int reservedState, pulse, pulseTarget, effectKind, effectSide, effectVisible;
    int off_board, reserved4;
    int overlap, rotatingList, offsets[3], variant;
    int reserved10, modelId, showingPopup, startPopup, hasPopup;
    int showingModel, startModel, followCard;
    int special, unused[2], waiting;
    int answered, tracking, hit[2];
    void *effects[2];
    int effect_index;
    int attackEffect[2], strength[2], attackSound[2];
    /* Native handles replace the two EUR integers preceding the path tick. */
    void *cutIn, *supports;
} BoardMessage;
typedef void (*CloseBoardEffect)(void *);
void Ov002_InitDuelEffects(BoardMessage *);
void pc_set_message(BoardMessage *msg, int mode, int value, const BoardCard cursor[2],
                    CloseBoardEffect close_effect);
typedef struct { void *script; int id; } BoardEffect;
void pc_collect_effects(BoardEffect slots[16]);
typedef int (*BoardSound)(int id, int channel, int volume, int flags);
int pc_place_message(BoardMessage *msg, BoardSound sound);
int pc_activation_message(BoardMessage *msg, BoardSound sound);
extern BoardMessage gOv002_DuelEffects;
void pc_reset_board_effects(void);
int pc_board_request(BoardMessage *,int,int,CloseBoardEffect);
void pc_close_board_effect(void *);
int Ov002_StartDuelEffect(BoardMessage *,int,int);
int Ov002_SetDuelEffectCard(BoardMessage *,int);
int Ov002_SetDuelEffectLocations(BoardMessage *,BoardCard,BoardCard);
#endif
