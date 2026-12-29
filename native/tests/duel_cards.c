#include <stdint.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include "game/ov002_duel.h"
#include "duel_card_tables.h"
#include "pc/reaction.h"
#include <stdlib.h>
extern int duel_live_bytes(unsigned);
static struct { DuelCardTables data; unsigned long long guard; } owner;
static uint32_t properties[1460][2];
static uint16_t ids[3040];
extern void *Card_GetData(int);
extern unsigned Card_GetAttribute(int),Card_GetLevel(int),Card_GetIcon(int),Card_GetType(int),Card_GetKind(int);
extern int Card_IsMonster(int),Card_IsToken(int),Card_GetAttack(int),Ov002_IsEquipCardAt(int,int,int);
#define VERIFY(cond) do { if (!(cond)) {fprintf(stderr,"card failure line %d\n",__LINE__);return 0;} } while(0)
extern void Ov002_CopyDialogText(void *,uintptr_t),Ov002_AppendDialogText(void *,uintptr_t);
extern void Ov002_FormatText(char *,const char *,const char *),Ov002_FormatDialogNumber(char *,const char *,int);
extern void Ov002_UpdateDuelRecordMax(int,int),Ov002_SetDuelRecord(int,int);
extern int Ov002_GetDuelRecord(int);
extern void Ov002_StripDialogColourCodes(char *,uintptr_t);
static int check_dialog(void) {
    static int offsets[596];
    static char dialog[24464];
    FILE *f=fopen("build/card-dialog.bin","rb");
    VERIFY(f);
    int ok=fread(offsets,sizeof offsets,1,f)==1 && fread(dialog,sizeof dialog,1,f)==1 && fgetc(f)==EOF;
    fclose(f);
    VERIFY(ok);
    VERIFY(!memcmp(gCardData->dialog_offsets,offsets,sizeof offsets));
    VERIFY(!memcmp(gCardData->dialog,dialog,sizeof dialog));
    /* Compare against the independent French DLG bytes. Exercise the
     * post-draw event and the original combined owner bits. */
    PcReactions events = {0};
    char prompt[REACTION_TEXT_SIZE], expected[REACTION_TEXT_SIZE];
    for (int local = 0; local < 2; ++local) {
        for (int bits = 0; bits < 4; ++bits) {
            int a = bits & 1, b = bits >> 1;
            int ids[] = {0xc5 + (a != local), 0xfc + ((a ^ b) != local), 0xcc};
            for (int k = 0; k < 3; ++k) {
                pc_queue_reaction(&events, local, k == 1 ? 6 : 25, (a << 9) | (b << 16));
                VERIFY(pc_reaction_prompt(prompt, &events, local, local, 0, k != 2));
                int n = snprintf(expected, sizeof expected, "%s\n%s",
                    dialog+offsets[ids[k]], dialog+offsets[k == 2 ? 0xce : 0x10d]);
                VERIFY(n > 0 && (size_t)n < sizeof expected && !strcmp(prompt, expected));
            }
        }
    }
    puts("24 French reaction prompts from EUR offsets OK");
    char out[24500],name[]="ABC",fmt[]="[%s]";
    VERIFY((uintptr_t)name>0x1ffff);
    for (unsigned i=0;i<596;i++) {
        VERIFY((unsigned)offsets[i]<sizeof dialog && memchr(dialog+offsets[i],0,sizeof dialog-offsets[i]));
        Ov002_CopyDialogText(out,i);
        VERIFY(!strcmp(out,dialog+offsets[i]));
        Ov002_CopyDialogText(out,(uintptr_t)name);
        Ov002_AppendDialogText(out,i);
        VERIFY(!strncmp(out,name,3) && !strcmp(out+3,dialog+offsets[i]));
    }
    char styled[]="@1A@9BC@X";
    Ov002_StripDialogColourCodes(out,(uintptr_t)styled);
    VERIFY(!strcmp(out,"ABC@X"));
    char other[sizeof out];
    for(unsigned i=0;i<596;i++) {
        Ov002_StripDialogColourCodes(out,i);
        Ov002_StripDialogColourCodes(other,(uintptr_t)(dialog+offsets[i]));
        VERIFY(!strcmp(out,other));
    }
    puts("596 filtered dialogue IDs and full-width text pointers OK");
    Ov002_FormatText(out,fmt,name);
    VERIFY(!strcmp(out,"[ABC]"));
    Ov002_FormatDialogNumber(out,"[%d]",123);
    VERIFY(!strcmp(out,"[123]"));
    for(int i=0;i<53;i++) {
        Ov002_SetDuelRecord(i,100);
        Ov002_UpdateDuelRecordMax(i,99);
        VERIFY(Ov002_GetDuelRecord(i)==100);
        Ov002_UpdateDuelRecordMax(i,101);
        VERIFY(Ov002_GetDuelRecord(i)==101);
        Ov002_SetDuelRecord(i,0);
    }
    puts("596 French dialog offsets, literal strings, both formatters and 53 stat maxima OK");
    return 1;
}
extern int Card_HasGenre(int,int),duel_mount_genre(const void *,size_t);
extern int Ov002_CanActivateRoyalOppression(void *,void *);
static int check_genre(void) {
    static unsigned char genre[1460][8];
    FILE *f=fopen("build/card-genre.bin","rb");
    VERIFY(f);
    int ok=fread(genre,sizeof genre,1,f)==1 && fgetc(f)==EOF;
    fclose(f);
    VERIFY(ok && !duel_mount_genre(genre,sizeof genre-1));
    VERIFY(duel_mount_genre(genre,sizeof genre));
    for(int i=0;i<3040;i++) for(int bit=0;bit<64;bit++)
        VERIFY(Card_HasGenre(i+4000,bit)==((genre[ids[i]][bit/8]>>(bit%8))&1));
    for(int p=0;p<2;p++) {
        unsigned a[7]={(unsigned)p<<16},b[7]={0x10e4};
        gOv002_Duel.players[p].lifePoints=800;
        /* Unpaid falls through to the original state != 3 return. */
        VERIFY(Ov002_CanActivateRoyalOppression(a,b)==1);
        a[0]|=3u<<28;
        VERIFY(Ov002_CanActivateRoyalOppression(a,b)==0);
        gOv002_Duel.players[p].lifePoints=801;
        VERIFY(Ov002_CanActivateRoyalOppression(a,b)==2);
        b[0]=0x1299;
        VERIFY(Ov002_CanActivateRoyalOppression(a,b)==0);
    }
    memset(&gOv002_Duel,0,sizeof gOv002_Duel);
    puts("194560 EUR genre bits and Royal Oppression 800/801 LP on both sides OK");
    return 1;
}
int load_card_views(void) {
    memset(&owner,255,sizeof owner);
    VERIFY(!duel_live_bytes(0));
    CardData_SetWork(&owner.data);
    VERIFY(gCardData==&owner.data && !owner.data.extra && owner.guard==~0ULL);
    CardData_Load(-1);
    VERIFY(!gCardData->dialog && !gCardData->names && duel_live_bytes(0)==11680+6080+5844);
    CardData_Load(0);
    VERIFY(duel_live_bytes(0)==11680+6080+5844+11688+30732+2920+2384+24464);
    return 1;
}
extern void MonsterPicture_SetWork(void **),MonsterPicture_LoadIndex(void),MonsterPicture_FreeIndex(void);
extern void *Card_ReadText(int);
extern int gTextReadBuffer[256];
extern void *duelPictureIndex;
static int check_card_readers(void) {
    int before=duel_live_bytes(0);
    unsigned char mini[7368],span[1024];
    static unsigned char text[286984];
    FILE *f=fopen("build/monmini_index.bin","rb");
    VERIFY(f && fread(mini,1,sizeof mini,f)==sizeof mini && !fclose(f));
    f=fopen("build/CARD_Desc_F.bin","rb");
    VERIFY(f && fread(text,1,sizeof text,f)==sizeof text && !fclose(f));
    struct { uint64_t low; void *slot; uint64_t high; } guard;
    memset(&guard,255,sizeof guard);
    MonsterPicture_SetWork(&guard.slot);
    VERIFY(!guard.slot && guard.low==UINT64_MAX && guard.high==UINT64_MAX);
    for (int j=0;j<2;j++) {
        MonsterPicture_LoadIndex();
        VERIFY(guard.slot && !memcmp(guard.slot,mini,sizeof mini));
        VERIFY(duel_live_bytes(0)==before+(int)sizeof mini);
    }
    MonsterPicture_FreeIndex();
    VERIFY(!guard.slot && guard.low==UINT64_MAX && guard.high==UINT64_MAX);
    MonsterPicture_SetWork(&duelPictureIndex);
    MonsterPicture_LoadIndex();
    VERIFY(duelPictureIndex && !memcmp(duelPictureIndex,mini,sizeof mini));
    for (int i=0;i<3040;i++) {
        int idx=2*ids[i]+1,a=gCardData->name_offsets[idx],b=gCardData->name_offsets[idx+2];
        VERIFY(a>=0 && a<=b && b<=sizeof text && b-a<=sizeof span);
        memset(span,0x5a,sizeof span);
        memcpy(span,text+a,b-a);
        memset(gTextReadBuffer,0x5a,sizeof gTextReadBuffer);
        VERIFY(Card_ReadText(4000+i)==gTextReadBuffer && !memcmp(gTextReadBuffer,span,sizeof span));
    }
    MonsterPicture_FreeIndex();
    MonsterPicture_FreeIndex();
    VERIFY(!duelPictureIndex && duel_live_bytes(0)==before);
    puts("3040 description reads and two independent miniature index owners OK");
    return 1;
}
int check_card_views(void) {
    extern int check_decks(void); VERIFY(check_decks());
    VERIFY(check_dialog());
    FILE *f=fopen("build/card-lookup.bin","rb");
    VERIFY(f);
    int ok=fread(properties,sizeof properties,1,f)==1 && fread(ids,sizeof ids,1,f)==1 && fgetc(f)==EOF;
    fclose(f);
    VERIFY(ok && !Card_GetIndex(0) && !Card_GetIndex(3999) && !Card_IsMonster(0));
    extern int check_random_decks(void); VERIFY(check_random_decks());
    VERIFY(check_genre());
    VERIFY(check_card_readers());
    unsigned monsters=0,spells=0;
    for (int i=0;i<3040;i++) {
        int id=4000+i;
        VERIFY(ids[i]<1460 && Card_GetIndex(id)==ids[i]);
        uint32_t *record=properties[ids[i]];
        VERIFY(Card_GetData(id)==gCardData->properties[ids[i]]);
        VERIFY(!memcmp(Card_GetData(id),record,sizeof properties[0]));
        char *name=Card_GetName(id);
        VERIFY(name==gCardData->names+gCardData->name_offsets[2*ids[i]]);
        char buf[512],fmt[]="[%s]";
        VERIFY(strlen(name)<sizeof buf-3);
        Ov002_FormatText(buf,fmt,name);
        VERIFY(buf[0]=='[' && !memcmp(buf+1,name,strlen(name)) && !strcmp(buf+1+strlen(name),"]"));
        unsigned w=record[1],attack=(record[0]>>13)&511;
        VERIFY(Card_GetKind(id)==(w&15) && Card_GetAttribute(id)==((w>>4)&15));
        VERIFY(Card_GetLevel(id)==((w>>8)&15) && Card_GetIcon(id)==((w>>12)&7));
        VERIFY(Card_GetType(id)==((w>>15)&31) && Card_IsToken(id)==((w&15)==9));
        VERIFY(Card_GetAttack(id)==(attack==511?0:10*attack));
        VERIFY(Card_IsMonster(id)==(((w>>4)&15)<8));
        if (!ids[i]) continue;
        if (Card_IsMonster(id)) monsters=id;
        else if (Card_GetIcon(id)==3) spells=id;
    }
    VERIFY(monsters && spells);
    for (int side=0;side<2;side++) {
        Ov002Slot *slot=&gOv002_Duel.players[side].slots[5];
        slot->active=0;
        VERIFY(Ov002_IsEquipCardAt(side,5,monsters) && !Ov002_IsEquipCardAt(side,5,spells));
        slot->active=1;
        VERIFY(Ov002_IsEquipCardAt(side,5,spells) && !Ov002_IsEquipCardAt(side,4,spells));
        slot->active=0;
    }
    extern int Ov002_AiRepliesWithCollectedPower(void *);
    extern int Ov002_GetSpellImmunityMask(int,int),Ov002_EffectFitsSlot(void *,int,int);
    for (int p=0;p<2;p++) {
        uint16_t query[]={0x148d,p};
        Ov002Player *row=gOv002_Duel.players;
        memset(row,0,2*sizeof *row);
        Ov002Slot *target=&row[p].slots[1],*equip=&row[1-p].slots[5];
        target->card.id=0x164e;
        target->active=1;
        VERIFY(Ov002_GetSpellImmunityMask(p,1)==3);
        VERIFY(!Ov002_AiRepliesWithCollectedPower(query));
        target->card.id=monsters;
        equip->card.id=spells;
        equip->active=1;
        VERIFY(Ov002_AiRepliesWithCollectedPower(query));
        target->flags=4;
        VERIFY(!Ov002_AiRepliesWithCollectedPower(query));
        target->flags=0;
        for (unsigned j=0;j<3;j++) {
            query[0]=((uint16_t[]){0x1391,0x148d,0x180f})[j];
            VERIFY(Ov002_EffectFitsSlot(query,p,1));
            target->active=0;
            VERIFY(!Ov002_EffectFitsSlot(query,p,1));
            target->active=1;
        }
    }
    puts("Original AI reply, three shared target callbacks and spell immunity on both sides OK");
    puts("3040 EUR card identifiers, 1460 records, eight attribute queries and both equipment sides OK");
    return 1;
}

int release_card_views(void) {
    CardData_Free();
    CardData_Free();
    VERIFY(!duel_live_bytes(0) && !owner.data.names && !owner.data.properties);
    VERIFY(owner.guard==~0ULL);
    puts("Eight EUR files, 3040 French name lookups, reload and double release OK");
    return 1;
}
