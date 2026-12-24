/* The offline route has just requested module 2. Use the existing owner. */
extern int duel_start(void),duel_player_ready(void),duel_texture_ready(void),duel_object_ready(void);
extern void *duelPictureIndex;
extern unsigned char data_ov002_022d0f2c[];
extern unsigned char host_io[];
extern void host_scanout(void);
static int verify_duel_init(void) {
    CHECK(duel_start()==1);
    CHECK(duel_player_ready() && duel_texture_ready() && duel_object_ready());
    CHECK(duelPictureIndex && duel_start()==-1);
    for(unsigned i=0;i<4;i++) {
        unsigned words[]={0x101+i,0x212+i,0x323+i,0x434+i};
        memcpy(data_ov002_022d0f2c+0x88+i*16,words,16);
    }
    host_scanout();
    for(unsigned i=0;i<4;i++) {
        unsigned words[]={0x101+i,0x212+i,0x323+i,0x434+i};
        unsigned pos=0x20+(i/2)*4096+(i%2)*16;
        CHECK(!memcmp(host_io+pos,words,16));
        words[0]=0;
        CHECK(!memcmp(data_ov002_022d0f2c+0x88+i*16,words,16));
    }
    puts("Duel step 0, objects, textures, script and 4 VBlank transfers OK");
    return 1;
}
