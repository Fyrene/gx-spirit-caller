/* Local single-player EUR block path. The file device replaces CARD locks
 * and asynchronous transfers. All on-disk fields retain their DS widths. */
#include "game_save.h"
#include "story_scene.h"
#include "mail.h"
#include "game/scene2d.h"
#include <stdint.h>
#include <string.h>
#include <stdio.h>

extern void MATHi_CRC32InitTableRev(unsigned *, unsigned);
extern void MATHi_CRC32UpdateRev(unsigned *, unsigned *, unsigned char *, unsigned);
extern unsigned Compression_PackLz(unsigned char *, unsigned, unsigned char *);
extern int host_lz8(const uint8_t *, size_t, uint8_t *, size_t);
extern char gSaveHeaderMagic[12];

typedef struct { uint32_t magic, sequence, size, crc; } Block;
typedef struct { char name[8]; uint16_t version, pad; } Header;
typedef struct {
    u8 scene[offsetof(Save, mail)];
    PcMailbox mail;
    PcQuizHistory quiz;
} Image;
_Static_assert(sizeof(Block) == 16 && sizeof(Header) == 12, "EUR backup headers");
_Static_assert(sizeof(Save) == PC_SAVE_BYTES && sizeof(Image) == PC_SAVE_BYTES, "EUR save extent");
_Static_assert(sizeof(PcMailEntry) == 6 && offsetof(Image, mail) == 0x18c4 &&
               offsetof(Image, mail.count) == 0x1aa4 && offsetof(Image, mail.next) == 0x1aa6 &&
               offsetof(Image, mail.open) == 0x1aa8 && sizeof(PcMailbox) == 500,
               "EUR mail ring");
_Static_assert(offsetof(Save, cardCounts) - 16 == 0xc64, "recipe bitmap");
_Static_assert(offsetof(Image, quiz.questionsSeen) == 0x1ab8 &&
               offsetof(Image, quiz.questionsSolved) == 0x1ae0 &&
               offsetof(Image, quiz.perfectQuizzes) == 0x1b08, "EUR quiz history");
PcQuizHistory pc_quiz_history;
static int slot = -1;
static unsigned sequence = 1000000000u; /* gPuzzleTreeFile.saveCount */
static int checked;
void pc_save_detach(void) {
    slot = -1;
    checked = 0;
    sequence = 1000000000u;
}
enum { MAGIC = 0x59474454, SLOTS = 8 };
static unsigned address(unsigned n) { return 0x20000 + (n << 14); }

unsigned Save_GetChecksum(unsigned char *data, unsigned length) {
    unsigned table[256], crc = ~0u;
    MATHi_CRC32InitTableRev(table, 0xedb88320u);
    MATHi_CRC32UpdateRev(table, &crc, data, length);
    return ~crc;
}

/* Return -1 on I/O failure, zero on a malformed copy. Never decompress
 * unchecked input into the live scene or clear a damaged file. */
static int payload(unsigned n, const Block *h, Image *image) {
    unsigned char bytes[PC_SAVE_BYTES];
    if (h->magic != MAGIC || h->size < 4 || h->size > sizeof bytes)
        return 0;
    if (!pc_backup_read(address(n) + sizeof *h, bytes, h->size))
        return -1;
    if (Save_GetChecksum(bytes, h->size) != h->crc)
        return 0;
    if (h->size == sizeof bytes) {
        memcpy(image, bytes, sizeof *image);
        return 1;
    }
    return host_lz8(bytes, h->size, (unsigned char *)image, sizeof *image);
}

/* Save_CheckBackup. Only a fresh exclusive device can be formatted.
 * The EUR destructive recovery branch is deliberately unavailable. */
int Save_CheckBackup(void) {
    Header header;
    slot = -1;
    checked = 0;
    if (!pc_backup_read(0, &header, sizeof header))
        return 0;
    if (memcmp(header.name, gSaveHeaderMagic, 8) || (header.version & 0xf0) != 0x20) {
        for (size_t i = 0; i < sizeof header; ++i)
            if (((unsigned char *)&header)[i] != 0xff)
                return 0;
        memcpy(header.name, gSaveHeaderMagic, 8);
        header.version = 0x20;
        Block zero = {0};
        if (!pc_backup_write(0, &header, sizeof header))
            return 0;
        for (unsigned i = 0; i < SLOTS; ++i)
            if (!pc_backup_write(address(i), &zero, sizeof zero))
                return 0;
        checked = pc_backup_flush();
        return checked;
    }
    unsigned newest = 0;
    int valid = 0;
    for (unsigned i = 0; i < SLOTS; ++i) {
        Block h;
        if (!pc_backup_read(address(i), &h, sizeof h))
            return 0;
        if (h.magic != MAGIC)
            continue;
        if (!valid) {
            Image scratch;
            valid = payload(i, &h, &scratch);
            if (valid < 0)
                return 0;
        }
        if (newest <= h.sequence) {
            newest = h.sequence;
            slot = (int)i;
        }
    }
    if (!valid && slot >= 0) {
        slot = -1;
        return 0;
    }
    checked = 1;
    return 1;
}
int Save_Exists(void) { return checked && slot >= 0; }

void pc_restore_snapshot(const unsigned char bytes[PC_SAVE_BYTES]) {
    memcpy(&gSave, bytes, sizeof gSave);
    memcpy(&pc_mail, bytes + offsetof(Image, mail), sizeof pc_mail);
    memcpy(&pc_quiz_history, bytes + offsetof(Image, quiz), sizeof pc_quiz_history);
}

/* Capture the persistent fields independently of the current file device. */
void pc_save_snapshot(unsigned char bytes[PC_SAVE_BYTES]) {
    memcpy(bytes, &gSave, sizeof gSave);
    memcpy(bytes + offsetof(Image, mail), &pc_mail, sizeof pc_mail);
    memcpy(bytes + offsetof(Image, quiz), &pc_quiz_history, sizeof pc_quiz_history);
}

/* Save_Write saves the current callback without pushing it. Two successive
 * sectors carry the same sequence, even across the end of the ring. */
int Save_Write(void) {
    if (!checked || !pc_backup_writable())
        return 0;
    Scene_RecordCurrent();
    unsigned char image[PC_SAVE_BYTES];
    pc_save_snapshot(image);
    _Alignas(4) unsigned char packed[PC_SAVE_BYTES];
    unsigned char *data = packed;
    Block h = {MAGIC, ++sequence, 0, 0};
    h.size = Compression_PackLz(image, sizeof image, packed);
    if (!h.size) {
        h.size = sizeof image;
        data = image;
    }
    h.crc = Save_GetChecksum(data, h.size);
    for (int copy = 0; copy < 2; ++copy) {
        slot = (slot + 1) % SLOTS;
        unsigned base = address(slot);
        if (!pc_backup_write(base, &h, sizeof h) ||
            !pc_backup_write(base + sizeof h, data, h.size) || !pc_backup_flush())
            return 0;
    }
    return 1;
}

/* Save_WriteRecipe and Save_EraseRecipe. Only an exclusive, already
 * checked device can accept the original header and payload writes. */
int pc_write_recipe(unsigned slot, const unsigned char *record) {
    if (!checked || !pc_backup_writable() || slot >= 50)
        return 0;
    unsigned base = 0x10000 + (slot << 9);
    if (!record || !record[1]) {
        uint32_t zero = 0;
        return pc_backup_write(base, &zero, sizeof zero) && pc_backup_flush();
    }
    unsigned char bytes[0x124];
    memcpy(bytes, record, sizeof bytes);
    uint32_t hdr[] = {0x59475243, Save_GetChecksum(bytes, sizeof bytes)};
    return pc_backup_write(base, hdr, sizeof hdr) &&
           pc_backup_write(base+sizeof hdr, bytes, sizeof bytes) && pc_backup_flush();
}

/* Save_ReadRecipe. Invalidate a corrupt tag only on a writable copy. */
int pc_read_recipe(unsigned slot, unsigned char record[0x124]) {
    uint32_t hdr[2], counts[3];
    if (slot >= 50 || !record)
        return -1;
    unsigned base = 0x10000 + (slot << 9);
    if (!pc_backup_read(base, hdr, sizeof hdr))
        return -1;
    if (hdr[0] != 0x59475243)
        return 0;
    if (!pc_backup_read(base + sizeof hdr, record, 0x124))
        return -1;
    memcpy(counts, record + 28, sizeof counts);
    if (record[1] && counts[0] <= 80 && counts[2] <= 30 && counts[1] <= 15 &&
        Save_GetChecksum(record, 0x124) == hdr[1])
        return 1;
    return pc_backup_writable() && !pc_write_recipe(slot, NULL) ? -1 : 0;
}

static int find_recipes(Image *image) {
    uint32_t found[2] = {0};
    for (unsigned i = 0; i < 50; ++i) {
        unsigned char record[0x124];
        int result = pc_read_recipe(i, record);
        if (result < 0)
            return 0;
        if (result)
            found[i / 32] |= 1u << (i % 32);
    }
    memcpy((unsigned char *)image + 0xc64, found, sizeof found);
    return 1;
}

int Save_Read(void) {
    if (!Save_Exists())
        return 0;
    for (int i = 0; i < SLOTS; ++i) {
        unsigned n = (slot - i + SLOTS) % SLOTS;
        Block h;
        Image image;
        if (!pc_backup_read(address(n), &h, sizeof h))
            return 0;
        int valid = payload(n, &h, &image);
        if (valid < 0)
            return 0;
        if (!valid)
            continue;
        if (!find_recipes(&image))
            return 0;
        pc_restore_snapshot((const unsigned char *)&image);
        sequence = h.sequence;
        slot = (int)n;
        return 1;
    }
    return 0;
}

/* EUR Save_DeleteAll. The host can only write the disposable device
 * created exclusively in this process. Never promote a read-only mount. */
extern int pc_init_guest_record(void);
int Save_DeleteAll(void) {
    if (!checked || !pc_backup_writable()) {
        fputs("New game requires an exclusive test backup\n", stderr);
        return 0;
    }
    if (!Save_ResetData() || !pc_init_guest_record())
        return 0;
    if (Save_Exists()) {
        const Block blank = {0};
        const uint32_t zero = 0;
        for (unsigned i = 0; i < SLOTS; ++i)
            if (!pc_backup_write(address(i), &blank, sizeof blank))
                return 0;
        if (!pc_backup_write(0x8000, &zero, sizeof zero))
            return 0;
        for (unsigned i = 0; i < 50; ++i)
            if (!pc_backup_write(0x10000 + (i << 9), &zero, sizeof zero))
                return 0;
        if (!pc_backup_flush())
            return 0;
    }
    slot = -1;
    return 1;
}
