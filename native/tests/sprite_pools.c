#include "../pc/sprite_list.h"
#include "game/scene2d.h"
void test_sprite_write(int engine,int slot,unsigned attr) {
    SpriteList_Add(engine,slot)->attr01=attr;
}
#include "../pc/resources.h"
#include <stdio.h>
#include <string.h>
extern void *gSpriteQueues[2];
extern unsigned char host_oam[2048];
#define EXPECT(x)                                                                                      \
    do {                                                                                               \
        if (!(x)) {                                                                                    \
            fprintf(stderr, "pool line %d\n", __LINE__);                                               \
            return 0;                                                                                  \
        }                                                                                              \
    } while (0)
int check_pools(void) {
    for (int cycle = 0; cycle < 8; cycle++) {
        void *temp = Memory_AllocForGroup(37, 32, 0);
        EXPECT(duel_owns_transfer(temp, 37));
        EXPECT(duel_owns_transfer((char *)temp + 14, 23));
        EXPECT(!duel_owns_transfer((char *)temp + 37, 1));
        EXPECT(!((uintptr_t)temp % 32));
        SpriteList_Create(3);
        EXPECT(duel_live_bytes(1) == 2 * 0xa50 && duel_live_bytes(0) == 37);
        Memory_FreeBlock(temp);
        for (int engine = 1; engine <= 2; engine++) {
            unsigned char *dest = host_oam + (engine - 1) * 1024;
            EXPECT(gSpriteQueues[engine - 1]);
            for (int i = 0; i < 128; i++) {
                Sprite *n = SpriteList_Add(engine, i % 32);
                EXPECT(n);
                n->attr01 = engine * 10000 + i;
                n->attr2 = i;
                n->affine = 0x1234;
            }
            EXPECT(!SpriteList_Add(engine, 0));
            SpriteList_Send(engine);
            for (int j = 0; j < 128; j++) {
                unsigned i = j / 4 + 32 * (3 - j % 4);
                unsigned words[2];
                memcpy(words, dest + j * 8, 8);
                EXPECT(words[0] == engine * 10000 + i && words[1] == i);
            }
            /* The fourth halfword belongs to the matrix, even after
             * the list publishes the first six bytes of a sprite. */
            for (int k=0;k<32;k++) {
                char *group=SpriteList_GetAffine(engine,k);
                EXPECT(group==(char *)gSpriteQueues[engine-1]+k*32);
                for (int j=0;j<4;j++) {
                    uint16_t entry=(uint16_t)(engine*512+k*4+j);
                    memcpy(group+j*8+6,&entry,2);
                }
            }
            SpriteList_Send(engine);
            for (int j=0;j<128;j++) {
                uint16_t entry;
                memcpy(&entry,dest+j*8+6,2);
                EXPECT(entry==engine*512+j);
            }
            SpriteList_Clear(engine);
            SpriteList_Send(engine);
            for (int j = 0; j < 256; j++) {
                unsigned v;
                memcpy(&v, dest + j * 4, 4);
                EXPECT(v == 0xc0);
            }
            SpriteList_Free(engine);
            EXPECT(duel_live_bytes(1) == (2 - engine) * 0xa50);
        }
        EXPECT(!duel_live_bytes(0));
    }
    puts("16 original sprite pools, 2048 linked entries, full and cleared OAM uploads OK");
    return 1;
}
