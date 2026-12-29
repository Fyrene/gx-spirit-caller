/* Run against an unmodified EUR ROM, with only process-local save images. */
#include "game/scene2d.h"
#include "card.h"
#include "card_storage.h"
#include "resources.h"
#include "story_code.h"
#include <stdio.h>
#include <string.h>

#include "chapter_state.h"
extern int Card_GetOwnedCount(int id);
extern int Card_WasObtained(int id);
extern int Duelist_GetPerson(int id);

#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%d: %s\n", __LINE__, #x); return 1; } } while (0)

/* Binary save layout witnesses for title, recipe and mail providers.
 * All images live in this process only. No backup file is opened. */
#include "map_schedule.h"
#include <stddef.h>
extern unsigned Recipe_GetNumberOfPerson(int);
extern int Recipe_IsAvailable(int,int);
extern void Recipe_SetAvailable(int,int,int);
extern void Mail_SendFromDuelist(int), Mail_SendAfterThirtyDuels(int);
extern void PlayerTitle_CheckSpirits(int), PlayerTitle_CheckDuelists(int);


static int reward_records(void)
{
    u16 first[87], thirty[87], recipes[87], ids[12], values[12];
    u32 initial[4];
    u8 spirits[13],people[38];
    CHECK(card_main_data(0x020b47ac,first,sizeof first));
    CHECK(card_main_data(0x020b485a,thirty,sizeof thirty));
    CHECK(card_main_data(0x020b4a6e,recipes,sizeof recipes));
    CHECK(card_main_data(0x020b4794,ids,sizeof ids));
    CHECK(card_main_data(0x020b477c,values,sizeof values));
    CHECK(card_main_data(0x020b476c,initial,sizeof initial));
    CHECK(card_main_data(0x020b5a34,spirits,sizeof spirits));
    CHECK(card_main_data(0x020b5a66,people,sizeof people));
    unsigned char *save=(unsigned char *)&gSave;
    unsigned char expected[sizeof gSave];
    for (int p=0;p<87;p++) CHECK(Recipe_GetNumberOfPerson(p)==recipes[p]);
    for (int rec=0;rec<2;rec++) for (int bit=0;bit<64;bit++)
    for (int val=0;val<2;val++) {
        memset(save,val?0:255,sizeof gSave);
        memcpy(expected,save,sizeof expected);
        expected[0xc64+rec*8+bit/8]^=1u<<(bit%8);
        CHECK(Recipe_IsAvailable(rec,bit)!=val);
        Recipe_SetAvailable(rec,bit,val);
        CHECK(Recipe_IsAvailable(rec,bit)==val);
        CHECK(!memcmp(expected,save,sizeof expected));
    }
    for (int bit=0;bit<64;bit++) {
        memset(save,0,sizeof gSave);
        memset(expected,0,sizeof expected);
        expected[0xa6c+bit/8]=1u<<(bit%8);
        expected[0xa78]=1;
        CHECK(!PlayerTitle_IsUnlocked(bit));
        PlayerTitle_Unlock(bit);
        CHECK((unsigned)PlayerTitle_IsUnlocked(bit)==(1u<<(bit%32)));
        CHECK(!memcmp(save,expected,sizeof expected));
        gSave.newTitle=0;
        PlayerTitle_Unlock(bit);
        CHECK(!gSave.newTitle);
    }
    for (int group=0;group<2;group++) {
        int count=group?38:13;
        for (int skip=-1;skip<count;skip++) for (int kind=0;kind<3;kind++) {
            memset(save,0,sizeof gSave);
            int absent=skip<0?-1:group?people[skip]:Duelist_GetPerson(spirits[skip]);
            for (int i=0;i<count;i++) {
                int person=group?people[i]:Duelist_GetPerson(spirits[i]);
                CHECK(person>0 && person<=86);
                if (person!=absent) save[12+20+24*(person-1)+kind]=1;
            }
            if (group) PlayerTitle_CheckDuelists(0);
            else PlayerTitle_CheckSpirits(0);
            CHECK(!!PlayerTitle_IsUnlocked(group?24:11)==(skip<0 && (!group || !kind)));
        }
    }
    _Static_assert(sizeof(PcMailbox)==80*6+20,"EUR mailbox");
    memset(save,0,sizeof gSave);
    memset(&pc_mail,0,sizeof pc_mail);
    Mail_ResetOpen();
    CHECK(!memcmp(initial,pc_mail.open,sizeof initial));
    for (int i=0;i<12+95*2;i++) {
        int id=(i-12)/2+1;
        int person=i<12?0:Duelist_GetPerson(id);
        CHECK(person>=0 && person<87);
        int kind=i<12?ids[i]:(i&1?thirty:first)[person];
        CHECK(kind>=0 && kind<128);
        memset(pc_mail.open,255,sizeof pc_mail.open);
        pc_mail.next=0;
        if (i<12) Mail_SendSpecial(i);
        else if (i&1) Mail_SendAfterThirtyDuels(id);
        else Mail_SendFromDuelist(id);
        CHECK(pc_mail.next==1 && pc_mail.entries[0].kind==kind);
        CHECK(((pc_mail.entries[0].flags>>3)&127)==(i<12?values[i]:id));
    }
    for (int id=0;id<128;id++) for (int index=0;index<80;index++) {
        memset(&pc_mail,0,sizeof pc_mail);
        pc_mail.entries[index].flags=0xfdff;
        pc_mail.next=index;
        pc_mail.count=index?80:0;
        pc_mail.open[id/32]=1u<<(id%32);
        memset(save,0,sizeof gSave);
        save[12+0x8d4]=0x42;
        save[12+0x8d5]=0xbe;
        Mail_Add(id,0x1af);
        PcMailEntry e=pc_mail.entries[index];
        CHECK(pc_mail.next==(index+1)%80 && pc_mail.count==(index?80:1));
        CHECK(e.kind==id && !e.extra && e.detail==0xbe42);
        CHECK(e.flags==(0xfc00|(47<<3)|(id==121?6:1)));
        CHECK(PlayerTitle_IsUnlocked(10) && !pc_mail.open[id/32]);
        PcMailbox prior=pc_mail;
        Mail_Add(id,3);
        CHECK(!memcmp(&prior,&pc_mail,sizeof prior));
    }
    puts("recipes=256 title-bits=64 milestones=159 mail-routes=202 ring=10240");
    return 0;
}

extern void SysWork_SetTime(unsigned int);
extern int SysWork_GetPartOfDay(void);

static int map_records(void)
{
    unsigned char *sys=(unsigned char *)&gSave+12;
    unsigned char expected[sizeof gSave];
    for (unsigned v=0;v<=65535;v++) {
        unsigned original=0xa55ac33cu^(v*0x10001u);
        memcpy(sys+0x8d0,&original,4);
        SysWork_SetTime(v);
        SysWork_SetArea((int)(v>>8));
        unsigned actual;
        memcpy(&actual,sys+0x8d0,4);
        CHECK(actual==((original&0xff00fff0u)|((v&255)<<16)|((v>>8)&15)));
        CHECK(Duelist_GetArea(0)==((v>>8)&15));
        int hour=v&255;
        CHECK((int)SysWork_GetTime()==hour && SysWork_GetTimeSlot()==hour/16);
        CHECK(SysWork_GetPartOfDay()==(hour<144?0:hour<192?1:2));
    }
    for (int id=0;id<=95;id++) {
        int person=Duelist_GetPerson(id);
        if (id) CHECK(person>=1 && person<=86);
        size_t pos=id?24*(person-1):0x908;
        for (int v=0;v<256;v++) {
            memset(&gSave,v,sizeof gSave);
            int x=-123456+v,y=67891-v;
            memcpy(expected,&gSave,sizeof expected);
            memcpy(expected+12+pos,&x,4);
            memcpy(expected+12+pos+4,&y,4);
            Duelist_SetPosition(id,x,y);
            CHECK(!memcmp(expected,&gSave,sizeof gSave));
            int a,b;
            Duelist_GetPosition(id,&a,&b);
            CHECK(a==x && b==y);
            if (id) CHECK((void *)Duelist_GetState(id)==sys+pos);
            CHECK(Duelist_GetArea(id)==(unsigned)(id?v:v&15));
        }
    }
    for (unsigned v=0;v<256;v++) {
        sys[0x8fc]=v;
        for (int mark=1;mark<=8;mark++)
            CHECK(SysWork_HasMapMark(mark)==(int)(v&(1u<<(mark-1))));
    }
    for (int j=0;j<32;j++) {
        unsigned flags=1u<<j;
        memcpy(sys+0x8f4,&flags,4);
        for (int place=0x66;place<=0x74;place++)
            CHECK(MapPlace_IsOpen(place)==(flags&(1u<<(place-0x66))));
    }
    puts("clock/area=65536 positions=24576 marks=2048 places=480");
    return 0;
}

#include "deck_catalog.h"
extern int Duelist_GetForPerson(int);
extern void GameText_Load(int),GameText_Free(void);
static int catalog_records(DuelCardTables *cards)
{
    CHECK(Deck_GetCount()==145 && !Deck_GetFile(0));
    int start=duel_live_bytes(0), loaded=0;
    GameText_Load(3);
    for (int i=1;i<145;i++) {
        unsigned char row[12];
        unsigned addr;
        CHECK(card_main_data(0x020b52d0+i*12,row,sizeof row));
        memcpy(&addr,row,4);
        char path[32];
        CHECK(card_main_data(addr,path,sizeof path) && memchr(path,0,sizeof path));
        CHECK(Deck_GetFile(i) && !strcmp(Deck_GetFile(i),path));
        CHECK(Deck_GetDuelist(i)==Duelist_GetForPerson(row[4]+256*row[5]));
        CHECK(Deck_GetLevel(i)==row[8]+256u*row[9]);
        unsigned text=0x8ca+row[6]+256*row[7];
        CHECK(text<duel_block_length(cards->offsets)/4);
        CHECK(Deck_GetName(i)==cards->text+cards->offsets[text]);
        PcDuelDeck deck;
        memset(&deck,0xa5,sizeof deck);
        void *block=duel_try_load(path,4,0);
        if (!block) {
            CHECK((i==56 || i==99 || i==105) && !strcmp(path,"deck/011.ydc"));
            PcDuelDeck prev=deck;
            CHECK(!Deck_Load(&deck,path) && !memcmp(&prev,&deck,sizeof deck));
            continue;
        }
        CHECK(Deck_Load(&deck,path));
        /* Original Out layout is main/side/extra, file order is main/extra/side. */
        const unsigned char *src=block;
        unsigned char expected[264]={0};
        size_t length=duel_block_length(block), pos=8;
        const int counters[]={0,8,4}, starts[]={12,202,172}, limits[]={80,31,15};
        for (int j=0;j<3;j++) {
            CHECK(pos+2<=length);
            int n=src[pos]+256*src[pos+1];
            pos+=2;
            CHECK(n<=limits[j] && pos+2*n<=length);
            expected[counters[j]]=n;
            memcpy(expected+starts[j],src+pos,2*n);
            pos+=2*n;
        }
        CHECK(pos==length && !memcmp(expected,&deck,sizeof deck));
        duel_free(block);
        loaded++;
    }
    CHECK(loaded==141);
    GameText_Free();
    CHECK(duel_live_bytes(0)==start);
    printf("catalog=144 decoded=%d missing=%d\n",loaded,144-loaded);
    return 0;
}

int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]));
    /* Read the EUR reward records independently of the production loader. */
    unsigned char table[36];
    CHECK(card_main_data(0x020b5a42, table, sizeof table));
    pc_load_story_rewards();
    CHECK(map_records()==0);
    CHECK(reward_records()==0);
    for (unsigned level = 0; level <= 65535; ++level) {
        u16 value = level;
        memcpy((char *)&gSave + 0xa52, &value, sizeof value);
        CHECK(Save_GetSchoolLevel() == level);
    }
    for (unsigned i = 0; i <= 32; ++i) {
        u32 value = i == 32 ? 0 : 1u << i;
        memcpy((char *)&gSharedState + 0xbb8, &value, sizeof value);
        memset((char *)&gSharedState + 0xbbc, 0xff, 4);
        CHECK(Duel_GetOpponentSummonFlagForThreeCards() == value);
    }
    /* EUR GetSystemWork is gSave + 12. Deliberately vary both neighbours. */
    for (unsigned low = 0; low < 65536; ++low) {
        u32 flags = low | ((low ^ 0xffffu) << 16);
        u32 location = low | (low << 16);
        memcpy((char *)&gSave + 12 + 0x8d0, &flags, sizeof flags);
        memcpy((char *)&gSave + 12 + 0x8d4, &location, sizeof location);
        CHECK(SysWork_GetDuelResult() == (low >> 12));
        CHECK(SysWork_GetDay() == low);
        int place = low & 255;
        CHECK(SysWork_GetPlace() == (place < 128 ? place : place - 256));
    }
    DuelCardTables cards = {0};
    pc_bind_card_tables(&cards);
    CHECK(catalog_records(&cards)==0);
    gSave = (Save){.language = 3};
    int before = duel_live_bytes(0);
    for (int i = 0; i < 18; ++i) {
        int duelist = 76 + i;
        CHECK(Duelist_GetPerson(duelist) == 68 + i);
        Spirit_Obtain(duelist);
        CHECK(duel_live_bytes(0) == before);
        CHECK(gSave.anySpirit == (1u << (i + 1)) - 1);
        CardData_Load(gSave.language);
        for (int j = 0; j < 18; ++j) {
            int id = table[j*2] | table[j*2+1] << 8;
            CHECK(Card_GetOwnedCount(id) == (j <= i));
            CHECK(!!Card_WasObtained(id) == (j <= i));
        }
        CardData_Free();
        CHECK(duel_live_bytes(0) == before);
    }
    printf("day/result/place=65536 levels=65536 reference=33 spirits=18 inventory=324\n");
    return 0;
}
