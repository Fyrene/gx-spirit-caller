/* Isolated EUR command and storage contract. Each invocation is one process. */
#include "game/ov000_story.h"
#include "save/game_save.h"
#include "save/mail.h"
#include "story_scene.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern void Mail_Add(int, int);

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "backup line %d: %s\n", __LINE__, #x); return 1; } } while (0)
/* Compare the EUR halfwords directly, including unrelated high bits.
 * Cover every head/count pair and the empty entry guard. */
static int mail_ring(void) {
    PcMailbox initial=pc_mail;
    for (int i=0;i<80;i++)
        pc_mail.entries[i].kind=i%7 ? 1 : 0;
    for (int head=0;head<80;head++)
    for (int n=0;n<=80;n++) {
        pc_mail.next=head;
        pc_mail.count=n;
        CHECK(!Mail_Get(-1) && !Mail_Get(n));
        int pos=head;
        for (int age=0;age<n;age++) {
            if (!pos) pos=80;
            PcMailEntry *e=&pc_mail.entries[--pos];
            CHECK(Mail_Get(age)==(e->kind ? e : NULL));
        }
    }
    pc_mail.count=81;
    CHECK(!Mail_Get(0));
    pc_mail.count=80;
    for (int i=0;i<80;i++)
    for (int b=0;b<16;b++) {
        for (int j=0;j<80;j++)
            pc_mail.entries[j]=(PcMailEntry){1,2,3,6};
        pc_mail.entries[i]=(PcMailEntry){b>>3,0xfe,0x1234,0xfff0|(b&7)};
        PcMailbox expected=pc_mail;
        CHECK(Mail_HasUnread()==(b>=8 && !(b&2)));
        CHECK(Mail_TakeNew()==(b>=8 && !(b&4)));
        if (b>=8) expected.entries[i].flags|=4;
        CHECK(!memcmp(&expected,&pc_mail,sizeof expected) && !Mail_TakeNew());
        Mail_ClearDayMarks();
        if (b>=8) expected.entries[i].flags&=~1u;
        CHECK(!memcmp(&expected,&pc_mail,sizeof expected));
    }
    pc_mail=initial;
    return 0;
}

static int create_test(const char *file, const char *map, int damage) {
    unsigned char input[PC_MAP_ENTRY_SIZE];
    FILE *source = fopen(map, "rb");
    CHECK(source && fread(input, sizeof input, 1, source) == 1 && !fclose(source));
    CHECK(pc_read_map_entry(input, sizeof input));
    CHECK(pc_backup_create(file));
    CHECK(!pc_backup_write(PC_BACKUP_SIZE - 1, input, 2));
    CHECK(!Save_Write() && Save_CheckBackup() && !Save_Exists());
    CHECK(!Mail_Get(0) && !Mail_TakeNew() && !Mail_HasUnread());
    Mail_ResetOpen();
    pc_mail.count = 1;
    pc_mail.next = 0;
    pc_mail.entries[79] = (PcMailEntry){12, 0, 0, 0x8003};
    CHECK(pc_mail.open[0] & (1u << 9));
    Mail_Add(9, 0);
    CHECK(pc_mail.count == 2 && pc_mail.next == 1 && pc_mail.entries[0].flags == 1);
    CHECK(Mail_Get(0) == &pc_mail.entries[0] && Mail_Get(1) == &pc_mail.entries[79]);
    CHECK(!Mail_Get(-1) && !Mail_Get(2));
    CHECK(Mail_TakeNew() && !Mail_TakeNew() && Mail_HasUnread());
    Mail_ClearDayMarks();
    CHECK(Mail_Get(0)->flags == 4 && Mail_Get(1)->flags == 0x8006);
    char pending[] = "X";
    gOv000_Story_TextState.rest = pending;
    CHECK(!pc_story_command(16)(NULL) && !Save_Exists());
    gOv000_Story_TextState.rest = NULL;
    for (unsigned i = 1; i <= 5; ++i) {
        gSave.points = i;
        pc_quiz_history.questionsSeen[8] = (1u << 5) | i;
        pc_quiz_history.questionsSolved[0] = 1u << 31;
        pc_quiz_history.perfectQuizzes = i;
        pc_quiz_history.reserved = 0xa153;
        CHECK(pc_story_command(16)(NULL) && pc_story_command(18)(NULL) && Save_Exists());
        unsigned header[4], duplicate[4];
        unsigned addr = 0x20000 + ((i - 1) % 4) * 0x8000;
        CHECK(pc_backup_read(addr, header, 16) && pc_backup_read(addr + 0x4000, duplicate, 16));
        CHECK(!memcmp(header, duplicate, sizeof header) && header[0] == 0x59474454 &&
              header[1] == 1000000000u + i && header[2] > 4 && header[2] < PC_SAVE_BYTES);
        gSave.points = 0;
        CHECK(Save_Read() && gSave.points == i);
    }
    /* Only the newly created test device can be modified. */
    for (int i = 0; i < damage; ++i) {
        unsigned addr = 0x20000 + (i ^ 1) * 0x4000 + 20;
        unsigned char byte;
        CHECK(pc_backup_read(addr, &byte, 1));
        byte ^= 1;
        CHECK(pc_backup_write(addr, &byte, 1));
    }
    CHECK(pc_backup_flush() && pc_backup_close() && !Save_Exists());
    CHECK(!pc_backup_create(file));
    return 0;
}

/* This uses an independent snapshot taken while the DS was writing.
 * Re-encode the loaded state without advancing its scene or sequence. */
extern unsigned Compression_PackLz(unsigned char *, unsigned, unsigned char *);
static int check_oracle(const char *device, const char *image) {
    unsigned char expected[PC_SAVE_BYTES], actual[PC_SAVE_BYTES];
    _Alignas(4) unsigned char packed[PC_SAVE_BYTES];
    FILE *f = fopen(image, "rb");
    CHECK(f && fread(expected, sizeof expected, 1, f) && fgetc(f) == EOF && !fclose(f));
    CHECK(pc_backup_open_readonly(device) && Save_CheckBackup() && Save_Exists());
    CHECK(Save_Read() && !Save_Write());
    pc_save_snapshot(actual);
    CHECK(!memcmp(expected, actual, sizeof actual));
    unsigned size = Compression_PackLz(actual, sizeof actual, packed);
    CHECK(size && size < sizeof packed);
    unsigned crc = Save_GetChecksum(packed, size);
    for (unsigned copy = 0; copy < 2; copy++) {
        unsigned header[4], base = 0x20000 + copy * 0x4000;
        CHECK(pc_backup_read(base, header, sizeof header));
        CHECK(header[0] == 0x59474454 && header[1] == 1000000001u);
        CHECK(header[2] == size && header[3] == crc);
        CHECK(pc_backup_read(base + sizeof header, expected, size));
        CHECK(!memcmp(expected, packed, size));
    }
    CHECK(pc_backup_close());
    printf("EUR captured write: %u bytes, two matching payloads of %u bytes CRC %08x\n",
           (unsigned)sizeof actual, size, crc);
    return 0;
}

int main(int argc, char **argv) {
    CHECK(!mail_ring());
    unsigned char check[] = "123456789";
    CHECK(Save_GetChecksum(check, 9) == 0xcbf43926u);
    CHECK(argc == 4 || argc == 5);
    if (!strcmp(argv[1], "oracle") && argc == 4)
        return check_oracle(argv[2], argv[3]);
    int damage = atoi(argv[3]);
    CHECK(damage == 0 || damage == 1 || damage == 2 || damage == 8);
    if (!strcmp(argv[1], "create") && argc == 5)
        return create_test(argv[2], argv[4], damage);
    CHECK(!strcmp(argv[1], "read") && argc == 4);
    CHECK(pc_backup_open_readonly(argv[2]) && !pc_backup_write(0, check, 1));
    if (damage == 8) {
        CHECK(!Save_CheckBackup() && !Save_Exists() && !Save_Read() && !Save_Write());
    } else {
        CHECK(Save_CheckBackup() && Save_Exists() && Save_Read() && !Save_Write());
        CHECK(gSave.points == (damage == 2 ? 4u : 5u));
        CHECK(pc_quiz_history.questionsSeen[8] == ((1u << 5) | gSave.points));
        CHECK(pc_quiz_history.questionsSolved[0] == (1u << 31));
        CHECK(pc_quiz_history.perfectQuizzes == gSave.points && pc_quiz_history.reserved == 0xa153);
        CHECK(pc_mail.open[0] == (0x0e7fff7e & ~(1u << 9)));
        Mail_Add(9, 31);
        CHECK(pc_mail.count == 2 && pc_mail.next == 1);
        CHECK(Mail_Get(0) && Mail_Get(0)->kind == 9 && Mail_Get(0)->flags == 4);
        CHECK(Mail_Get(1) && Mail_Get(1)->kind == 12 && Mail_Get(1)->flags == 0x8006);
        CHECK(!Mail_TakeNew() && Mail_HasUnread());
        Mail_Get(0)->flags |= 2;
        CHECK(!Mail_HasUnread());
        CHECK(Scene_ResumeSaved() && pc_scene_mode() == 3);
        CHECK(gSharedState.result == 1 && gSharedState.choice == 2);
    }
    CHECK(pc_backup_close());
    printf("EUR backup damage %d, restored points %u\n", damage, gSave.points);
    return 0;
}
