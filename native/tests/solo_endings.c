/* Exercise the compiled EUR handlers on defined positions, without running a match. */
#include "game/ov002_command.h"
#include "game/ov002_effect.h"
#include "game/ov002_end_phase.h"
#include "game/ov002_rewards.h"
#include "game/card_ids.h"
#include "card.h"
#include "card_storage.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>

extern int Ov002_ResolveFinalCountdown(Ov002Effect *);
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "line %d, side %d: %s\n", __LINE__, side, #x); return 1; } } while (0)

static void reset_position(void) {
    memset(&gOv002_Duel, 0, sizeof gOv002_Duel);
    memset(&COMMAND_QUEUE, 0, sizeof COMMAND_QUEUE);
    gOv002_Duel.players[0].lifePoints = gOv002_Duel.players[1].lifePoints = 6000;
    gOv002_Duel.timeUpTurn = 0xffff;
}

int main(int argc, char **argv) {
    if (argc != 2 || !card_open_eur(argv[1])) return 2;
    DuelCardTables cards = {0};
    pc_bind_card_tables(&cards);
    gSave.language = 3;
    CardData_Load(gSave.language);
    if (!cards.properties || !cards.indices) return 3;
    for (int side = 0; side < 2; side++) {
        reset_position();
        Ov002Effect effect = {.id = FINAL_COUNTDOWN, .player = side};
        gOv002_Duel.turnCount = 3;
        gOv002_Duel.turnPlayer = side;
        unsigned bit = side ? DUEL_CMD_PLAYER_BIT : 0;
        CHECK(Ov002_ResolveFinalCountdown(&effect) == 0);
        CHECK(COMMAND_QUEUE.count == 1);
        COMMAND = COMMAND_QUEUE.entries[0];
        CHECK(COMMAND.p == (bit | DUEL_CMD_ADD_SLOT_EFFECT));
        CHECK(COMMAND.a == 0x50b && COMMAND.b == FINAL_COUNTDOWN && COMMAND.c == 3);
        COMMAND_QUEUE.count = 0;
        Ov002_CommandAddSlotEffect();
        gOv002_Duel.turnCount += 2;
        CHECK(Ov002_ResolveFinalCountdown(&effect) == 0 && COMMAND_QUEUE.count == 0);
        for (int elapsed = 19; elapsed <= 20; elapsed++) {
            gOv002_Duel.turnCount = 3 + elapsed - 1;
            gOv002_Duel.turnPlayer = side ^ ((elapsed - 1) & 1);
            CHECK(Ov002_EndPhaseFinalCountdown(gOv002_Duel.turnPlayer) == 1);
            CHECK(COMMAND_QUEUE.count == (elapsed == 19 ? 1u : 2u));
            Ov002Command c = COMMAND_QUEUE.entries[0];
            CHECK(c.p == (bit | DUEL_CMD_UPDATE_COUNTER));
            CHECK(c.a == FINAL_COUNTDOWN && c.b == 1 && c.c == elapsed);
            CHECK(Ov002_EvaluatePlayerWinResult(side) == 0);
            if (elapsed == 20) {
                COMMAND = COMMAND_QUEUE.entries[1];
                CHECK(COMMAND.p == (bit | DUEL_CMD_ADD_SLOT_EFFECT));
                CHECK(COMMAND.a == 0x10b && COMMAND.b == FINAL_COUNTDOWN && COMMAND.c == 1);
                Ov002_CommandAddSlotEffect();
                CHECK(Ov002_EvaluatePlayerWinResult(side) == 7);
                CHECK(Ov002_EvaluatePlayerWinResult(1-side) == 0);
            }
            COMMAND_QUEUE.count = 0;
        }
        reset_position();
        const int cards[] = {DESTINY_BOARD, SPIRIT_MESSAGE_I, SPIRIT_MESSAGE_N,
                             SPIRIT_MESSAGE_A, SPIRIT_MESSAGE_L};
        Ov002Slot *row = &gOv002_Duel.players[side].slots[5];
        for (int i = 0; i < 5; i++) {
            row[i].card.id = cards[i];
            row[i].faceUp = 1;
        }
        CHECK(Ov002_EvaluatePlayerWinResult(side) == 4);
        for (int i = 0; i < 5; i++) {
            row[i].card.id = 0;
            row[i].faceUp = 0;
            CHECK(Ov002_EvaluatePlayerWinResult(side) == 0);
            row[i].card.id = cards[i];
            row[i].faceUp = 1;
        }
    }
    puts("Both sides: Final Countdown repeat, turns 19/20 and Destiny Board complete/each missing");
    return 0;
}
