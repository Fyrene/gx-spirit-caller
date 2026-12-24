/* The offline route has just requested module 2. Use the existing owner. */
extern int duel_start(void),duel_player_ready(void),duel_texture_ready(void),duel_object_ready(void);
extern void *duelPictureIndex;
extern unsigned char data_ov002_022d0f2c[];
extern unsigned char host_io[];
extern void host_scanout(void);
extern unsigned char host_sub_bg_ext[],extended_obj[2][8192],host_palette[],host_vram[];
extern int data_ov002_022d1400[],data_ov002_022d1a9c[];
extern unsigned char data_ov002_022d1a48[],data_020b4728[];
extern void func_ov002_022a37c4(int *),func_ov002_022aacc0(void *);
extern void func_ov002_022ae7b4(void *),func_ov002_0229f57c(void *);
extern int trigger_failed(void),duel_live_bytes(unsigned);
extern void *func_02006c0c(const char *,int,int);
static void check_resource(const char *name,const void *dest,unsigned bytes,unsigned skip) {
    const unsigned char *file=func_02006c0c(name,4,0);
    CHECK(file && !memcmp(file+skip,dest,bytes));
}
static void verify_graphics_loaders(void) {
    /* Local storage only. The Menu constructor has not been bound yet. */
    int menu[0x244/4]={0};
    int before=duel_live_bytes(0);
    func_ov002_022a37c4(data_ov002_022d1400);
    CHECK(!trigger_failed());
    check_resource("/duel2d/phase_dp.LZ5bg",host_sub_bg_ext+0x4200,512,28);
    check_resource("/duel2d/phase_dp.LZ5bg",host_sub_bg_ext+0x6200,512,28);
    check_resource("/duel2d/MOBJ/ud_e_act.LZ5bg",extended_obj[1]+0xe00,508,28);
    func_ov002_022aacc0(data_ov002_022d1a48);
    CHECK(!trigger_failed());
    check_resource("/Duel2D/num_font0.LZ5bg",host_vram+0x80000+0x2440,896,16+524+28+28);
    check_resource("/Duel2D/info_icons.LZ5bg",host_vram+0x80000+0x2240,512,16+524+28+16);
    func_ov002_022ae7b4(data_ov002_022d1a9c);
    CHECK(!trigger_failed() && data_ov002_022d1a9c[11]==-1);
    CHECK(!memcmp(host_palette+0x6e0,data_020b4728,32));
    check_resource("/Duel2D/operating.LZ5bg",extended_obj[1]+0x600,512,28);
    func_ov002_0229f57c(menu);
    CHECK(!trigger_failed() && duel_live_bytes(0)==before);
    CHECK(!memcmp(host_palette+0x400,data_020b4728,32));
    check_resource("/duel2d/text_color.LZ5bg",extended_obj[1]+0xc00,512,28);
    puts("Duel graphics: 4 original loaders, palette banks, tiles and heap OK");
}
static int verify_duel_init(void) {
    extern int duel_script_data_load(const char *);
    extern const void *duel_command_ref(const void *);
    extern unsigned char duel_commands[];
    CHECK(!duel_script_data_load("duel-records.bin"));
    CHECK(duel_script_data_load("duel-commands.bin"));
    CHECK(!duel_command_ref(duel_commands) && !duel_command_ref(host_io));
    puts("Duel ScriptPart headers and indexed operands OK");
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
    verify_graphics_loaders();
    puts("Duel step 0, objects, textures, script and 4 VBlank transfers OK");
    return 1;
}

/* Exercise the real allocator with both EUR scripts, in isolation. No
 * scripted object is updated or released by this end-of-process probe. */
static void verify_script_pool(void) {
    typedef struct { const void *commands; unsigned kind; } Part;
    extern const Part *duel_script_parts(unsigned,unsigned *);
    extern int func_02024430(int),duel_card_pool_ready(void);
    extern void *func_02024574(const void *);
    extern int func_02023f7c(int),func_02023fec(void),duel_light_ready(void *),func_020240a0(void *);
    extern void *func_02024024(const void *);
    unsigned parts_count;
    const Part *header=duel_script_parts(0,&parts_count);
    CHECK(header && parts_count==67 && header[1].kind==2);
    int before=duel_live_bytes(0);
    CHECK(func_02023f7c(1));
    void *light=func_02024024(header[1].commands);
    CHECK(light && duel_light_ready(light) && !func_02024024(header[1].commands));
    const void *pc;
    memcpy(&pc,light,sizeof pc);
    CHECK(pc==header[1].commands && func_020240a0(light) && !func_020240a0(light));
    CHECK(func_02024024(header[1].commands)==light && duel_light_ready(light));
    CHECK(func_02023fec() && duel_live_bytes(0)==before);
    puts("Duel four light vectors, PC identity, release and reuse OK");
    CHECK(func_02024430(112)==1 && duel_card_pool_ready());
    const void *commands[112],*slots[112];
    unsigned used=0;
    for(unsigned i=0;i<2;i++) {
        unsigned n;
        const Part *parts=duel_script_parts(i,&n);
        CHECK(parts && n==(i?12:67));
        for(unsigned j=0;j<n;j++) if(parts[j].kind==3) {
            CHECK(used<112 && parts[j].commands);
            commands[used]=parts[j].commands;
            slots[used]=func_02024574(commands[used]);
            CHECK(slots[used]);
            used++;
        }
    }
    CHECK(used==77);
    for(;used<112;used++) {
        commands[used]=commands[used-77];
        slots[used]=func_02024574(commands[used]);
        CHECK(slots[used]);
    }
    CHECK(!func_02024574(commands[0]));
    for(unsigned i=0;i<112;i++) {
        const void *pc;
        memcpy(&pc,slots[i],sizeof pc);
        CHECK(pc==commands[i]);
        for(unsigned j=0;j<i;j++) CHECK(slots[i]!=slots[j]);
    }
    puts("Duel 77 card commands, 112 independent PC slots and overflow OK");
}
