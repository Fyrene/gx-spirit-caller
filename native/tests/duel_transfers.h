/* Fixtures for two decks and three animation channels, test binary only. */
extern unsigned char gSharedState_DeckLanguages[2],gDuelDecks[2*0x108];
extern char gSharedState_DeckNames[2*26];
extern void Duel_SetDeck(int,unsigned char *),Duel_GetDeck(int,unsigned char *);
extern void MI_CpuCopyBytes(const void *,void *,unsigned);
extern unsigned short Array_RemoveAdjacentDuplicates(char *,unsigned short,int,int (*)(const void *,const void *));
static int compare3(const void *a,const void *b) { return memcmp(a,b,3); }
typedef struct { int current,target; unsigned short step,left; int reserved; } Channel;
typedef struct { unsigned short value; char pad[14]; } Level;
typedef struct { char pad[38]; signed char pan; unsigned char volume,active; char unused[11]; unsigned id; } Entry;
Channel gSoundCategoryVolumes[3];
Level gSoundCategoryVolumes_Scale[3];
extern void Sound_FadeGlobalVolume(int,int,unsigned short);
extern int Sound_ComputeEntryVolume(Entry *);
extern int Div(int,int);
static int check_transfers(void) {
    unsigned char src[2][0x124]={{1,'A'},{2,'B'}},dst[0x124];
    for (int i=0;i<2;i++) {
        for (unsigned j=28;j<sizeof dst;j++) src[i][j]=(unsigned char)(i+j);
        Duel_SetDeck(i,src[i]);
    }
    for (int i=1;i>=0;i--) {
        memset(dst,0,sizeof dst);
        Duel_GetDeck(i,dst);
        CHECK(!memcmp(dst,src[i],sizeof dst));
    }
    for (int i=0;i<4;i++) for (int j=0;j<4;j++) for (int n=0;n<=65;n++) {
        unsigned char expect[sizeof dst];
        memset(dst,0xa5,sizeof dst);
        memset(expect,0xa5,sizeof expect);
        memcpy(expect+4+j,src[1]+28+i,n);
        MI_CpuCopyBytes(src[1]+28+i,dst+4+j,n);
        CHECK(!memcmp(expect,dst,sizeof dst));
    }
    char rows[]="aaaAAABBBBBBCCCCCCDDD";
    CHECK(Array_RemoveAdjacentDuplicates(rows,7,3,compare3)==5);
    CHECK(!memcmp(rows,"aaaAAABBBCCCDDD",15));
    CHECK(Div(INT32_MIN,-1)==INT32_MIN && Div(7,-3)==-2);
    gSoundCategoryVolumes[1].current=64*256;
    Sound_FadeGlobalVolume(1,60,3);
    CHECK(gSoundCategoryVolumes[1].step==(unsigned short)-341 && gSoundCategoryVolumes[1].left==3);
    Sound_FadeGlobalVolume(1,64,0);
    CHECK(gSoundCategoryVolumes[1].step==1 && gSoundCategoryVolumes[1].left==1);
    gSoundCategoryVolumes_Scale[1].value=127;
    Entry e={.pan=-100,.volume=127,.active=1,.id=0x1000000};
    CHECK(Sound_ComputeEntryVolume(&e)==-50);
    e.active=0;
    CHECK(Sound_ComputeEntryVolume(&e)==0);
    puts("OK deck round trips, 1056 byte ranges, deduplication, signed animation arithmetic");
    return 0;
}
