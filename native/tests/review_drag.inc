/* Compare the sub-engine memory with raw EUR NTBG rows, including untouched bytes. */
#include "game/ov006_tables.h"
_Static_assert(sizeof(PopupPlace)==12 && offsetof(PopupPlace,menu)==4 &&
               offsetof(PopupPlace,button)==8 && BUTTON_JUMP==4,"popup ABI");
_Static_assert(LIST_TRUNK==0 && LIST_DECK==1 && LIST_SIDE==2 && LIST_FUSION==3 &&
               LIST_RELATED==4 && LISTS==5,"list domain");
extern unsigned char host_io[8192],host_vram[0xa4000],host_sub_bg_ext[0x8000];
extern int duel_live_bytes(unsigned);
extern void CardData_Load(int),CardData_Free(void);
extern unsigned char extended_obj[2][8192],host_obj_tiles[2][0x40000];
extern int Ov002_LoadSmallCardTiles(void *,int,int);
typedef struct { int keys[53],vals[53]; } ReviewTiles;
extern int Ov002_AcquireSmallCardTiles(ReviewTiles *,int);
static int drag_rows(const char *path){
    static unsigned char expected[0x20000],pal[0x8000],raw[1571484];
    unsigned short rows[3040],seen[1460]={0};
    FILE *f=fopen(path,"rb");
    PopupPlace places[11];
    CHECK(f && fread(rows,sizeof rows,1,f)==1 && fread(raw,sizeof raw,1,f)==1 &&
          fread(places,sizeof places,1,f)==1 && !fclose(f));
    CHECK(!memcmp(places,gOv006_PopupPlacesOther,24));
    CHECK(!memcmp(places+2,gOv006_PopupPlacesDeckEdit,108));
    for(int i=0;i<11;i++) CHECK(places[i].menu>=MENU_SORT && places[i].menu<=MENU_JUMP_LETTER);
    CardData_Load(1);
    int baseline=duel_live_bytes(0);
    memset(host_io+0x1000,0,16);
    host_io[0x100c]=16;
    GX_SetBankForSubBGExtPltt(128);
    memset(pal,0x71,sizeof pal);
    memcpy(pal+0x4400,raw+28,512);
    GX_SetBankForSubOBJExtPltt(256);
    ReviewTiles table={0};
    static unsigned char obj[0x20000],ext[8192];
    memset(ext,0xb7,sizeof ext);
    memset(extended_obj[1],0xb7,sizeof ext);
    memcpy(ext,raw+28,512);
    memset(obj,0xc3,sizeof obj);
    memset(host_obj_tiles[1],0xc3,sizeof obj);
    memcpy(obj+0x12800,raw+576,1024);
    CHECK(Ov002_LoadSmallCardTiles(&table,0,0)==0x12800);
    CHECK(!memcmp(extended_obj[1],ext,sizeof ext) && !memcmp(host_obj_tiles[1],obj,sizeof obj));
    CHECK(duel_live_bytes(0)==baseline);
    unsigned n=0;
    for(int id=4000;id<7040;id++){
        unsigned row=rows[id-4000];
        CHECK(row<1460 && Card_GetIndex(id)==row);
        if(seen[row]++) continue;
        const unsigned char *tiles=raw+576+1076*row;
        memset(host_sub_bg_ext,0x71,sizeof pal);
        memset(host_vram+0x80000,0xa5,sizeof expected);
        memset(expected,0xa5,sizeof expected);
        for(unsigned j=0;j<12;j++){
            unsigned cell=j/3*32+j%3;
            expected[cell*2]=cell+1;
            expected[cell*2+1]=0x20;
            for(unsigned k=0;k<64;k++){
                unsigned x=j%3*8+k%8+2,y=j/3*8+k/8;
                if(!y) continue;
                y--;
                expected[65536+(cell+1)*64+k]=tiles[(y/8*4+x/8)*64+y%8*8+x%8];
            }
        }
        unsigned slot=n++%53;
        table.vals[slot]=9;
        int offset=0x12800+1024*(slot+1);
        memcpy(obj+offset,tiles,1024);
        CHECK(Ov002_AcquireSmallCardTiles(&table,id)==offset);
        CHECK(table.keys[slot]==id && !table.vals[slot]);
        CHECK(!memcmp(extended_obj[1],ext,sizeof ext) && !memcmp(host_obj_tiles[1],obj,sizeof obj));
        CHECK(duel_live_bytes(0)==baseline);
        Drag drag={.card=id};
        CHECK(Ov006_DrawDraggedCard(&drag)==1);
        CHECK(!memcmp(host_sub_bg_ext,pal,sizeof pal));
        CHECK(!memcmp(host_vram+0x80000,expected,sizeof expected));
        CHECK(duel_live_bytes(0)==baseline);
    }
    for(int i=0;i<1460;i++) CHECK(seen[i]);
    CardData_Free();
    puts("1460 duel thumbnails across 53 slots, 1460 raw NTBG drag crops, map and palette guards");
    return 0;
}
