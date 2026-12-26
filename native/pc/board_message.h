#ifndef GX_PC_BOARD_MESSAGE_H
#define GX_PC_BOARD_MESSAGE_H
#include <stdint.h>

typedef struct { uint16_t side:1, slot:5, index:8, rest:2; } BoardCard;
typedef struct {
    void *scripts[2];
    unsigned char prefix[0x924-8];
    char activation_path[40], frame_path[40];
    unsigned char before_move[0xa8c-0x974];
    char primary_path[40], secondary_path[40];
    unsigned char before_mode[0xc54-0xadc];
    int mode, value, card_id, step, timer;
    BoardCard selected, source, destination;
    unsigned char reserved[6];
    BoardCard active[2], previous[2];
    int reserved2;
    int position[3], from[3], to[3];
    unsigned char motion[0xcc8-0xca4];
    int cooldown, reserved3[2];
    int duration;
    unsigned char state[0xcf0-0xcd8];
    int off_board, reserved4;
    int overlap, unknown, offsets[3], variant;
    unsigned char animation[0xd30-0xd10];
    int special, unused[2], waiting;
    unsigned char tail[0xd50-0xd40];
    void *effects[2];
    int effect_index;
    unsigned char end[0xd74-0xd5c];
} BoardMessage;
typedef void (*CloseBoardEffect)(void *);
void pc_set_message(BoardMessage *msg, int mode, int value, const BoardCard cursor[2],
                    CloseBoardEffect close_effect);
typedef struct { void *script; int id; } BoardEffect;
void pc_collect_effects(BoardEffect slots[16]);
typedef int (*BoardSound)(int id, int channel, int volume, int flags);
int pc_place_message(BoardMessage *msg, BoardSound sound);
int pc_activation_message(BoardMessage *msg, BoardSound sound);
extern BoardMessage data_ov002_022d1b7c;
int pc_board_request(BoardMessage *,int,int,CloseBoardEffect);
void pc_close_board_effect(void *);
int func_ov002_022b809c(BoardMessage *,int,int);
int func_ov002_022b8424(BoardMessage *,int);
int func_ov002_022b8430(BoardMessage *,BoardCard,BoardCard);
#endif
