#include "game/scene2d.h"
#include "save/game_save.h"
#include "card.h"
#include "card_storage.h"
#include "resources.h"
#include <stdio.h>
#include "save/mail.h"
extern void Mail_SendSpecial(int);
#include <string.h>
extern DuelCardTables *gCardData;
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "starter line %d failed: %s\n", __LINE__, #x); return 1; } } while (0)
/* Five supported console profiles. The native caller supplies the name
 * and language explicitly. Keep the EUR 2/3 swap and single-byte range. */
static int profiles(void) {
    const uint16_t text[]={0x20ac,0x152,0x201c,0x201d,0x2122,0x153,0x2603,'A','9','z'};
    const unsigned char expected[]={0x80,0x8c,0x93,0x94,0x99,0x9c,'?','A','9','z'};
    const int languages[]={0,1,3,2,4,5};
    CHECK(!pc_set_owner(0,NULL,0) && !pc_set_owner(6,NULL,0));
    CHECK(!pc_set_owner(2,NULL,1) && !pc_set_owner(2,text,11));
    Save original=gSave;
    int version=gSharedState.version;
    for (int v=0;v<=3;v++)
    for (int lang=1;lang<=5;lang++)
    for (int n=0;n<=10;n++) {
        gSharedState.version=v;
        CHECK(pc_set_owner(lang,text,n));
        int mapped=v==2 ? languages[lang] : 1;
        CHECK(Save_GetConsoleLanguage()==mapped);
        gSave.language=mapped;
        memset(gSave.name,0xa5,sizeof gSave.name);
        Save_SetOwnerName();
        CHECK(gSave.nameLanguage==mapped);
        if (!n) {
            CHECK(!memcmp(gSave.name,"?",2) && (unsigned char)gSave.name[2]==0xa5);
        } else {
            CHECK(!memcmp(gSave.name,expected,n));
            for (unsigned j=n;j<sizeof gSave.name;j++) CHECK(!gSave.name[j]);
        }
    }
    gSave=original;
    gSharedState.version=version;
    CHECK(pc_set_owner(2,NULL,0));
    return 0;
}
int main(int argc, char **argv) {
    CHECK((argc == 3 || argc == 4) && card_open_eur(argv[1]));
    CHECK(!profiles());
    FILE *f = fopen(argv[2], "rb");
    unsigned char expected[PC_SAVE_BYTES], actual[PC_SAVE_BYTES];
    CHECK(f && fread(expected, 1, sizeof expected, f) == sizeof expected && fgetc(f) == EOF && !fclose(f));
    DuelCardTables previous = {0};
    pc_bind_card_tables(&previous);
    int before = duel_live_bytes(0);
    gSave.language = 3;
    CHECK(Save_SetStarterDeck());
    CHECK(gCardData == &previous && duel_live_bytes(0) == before);
    Mail_ResetOpen();
    for (int i = 2; i >= 0; --i)
        Mail_SendSpecial(i);
    CHECK(pc_mail.count == 3 && pc_mail.next == 3);
    CHECK(Mail_Get(0)->kind == 109 && Mail_Get(2)->kind == 111);
    pc_save_snapshot(actual);
    PcMailbox saved = pc_mail;
    pc_mail = (PcMailbox){0};
    pc_restore_snapshot(actual);
    CHECK(!memcmp(&pc_mail, &saved, sizeof saved));
    Mail_SendSpecial(1);
    CHECK(pc_mail.count == 3 && Mail_Get(1)->kind == 110);
    pc_save_snapshot(actual);
    unsigned differences = 0;
    for (unsigned i = 0; i < sizeof gSave.cardCounts; ++i)
        if (actual[0xc74+i] != expected[0xc74+i])
            ++differences;
    printf("Starter deck %d, inventory differences %u\n", memcmp(actual+0xb00,expected+0xb00,292),differences);
    CHECK(!memcmp(actual+0xb00,expected+0xb00,292));
    CHECK(!differences);
    if (argc == 4) {
        f = fopen(argv[3], "rb");
        CHECK(f && fread(expected, 1, sizeof expected, f) == sizeof expected && fgetc(f) == EOF && !fclose(f));
        const uint16_t name[] = {'D','e','S','m','u','M','E'};
        gSharedState.version = 2;
        CHECK(!pc_set_owner(2, name, 11) && pc_set_owner(2, name, 7));
        CHECK(Save_ResetData());
        CHECK(gCardData == &previous && duel_live_bytes(0) == before);
        pc_save_snapshot(actual);
        unsigned changed = 0;
        for (unsigned i = 0; i < PC_SAVE_BYTES; ++i) {
            if (actual[i] != expected[i] && ++changed < 20)
                printf("offset %x native %u DS %u\n", i, actual[i], expected[i]);
        }
        printf("Fresh title image differences %u, play time %u\n", changed, gSave.playTime);
        CHECK(!gSave.playTime && !memcmp(actual+4, expected+4, PC_SAVE_BYTES-4));
    }
    return 0;
}
