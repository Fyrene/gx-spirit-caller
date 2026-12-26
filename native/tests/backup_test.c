/* Isolated EUR command and storage contract. Each invocation is one process. */
#include "game/ov000_story.h"
#include "save/game_save.h"
#include "story_scene.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "backup line %d: %s\n", __LINE__, #x); return 1; } } while (0)
static int create_test(const char *file, const char *map, int damage) {
    unsigned char input[PC_MAP_ENTRY_SIZE];
    FILE *source = fopen(map, "rb");
    CHECK(source && fread(input, sizeof input, 1, source) == 1 && !fclose(source));
    CHECK(pc_read_map_entry(input, sizeof input));
    CHECK(pc_backup_create(file));
    CHECK(!pc_backup_write(PC_BACKUP_SIZE - 1, input, 2));
    CHECK(!Save_Write() && Save_CheckBackup() && !Save_Exists());
    char pending[] = "X";
    data_ov000_021c7770.rest = pending;
    CHECK(!pc_story_command(16)(NULL) && !Save_Exists());
    data_ov000_021c7770.rest = NULL;
    for (unsigned i = 1; i <= 5; ++i) {
        gSave.points = i;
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

int main(int argc, char **argv) {
    unsigned char check[] = "123456789";
    CHECK(Save_GetChecksum(check, 9) == 0xcbf43926u);
    CHECK(argc == 4 || argc == 5);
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
        CHECK(Scene_ResumeSaved() && pc_scene_mode() == 3);
        CHECK(gSharedState.result == 1 && gSharedState.choice == 2);
    }
    CHECK(pc_backup_close());
    printf("EUR backup damage %d, restored points %u\n", damage, gSave.points);
    return 0;
}
