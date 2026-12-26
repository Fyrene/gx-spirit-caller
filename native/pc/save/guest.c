#ifdef _WIN32
#define _CRT_RAND_S
#include <stdlib.h>
#else
#include <sys/random.h>
#endif
#include "game_save.h"
#include "game/scene2d.h"
#include <string.h>

/* Local-only guest identity, no network or access to console credentials.
 * The EUR DWC block follows the deck. DWCi_Acc_CreateTempLoginId receives
 * host entropy and a per-process placeholder for the console ID. */
typedef struct {
    uint32_t size, temporary[3], persistent[3], count, flags, game, reserved[5], crc;
} GuestRecord;
_Static_assert(sizeof(GuestRecord) == 64 && offsetof(GuestRecord, crc) == 60 &&
               offsetof(Save, cardCounts) - 16 - sizeof(GuestRecord) == 0xc24, "EUR guest block");
int pc_init_guest_record(void) {
    static uint64_t local_id;
    unsigned entropy[8];
#ifdef _WIN32
    for (unsigned i = 0; i < 8; ++i)
        if (rand_s(&entropy[i]))
            return 0;
#else
    if (getrandom(entropy, sizeof entropy, 0) != sizeof entropy)
        return 0;
#endif
    if (!local_id)
        local_id = (((uint64_t)entropy[0] << 32) | entropy[1]) & 0x7ffffffffffULL;
    for (unsigned i = 1; i < 8; ++i)
        entropy[i] ^= entropy[i-1];
    uint64_t result = entropy[7] * 0x5d588b656c078965ULL + 0x269ec3ULL;
    GuestRecord record = {.size = sizeof record, .game = 0x4159584a,
        .temporary = {(unsigned)(local_id >> 32) | (1u << 11), (unsigned)local_id, (unsigned)(result >> 32)}};
    record.crc = Save_GetChecksum((unsigned char *)&record, offsetof(GuestRecord, crc));
    memcpy((unsigned char *)&gSave + 0xc24, &record, sizeof record);
    return 1;
}
