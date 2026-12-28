#include "game/ov011_core.h"
#include "card.h"
#include "resources.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
_Static_assert(offsetof(MapPerson,y)==4 && offsetof(MapPerson,iconTiles)==16 &&
               offsetof(MapPerson,iconPalette)==20 && offsetof(MapPerson,x)==0,"EUR person prefix");
_Static_assert(offsetof(MapArea,places)==1 && offsetof(MapArea,colours)==74 &&
               sizeof(MapArea)==114,"EUR area table");

int main(int argc,char **argv) {
    CHECK(argc==3 && card_open_eur(argv[1]) && pc_map_tables_load());
    unsigned char raw[0x3591-0x3034];
    FILE *fixture=fopen(argv[2],"rb");
    CHECK(fixture && fread(raw,1,sizeof raw,fixture)==sizeof raw);
    People expected;
    memset(&expected,0,sizeof expected);
    memset(&gOv011_People,0,sizeof gOv011_People);
    for (int i=0;i<PEOPLE;i++) {
        int slot=(i*7)%PEOPLE;
        unsigned char *p=(unsigned char *)&expected.people[slot];
        int x=-12345-i,y=20481+i,t=128*i+32,c=32*i+16;
        memcpy(p,&x,4);
        memcpy(p+4,&y,4);
        Ov011_SetPersonPosition(slot,x,y);
        CHECK(!memcmp(&expected,&gOv011_People,sizeof expected));
        memcpy(p+16,&t,4);
        memcpy(p+20,&c,4);
        Ov011_SetPersonIcon(slot,t,c);
        CHECK(!memcmp(&expected,&gOv011_People,sizeof expected));
    }
    MapWork *m=&data_ov011_021d4000.work;
    int baseline=duel_live_bytes(0);
    for (int area=0;area<=5;area++) {
        static unsigned char data[262144];
        unsigned d[4];
        CHECK(fread(d,4,4,fixture)==4 && d[0]<=sizeof data && d[1]<d[0] && d[2]<d[0]);
        CHECK(fread(data,1,d[0],fixture)==d[0]);
        m->view=area?VIEW_AREA:VIEW_ISLAND;
        m->area=area;
        Ov011_LoadHitMap();
        CHECK(duel_live_bytes(0)==baseline+(int)d[0] && !memcmp(data,m->hitMapFile,d[0]));
        CHECK(m->hitMap==(unsigned char *)m->hitMapFile+d[1]);
        CHECK(m->hitMapTiles==(unsigned char *)m->hitMapFile+d[2]);
        CHECK((unsigned)m->hitMapEntrySize==d[3]);
    }
    CHECK(fgetc(fixture)==EOF && !fclose(fixture));
    Ov011_FreeHitMap();
    Ov011_FreeHitMap();
    CHECK(!m->hitMap && !m->hitMapFile && !m->hitMapTiles && !m->hitMapEntrySize);
    CHECK(duel_live_bytes(0)==baseline);
    int cells=0,centre=0,places=0;
    for (int area=1;area<=5;area++) {
        m->area=area;
        const unsigned char *row=raw+(0x32d8-0x3034)+114*area;
        CHECK(row[0]<=8 && !memcmp(row,&gOv011_Areas[area-1],114));
        for (int n=-1;n<=256;n++) {
            int number=-1,colour=-1;
            for (int i=row[0]-1;i>=0;i--) {
                if (row[1+i]==n) number=i;
                if (row[74+i]==n) colour=i;
            }
            CHECK(Ov011_FindPlaceByNumber(101+n)==number && Ov011_FindPlaceByColour(n)==colour);
        }
        Ov011_LoadHitMap();
        m->playerX=m->playerY=0;
        int a,s;
        for (int i=0;i<row[0];i++) {
            CHECK(Ov011_GetSlotPlace(17+i)==row[1+i]);
            m->touchedPlace=row[74+i];
            CHECK(Ov011_GetPlayerPicture(&a,&s)==raw[0x305f-0x3034+area*8+(m->touchedPlace&15)]);
            CHECK(a==area && s==m->touchedPlace);
            places++;
        }
        m->touchedPlace=0;
        for (int y=0;y<8*AREA_HEIGHT(area);y++) for (int x=0;x<8*AREA_WIDTH(area);x++) {
            int spot=Ov011_GetHitMapColour(x,y)&15;
            if (!spot && area==1) centre++;
            m->playerX=x*4096; m->playerY=y*4096;
            CHECK(Ov011_GetPlayerPicture(&a,&s)==raw[0x3178-0x3034+area*16+spot-1]);
            CHECK(a==area && s==spot);
            cells++;
        }
        Ov011_FreeHitMap();
    }
    CHECK(cells==1122432 && centre==77393 && places==13);
    CHECK(raw[0x3187-0x3034]==2);
    printf("%d people, 2580 searches, %d places, %d spot samples, %d centre zeros\n",
           PEOPLE,places,cells,centre);
    return 0;
}
