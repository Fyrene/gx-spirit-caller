#include "script_sprite.h"
#include "sprite_list.h"
#include "sprite_image.inc"
#include "sprite_palette.inc"
#include "cell_player.inc"
#include "sprite_update.inc"
static int check_sprite_commands_pool(void) {
    CHECK(!check_single_sprite());
    CHECK(!check_sprite_palette());
    CHECK(!check_cells());
    CHECK(!check_sprite_update());
    extern int Script_InitShared(int), Script_AllocMotionSlot(int), Script_FreeMotionSlot(int);
    extern unsigned char host_io[], host_oam[];
    extern int gLayerSpriteMappings[2];
    unsigned words[2] = {0xf0000000, 0xf0000000};
    int old = ScriptPlayer_GetOption(0);
    for (int own = 0; own < 2; own++) {
        CHECK(Script_InitShared(1) && ScriptPlayer_SetOption(0, own));
        if (!own)
            SpriteList_Create(3);
        CHECK(Script_InitSpritePool(2));
        for (int i = 0; i < 2; i++) {
            if (own) {
                CHECK((host_io[i * 4096] & 16) && (host_io[i * 4096 + 2] & 48) == 32 &&
                      gLayerSpriteMappings[i] == 2);
            }
            Sprite *node = SpriteList_Add(i + 1, 4);
            CHECK(node);
            node->attr01 = 0x2110 + i;
            node->attr2 = 0x1357;
            PcScriptSprite *o = Script_CreateSprite(words + i);
            CHECK(o && o->state.pc == words + i && !o->active);
            o->active = 1;
            o->single = i;
            o->motion.id = Script_AllocMotionSlot(47 + i);
            CHECK(o->motion.id == i + 1);
            o->palette = Memory_AllocForGroup(32, 4, 0);
            if (!i) {
                for (int j = 0; j < 24; j++)
                    o->animations[j] = Memory_AllocForGroup(64, 4, 0);
                for (int j = 0; j < 2; j++)
                    o->files[j] = duel_file_load("duel2d/cursor.LZ5bg", 4, 0);
            }
        }
        CHECK(!Script_CreateSprite(words) && Script_SendSpriteLists());
        CHECK(Script_FreeSpritePool() && !duel_live_bytes(0) && !Script_FreeMotionSlot(1) && !Script_FreeMotionSlot(2));
        for (int i = 0; i < 2; i++) {
            if (!own) {
                SpriteList_Send(i + 1);
                SpriteList_Free(i + 1);
            }
            unsigned value;
            memcpy(&value, host_oam + i * 1024, 4);
            CHECK(value == (own ? 0xc0u : 0x2110u + i));
        }
        CHECK(!duel_live_bytes(1));
    }
    CHECK(ScriptPlayer_SetOption(0, old));
    puts(
        "Script sprites: shared and owned lists, two engines, 24 animations and two files released OK");
    return 0;
}
