#include "chapter_state.h"
#include "map_schedule.h"
#include "story_code.h"
#include "card.h"
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

extern int Duelist_GetPerson(int), Duelist_GetForPerson(int), Duelist_GetRecord(int, int);
extern int Story_GetChapter(void), Story_GetPart(void), Duelist_PickCard(int);
extern int Duelist_IsFirstMeeting(int);
extern void Recipe_DoNothing(void);

/* The tables are indexed by the persistent person, not the current
 * duelist alias used in the script. */
static u16 firstMail[87], thirtyMail[87], recipe[87];
static u8 spirits[13], people[38];
static u16 spiritCards[18];
void pc_load_story_rewards(void) {
    if (!card_main_data(0x020b47ac, firstMail, sizeof firstMail) ||
        !card_main_data(0x020b485a, thirtyMail, sizeof thirtyMail) ||
        !card_main_data(0x020b4a6e, recipe, sizeof recipe) ||
        !card_main_data(0x020b5a34, spirits, sizeof spirits) ||
        !card_main_data(0x020b5a42, spiritCards, sizeof spiritCards) ||
        !card_main_data(0x020b5a66, people, sizeof people))
        abort();
}

void Spirit_Obtain(int id) {
    int index = Duelist_GetPerson(id) - 0x44;
    if ((unsigned)index >= sizeof spiritCards / sizeof spiritCards[0] || !spiritCards[index])
        abort();
    gSave.anySpirit |= 1u << index;
    Card_GiveWithData(spiritCards[index], 1);
}

void Mail_SendFromDuelist(int id) { Mail_Add(firstMail[Duelist_GetPerson(id)], id); }
void Mail_SendAfterThirtyDuels(int id) { Mail_Add(thirtyMail[Duelist_GetPerson(id)], id); }
unsigned Recipe_GetNumberOfPerson(int person) { return recipe[person]; }

/* Two pairs of 32-bit masks at the end of the saved deck, immediately
 * before the card counts. Avoid aliasing the byte array as a u32. */
static unsigned char *recipe_word(int rec, int n) {
    if ((unsigned)rec >= 2 || (unsigned)n >= 64)
        abort();
    _Static_assert(offsetof(Save, cardCounts) - 16 == 0xc64, "recipe flags");
    return (unsigned char *)&gSave + offsetof(Save, cardCounts) - 16 + rec * 8 + n / 32 * 4;
}

int Recipe_IsAvailable(int rec, int n) {
    u32 word;
    Recipe_DoNothing();
    memcpy(&word, recipe_word(rec, n), 4);
    return (word >> (n % 32)) & 1;
}

void Recipe_SetAvailable(int rec, int n, int val) {
    u32 word;
    unsigned char *p = recipe_word(rec, n);
    Recipe_DoNothing();
    memcpy(&word, p, 4);
    word = (word & ~(1u << (n % 32))) | ((u32)val << (n % 32));
    memcpy(p, &word, 4);
}

void PlayerTitle_CheckSpirits(int id) {
    (void)id;
    if (PlayerTitle_IsUnlocked(11))
        return;
    for (unsigned i = 0; i < sizeof spirits; ++i) {
        int person = spirits[i];
        if (!(Duelist_GetRecord(person, 2) + Duelist_GetRecord(person, 0) + Duelist_GetRecord(person, 1)))
            return;
    }
    PlayerTitle_Unlock(11);
}

void PlayerTitle_CheckDuelists(int id) {
    (void)id;
    if (PlayerTitle_IsUnlocked(24))
        return;
    for (unsigned i = 0; i < sizeof people; ++i)
        if (!Duelist_GetRecord(Duelist_GetForPerson(people[i]), 0))
            return;
    PlayerTitle_Unlock(24);
}

void Story_LoadResultScript(ScriptWork *event) {
    int kind = event->duelist;
    unsigned mode = SysWork_GetDuelResult();
    int chapter = Story_GetChapter();
    int part = Story_GetPart();
    pc_queue_story_code(Ov000_LoadScript(chapter, part, kind, mode + 2));
}

void Duelist_GiveCard(ScriptWork *event, int id) {
    event->yourCard = Duelist_PickCard(id);
    Card_GiveWithData(event->yourCard, 1);
    int extra = id == 47 ? Duelist_IsFirstMeeting(id) : 0;
    int chapter = Story_GetChapter();
    int part = Story_GetPart();
    pc_queue_story_code(Ov000_LoadScript(chapter, part, id, SCRIPT_PLZCARD + extra));
}
