/* Compare the two solo deck-selection callers' domains against EUR data.
 * The original selector uses its own arrays, loaded from the private ROM. */
#include <stdio.h>
#include <string.h>
#define Deck_ChooseForPerson eur_choose
#define gDeckByPersonPhase eur_rows
#define gDeckPersonLists eur_choices
#include "../../src/main/Deck_ChooseForPerson.c"
#undef gDeckPersonLists
#undef gDeckByPersonPhase
#undef Deck_ChooseForPerson
short eur_rows[87][8];
unsigned short eur_choices[92];
extern int Deck_ChooseForPerson(int,int,int,int,int);
extern int Duelist_GetPerson(int),Story_GetPhase(int),Duelist_GetDeckChapterTier(int);
extern int gRandSeed;
extern const unsigned char gDeckPersonLists[184];
typedef struct {short field0,field1,field2,field3,field4,field5,field6,field7;} Record020b4d60;
extern const Record020b4d60 gDeckByPersonPhase[87];
_Static_assert(sizeof gDeckByPersonPhase==1392 && sizeof eur_rows==1392,"row widths");
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} }while(0)

int main(int argc,char **argv){
    CHECK(argc==2);
    FILE *f=fopen(argv[1],"rb");
    CHECK(f && fread(eur_rows,1,sizeof eur_rows,f)==sizeof eur_rows);
    CHECK(fread(eur_choices,1,sizeof eur_choices,f)==sizeof eur_choices && fgetc(f)==EOF);
    CHECK(!fclose(f));
    CHECK(!memcmp(eur_rows,gDeckByPersonPhase,sizeof eur_rows));
    CHECK(!memcmp(eur_choices,gDeckPersonLists,sizeof eur_choices));
    unsigned seen[87]={0},counts[28]={0},offset=0;
    for(int id=0;id<96;id++){
        int who=Duelist_GetPerson(id);
        CHECK((unsigned)who<87);
        seen[who]++;
    }
    for(int i=0;i<28;i++){
        CHECK(offset<92);
        counts[i]=eur_choices[offset];
        CHECK(i==0?counts[i]==0:counts[i]>=(i==21?3u:2u));
        offset+=1+counts[i];
    }
    CHECK(offset==92);
    unsigned total=0,randoms=0,lists=0;
    for(int who=0;who<87;who++){
        CHECK(seen[who]);
        for(int b=0;b<8;b++){
            int v=eur_rows[who][b];
            CHECK(v>=-27);
            if(v<0) lists++;
            for(int chapter=0;chapter<=45;chapter++){
                CHECK(Story_GetPhase(chapter)-1==Duelist_GetDeckChapterTier(chapter));
                CHECK((unsigned)Duelist_GetDeckChapterTier(chapter)<8);
                for(int part=0;part<=9;part++) for(int preview=0;preview<2;preview++)
                for(int seed=0;seed<(v<0?16:1);seed++){
                    gRandSeed=seed;
                    int ref=eur_choose(who,b,chapter,part,preview);
                    int next=gRandSeed;
                    gRandSeed=seed;
                    CHECK(Deck_ChooseForPerson(who,b,chapter,part,preview)==ref);
                    CHECK(gRandSeed==next);
                    if(next!=seed){
                        CHECK(!preview && v<0 && (unsigned)next==seed*0x41c64e6du+12345u);
                        randoms++;
                    }
                    total++;
                }
            }
        }
    }
    CHECK(lists && randoms);
    printf("696 deck cells, %u list cells, %u selections and %u RNG advances\n",lists,total,randoms);
    return 0;
}
