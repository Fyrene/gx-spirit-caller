#include "../../../../../pc/field_draw.h"
#include "../../../../../pc/script_request.h"
static int duel_pending_matches(unsigned i,void *arg,int a,int b,const char *name)
{
    const Request *r=duel_pending(i);
    if (!r) return !arg;
    printf("request %u %x %x %s %d\n",i,r->a,r->b,(const char *)r->name,r->arg==arg);
    return r->type==0 && r->arg==arg && r->a==a && r->b==b &&
        !strcmp((const char *)r->name,name) && r->callback!=0;
}
#include "../../../../../pc/board_message.h"
/* The isolated probe has no scanline clock. Exercise both original
 * upload providers to exhaustion, as in the unrestricted main loop. */
static int finish_model_uploads(void)
{
    extern int TextureVram_ProcessUpload(void),Object3d_UploadAdjustedPalette(void);
    int transfers = 0;
    while (TextureVram_ProcessUpload() || Object3d_UploadAdjustedPalette()) CHECK(++transfers <= 512);
    return transfers;
}
static int step_board_scripts(void *slots)
{
    extern int ScriptPlayer_Update(void);
    extern void Object3d_Update(void);
    pc_collect_effects(slots);
    CHECK(ScriptPlayer_Update());
    Object3d_Update();
    return finish_model_uploads();
}
static int record_board_sound(int id, int channel, int volume, int flags)
{
    printf("sound request %d %d %d %d\n",id,channel,volume,flags);
    return 1;
}
static void step_choice_controls(unsigned short held) {
    extern void duel_keys_update(unsigned short),duel_tick_timer(void);
    extern void Ov002_UpdateBoard(void *),Ov002_UpdateActionMenu(void *);
    extern void Ov002_UpdateDuelStatus(unsigned char *);
    extern unsigned char gOv002_BoardView[],gOv002_DuelStatus[];
    extern int gOv002_ActionMenu[];
    duel_keys_update(held);
    duel_tick_timer();
    Ov002_UpdateBoard(gOv002_BoardView);
    Ov002_UpdateActionMenu(gOv002_ActionMenu);
    Ov002_UpdateDuelStatus(gOv002_DuelStatus);
}

static void check_archives(void) {
    extern void *duel_file_load(const char *,int,int);
    extern void duel_free(void *);
    extern size_t duel_block_length(const void *);
    extern const void *duel_arc_member(void *,size_t,const char *,size_t *);
    char path[64],member[136],previous[64]={0};
    extern int duel_live_bytes(unsigned),duel_model_check(const void *,size_t);
    extern void *duel_model_open(const void *,size_t);
    extern int check_pose(char *,size_t),check_material(char *,size_t),
        check_color(char *,size_t),check_texture(char *,size_t);
    unsigned pose=0,material=0,color=0,texture=0;
    extern void duel_model_close(void *);
    extern int duel_check_transfers(void *,void *);
    unsigned transfers=0,total=0;
    int baseline=duel_live_bytes(0);
    unsigned size,crc,files=0,archives=0,models=0;
    void *buf=NULL;
    FILE *f=fopen("archive-check.txt","r");
    CHECK(f);
    while(fscanf(f,"%63s %135s %u %x",path,member,&size,&crc)==4) {
        if(strcmp(previous,path)) {
            if(buf) duel_free(buf);
            strcpy(previous,path);
            buf=duel_file_load(path,4,0);
            CHECK(buf);
            archives++;
        }
        size_t length=duel_block_length(buf),n;
        CHECK(length>16 && !duel_arc_member(buf,length-1,member,&n));
        CHECK(!duel_arc_member(buf,length,"ARC:/missing.file",&n));
        const unsigned char *p=duel_arc_member(buf,length,member,&n);
        CHECK(p && size==n);
        unsigned actual=~0u;
        for(size_t i=0;i<n;i++) {
            actual^=p[i];
            for(unsigned j=0;j<8;j++) actual=(actual>>1)^((0u-(actual&1))&0xedb88320u);
        }
        CHECK(~actual==crc);
        if(n>=4 && !memcmp(p,"YIMD",4)) {
            CHECK(!duel_model_open(p,95));
            if(!duel_model_check(p,n)) { fprintf(stderr,"Bad model %s %s\n",path,member); exit(1); }
            if(p[0x48] || p[0x50]) {
                void *first=duel_model_open(p,n),*second=duel_model_open(p,n);
                CHECK(first && second && first!=second);
                int moved=duel_check_transfers(first,second);
                if(moved<=0) { fprintf(stderr,"transfer failure %s\n",path); exit(1); }
                total+=moved;

                transfers++;
                duel_model_close(second);
                duel_model_close(first);
            }
            if(!strcmp(path,"/effect/f0001.narc.LZ") || !strcmp(path,"/effect/due_bg.narc.LZ")) {
                extern int duel_check_object(void *);
                CHECK(duel_check_object(duel_model_open(p,n)));
            }
            models++;
        } else {
            CHECK(n>=8 && !duel_model_open(p,n));
            char *data=(char *)p;
            if(!memcmp(p,"YICA",4)) { CHECK(check_pose(data,n)); pose++; }
            else if(!memcmp(p,"YITA",4)) { CHECK(check_texture(data,n)); texture++; }
            else if(!memcmp(p,"YIMA",4) && p[6]==0x67 && p[7]==0x9f) {
                CHECK(check_material(data,n)); material++;
            } else {
                CHECK(!memcmp(p,"YIMA",4) && p[6]==0x68 && p[7]==0x9f);
                CHECK(check_color(data,n)); color++;
            }
        }
        files++;
    }
    CHECK(feof(f) && !ferror(f) && !fclose(f));
    if(buf) duel_free(buf);
    printf("%u texture transfers across %u models with cached reuse\n",total,transfers);
    CHECK(transfers==354 && archives==362 && files==918 && models==362);
    CHECK(pose==261 && texture==74 && material==189 && color==32);
    CHECK(duel_live_bytes(0)==baseline);
    puts("556 native animation imports across four readers OK");
    puts("362 native YIMD imports, tables and releases OK");
    puts("362 EUR NARC archives and 918 named model and animation payloads OK");
}
/* The offline route has just requested module 2. Use the existing owner. */
extern int duel_start(void),duel_player_ready(void),duel_texture_ready(void),duel_object_ready(void);
extern void *duelPictureIndex;
extern unsigned char gOv002_DuelScene[];
extern unsigned char host_io[];
extern void host_scanout(void);
extern unsigned char host_sub_bg_ext[],extended_obj[2][8192],host_palette[],host_vram[];
extern int gOv002_DuelBanner[],gOv002_ActionMenu[];
extern unsigned char gOv002_CardInfo[],data_020b4728[];
extern void Ov002_InitDuelBanners(int *),Ov002_InitCardInfoGraphics(void *);
extern void Ov002_InitActionMenu(void *),Ov002_InitDialogGraphics(void *);
extern int trigger_failed(void),duel_live_bytes(unsigned);
extern void *func_02006c0c(const char *,int,int);
static void check_resource(const char *name,const void *dest,unsigned bytes,unsigned skip) {
    const unsigned char *file=func_02006c0c(name,4,0);
    CHECK(file && !memcmp(file+skip,dest,bytes));
}
static void verify_graphics_loaders(void) {
    /* Local storage only. The Menu constructor has not been bound yet. */
    _Alignas(8) int menu[0x208/4]={0};
    int before=duel_live_bytes(0);
    Ov002_InitDuelBanners(gOv002_DuelBanner);
    CHECK(!trigger_failed());
    check_resource("/duel2d/phase_dp.LZ5bg",host_sub_bg_ext+0x4200,512,28);
    check_resource("/duel2d/phase_dp.LZ5bg",host_sub_bg_ext+0x6200,512,28);
    check_resource("/duel2d/MOBJ/ud_e_act.LZ5bg",extended_obj[1]+0xe00,508,28);
    Ov002_InitCardInfoGraphics(gOv002_CardInfo);
    CHECK(!trigger_failed());
    check_resource("/Duel2D/num_font0.LZ5bg",host_vram+0x80000+0x2440,896,16+524+28+28);
    check_resource("/Duel2D/info_icons.LZ5bg",host_vram+0x80000+0x2240,512,16+524+28+16);
    Ov002_InitActionMenu(gOv002_ActionMenu);
    CHECK(!trigger_failed() && gOv002_ActionMenu[11]==-1);
    CHECK(!memcmp(host_palette+0x6e0,data_020b4728,32));
    check_resource("/Duel2D/operating.LZ5bg",extended_obj[1]+0x600,512,28);
    Ov002_InitDialogGraphics(menu);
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
    unsigned char before_vblank[64];
    memcpy(before_vblank,gOv002_DuelScene+0x88,64);
    for(unsigned i=0;i<4;i++) {
        unsigned words[]={0x101+i,0x212+i,0x323+i,0x434+i};
        memcpy(gOv002_DuelScene+0x88+i*16,words,16);
    }
    host_scanout();
    for(unsigned i=0;i<4;i++) {
        unsigned words[]={0x101+i,0x212+i,0x323+i,0x434+i};
        unsigned pos=0x20+(i/2)*4096+(i%2)*16;
        CHECK(!memcmp(host_io+pos,words,16));
        words[0]=0;
        CHECK(!memcmp(gOv002_DuelScene+0x88+i*16,words,16));
    }
    memcpy(gOv002_DuelScene+0x88,before_vblank,64);
    extern int duel_camera_check(void);
    CHECK(duel_camera_check());
    puts("Duel two camera owners, orthographic callback and matrix copy OK");
    verify_graphics_loaders();
    puts("Duel step 0, objects, textures, script and 4 VBlank transfers OK");
    return 1;
}

/* Exercise the real allocator with both EUR scripts, in isolation. No
 * manual release of live objects or entry into the duel scene loop. */
static void verify_script_pool(void) {
    typedef struct { const void *commands; unsigned kind; } Part;
    extern const Part *duel_script_parts(unsigned,unsigned *);
    extern int Script_InitModelPool(int),duel_card_pool_ready(void);
    extern void *Script_CreateModel(const void *);
    extern int Script_InitLightPool(int),Script_FreeLightPool(void),duel_light_ready(void *),Script_ReleaseLightSet(void *);
    extern void *Script_CreateLightSet(const void *);
    unsigned parts_count;
    const Part *header=duel_script_parts(0,&parts_count);
    CHECK(header && parts_count==67 && header[1].kind==2);
    int before=duel_live_bytes(0);
    CHECK(Script_InitLightPool(1));
    void *light=Script_CreateLightSet(header[1].commands);
    CHECK(light && duel_light_ready(light) && !Script_CreateLightSet(header[1].commands));
    const void *pc;
    memcpy(&pc,light,sizeof pc);
    CHECK(pc==header[1].commands && Script_ReleaseLightSet(light) && !Script_ReleaseLightSet(light));
    CHECK(Script_CreateLightSet(header[1].commands)==light && duel_light_ready(light));
    CHECK(Script_FreeLightPool() && duel_live_bytes(0)==before);
    puts("Duel four light vectors, PC identity, release and reuse OK");
    extern void *Script_Open(unsigned *),*duel_script_entry(unsigned,unsigned);
    extern unsigned *duel_script_header(unsigned);
    extern int Script_Start(void *);
    unsigned unknown=0xf1000000;
    CHECK(!Script_Open(&unknown) && !Script_Start(NULL));
    extern int duel_display_check(void);
    extern int duel_next(void),duel_boot_index(void);
    fflush(stdout);
    int replay=getenv("GX_TEST_QUEUE")!=NULL;
    if (replay) {
        extern unsigned char gSharedState_DuelInfo[];
        if(getenv("GX_TEST_GROUPS") && getenv("GX_TEST_FIELD")) {
            FILE *field=fopen("duel-field.bin","rb");
            CHECK(field && fread((char *)&data_021040ac+0xb84,4,1,field)==1);
            CHECK(fgetc(field)==EOF && !fclose(field));
        }
        FILE *setup=fopen(getenv("GX_TEST_MATCHED")?"matched-counter.bin":"duel-start.bin","rb");
        CHECK(setup && fread(gSharedState_DuelInfo,1,556,setup)==556);
        CHECK(fread((char *)&data_02104f4c+4,1,4,setup)==4);
        CHECK(fgetc(setup)==EOF && !fclose(setup));
    }
    CHECK(duel_next()==replay && duel_boot_index()==1+replay && duel_next()==-1);
    extern unsigned char gOv002_BoardView[],gOv002_PhaseBar[];
    extern void Ov002_LoadDuelField(void *);
    extern int gManualSort,gDepthBufferW;
    CHECK(gManualSort==1 && gDepthBufferW==1);
    if (!replay) CHECK(host_io[0x245]==0x82 && host_io[0x246]==0x8a);
    if (!replay) Ov002_LoadDuelField(gOv002_BoardView);
    CHECK(!trigger_failed() && (host_io[0x1001]&3)==3);
    puts("Duel RAM map buffers and both field layers loaded");
    extern void Ov002_StartDuelBannerMode(int *,unsigned,int);
    extern unsigned char gOv002_DuelEffects[];
    if (!replay) Ov002_StartDuelBannerMode(gOv002_DuelBanner,1,0);
    CHECK(!trigger_failed() && gOv002_DuelBanner[0]==2);
    int mode;
    memcpy(&mode,gOv002_DuelEffects+0xc54+8,4);
    CHECK(host_io[0x245]==0x81 && host_io[0x246]==0x89);
    CHECK(mode==26 && (host_io[0]&7)==5 && (host_io[0x1000]&7)==5);
    puts("Duel offline banner 1 to 2, mode 26 and two engines OK");
    extern void duel_test_slider(int);
    extern int NNS_G2dGetOamManagerOamCapacity(void *);
    extern unsigned char gOv002_BoardOamManager[];
    for (int i=0;i<8;i++) {
        unsigned char *item=gOv002_BoardView+0x280+i*44;
        extern int Ov002_GetPileCount(int,int);
        int count=replay ? Ov002_GetPileCount(i/4,12+i%4) : 0;
        CHECK((item[40]&63)==(i/4+2*(12+i%4)));
        CHECK(item[42]+256*item[43]==count && *item==(count>0) && item[20]==(count>1));
    }
    CHECK(gOv002_PhaseBar[4]==7);
    int capacity=NNS_G2dGetOamManagerOamCapacity(gOv002_BoardOamManager);
    duel_test_slider(0);
    CHECK(NNS_G2dGetOamManagerOamCapacity(gOv002_BoardOamManager)==capacity);
    duel_test_slider(1);
    CHECK(NNS_G2dGetOamManagerOamCapacity(gOv002_BoardOamManager)==capacity-3);
    puts("Duel eight board items and C++ slider virtual draw OK");
    CHECK(!trigger_failed() && duel_display_check() && duel_card_pool_ready());
    extern unsigned char host_tex_palette[];
    check_resource("/duel3d/monmini.5pl",host_tex_palette+11264,512,28);
    CHECK(host_io[0x244]==0x83);
    puts("Duel 022b5590, 69 shared paths and 512-byte texture palette OK");
    CHECK(duel_light_ready(duel_script_entry(0,1)));
    const void *commands[112],*slots[112];
    unsigned used=0;
    for(unsigned i=0;i<2;i++) {
        unsigned n;
        const Part *parts=duel_script_parts(i,&n);
        CHECK(parts && n==(i?12:67));
        for(unsigned j=0;j<n;j++) {
            const void *entry=duel_script_entry(i,j);
            CHECK(entry);
            memcpy(&pc,entry,sizeof pc);
            CHECK(pc==parts[j].commands);
            if(parts[j].kind!=3) continue;
            CHECK(used<112 && parts[j].commands);
            commands[used]=parts[j].commands;
            slots[used]=entry;
            CHECK(slots[used]);
            used++;
        }
    }
    extern int duel_check_input_contracts(void);
    CHECK(used==77 && duel_check_input_contracts());
    if(getenv("GX_TEST_GROUPS")) {
        extern int ScriptPlayer_Update(void),TextureVram_ProcessUpload(void),Script_ReleaseModel(void *);
        extern void Object3d_Update(void);
        extern int duel_probe_model(void *,int *,int *,int *,int *);
        int start=duel_live_bytes(0);
        for(int t=0;t<3;t++) {
            extern void duel_probe_pile_counts(void);
            if(getenv("GX_TEST_FIELD")) duel_probe_pile_counts();
            CHECK(ScriptPlayer_Update());
            Object3d_Update();
            extern int ScriptPlayer_Draw(void),Object3d_UploadAdjustedPalette(void);
            extern const int *camera_projection(void),*camera_view(void);
            extern int *Object3d_GetView(int);
            extern int gScriptCameraMatrix[];
            extern unsigned char gScriptShared[];
            CHECK(ScriptPlayer_Draw());
            int *view=Object3d_GetView(0);
            CHECK(!memcmp(view,camera_view(),48) && !memcmp(view+12,view,48));
            CHECK(!memcmp(gScriptCameraMatrix,gScriptShared+0x3478,48));
            CHECK(camera_projection()[0] && camera_projection()[5] && camera_projection()[11]==-4096);
            for(unsigned j=0;j<9;j++) CHECK(gScriptCameraMatrix[j]==view[j%3*3+j/3]);
            extern void Object3d_Draw(void),duel_observe_gx(void);
            extern unsigned duel_finish_scene(unsigned *);
            duel_observe_gx();
            Object3d_Draw();
            unsigned bytes,lists=duel_finish_scene(&bytes);
            fprintf(stderr,"group tick %d scene lists %u bytes %u\n",t,lists,bytes);
            if(getenv("GX_TEST_FIELD")) CHECK(lists==(t?54:0) && bytes==(t?36324:0));
            else CHECK(lists==(t?25:0) && bytes==(t?49204:0));
            extern void duel_trace_models(unsigned);
            duel_trace_models(t);
            int transfers=finish_model_uploads();
            int models=0,shared=0,borrowed=0,animated=0,pending=0;
            for(unsigned i=0;i<used;i++)
                models+=duel_probe_model((void *)slots[i],&shared,&borrowed,&animated,&pending);
            if(getenv("GX_TEST_FIELD")) {
                CHECK(models==12 && shared==9 && borrowed==7 && animated==2);
                CHECK(!pending && transfers==(t?0:9));
            } else {
                CHECK(models==11 && shared==8 && borrowed==7 && animated==1);
                CHECK(!pending && transfers==(t?0:9));
            }
            fprintf(stderr,"group tick %d models %d shared %d borrowed %d animated %d pending %d uploads %d\n",
                    t,models,shared,borrowed,animated,pending,transfers);
        }
        extern int duel_probe_palette(void *);
        int palettes=0;
        for(unsigned i=0;i<used;i++) palettes+=duel_probe_palette((void *)slots[i]);
        CHECK(palettes==3);
        fprintf(stderr,"group tick palette owners %d\n",palettes);
        for(int i=used-1;i>=0;i--) CHECK(Script_ReleaseModel((void *)slots[i]));
        for(int i=0;i<3;i++) Object3d_Update();
        CHECK(duel_live_bytes(0)==start);
        fprintf(stderr,"group tick cleanup %d\n",duel_live_bytes(0)-start);
        return;
    }
    {
        extern int Script_ResetCamera(void *);
        _Alignas(8) unsigned char camera[248+8];
        memset(camera,0x5a,sizeof camera);
        CHECK(Script_ResetCamera(camera));
        for(unsigned i=0;i<144;i++) CHECK(camera[i]==0x5a);
        for(unsigned i=248;i<sizeof camera;i++) CHECK(camera[i]==0x5a);
        for(unsigned i=0;i<3;i++) {
            short id;
            memcpy(&id,camera+204+i*16,sizeof id);
            CHECK(id==-1 && !(camera[207+i*16]&1));
        }
    }
    {
        extern int Script_UpdateLights(void *);
        void *entry=duel_script_entry(0,1);
        for(int tick=0;tick<3;tick++) {
            CHECK(Script_UpdateLights(entry));
            unsigned *at;
            int timer;
            memcpy(&at,entry,sizeof at);
            memcpy(&timer,(char *)entry+sizeof at,sizeof timer);
            printf("light tick %d wait %08x timer %d\n",tick,*at,timer);
            CHECK((*at>>24)==0xf2 && timer==1);
        }
    }
    puts("Duel Script_Open / Start, all 79 entries in both scripts OK");
    extern void Ov002_AnimateOpeningBanner(int *);
    extern unsigned char gOv002_DuelStatus[];
    extern void Ov002_UpdateDuelStatus(unsigned char *);
    extern int Ov002_IsDuelStatusBusy(void *);
    extern int Ov002_RunDuelStep(void),duel_core_step(void),Ov002_UpdateDuelStartDelay(char *);
    extern unsigned char gOv002_CommandQueue[],gOv002_Duel[];
    const unsigned char *queue=gOv002_CommandQueue,*display=gOv002_DuelEffects+8;
    const unsigned char *board=(unsigned char *)gOv002_DuelBanner,*duel=gOv002_Duel;
    const unsigned char *snapshot[]={queue,queue+4,queue+0x808,queue+0x80c,queue+0x810,
        duel+0x1d88,display+0xc54,display+0xc60,display+0xc64,board,board+8,
        duel+12,duel+16,duel+0x868+12,duel+0x868+16,duel+0x120,duel+0x260,
        display+0xc5c,display+0xc8c,display+0xc90,display+0xc94,
        display+0xc98,display+0xc9c,display+0xca0};
    unsigned queued[6];
    if (replay) {
        memcpy(queued,gOv002_CommandQueue+8,24);
        CHECK(queued[0]==1 && (queued[2]&4095)==85 && (queued[4]&4095)==85);
    }
    for(int tick=1;tick<=104;tick++) {
        if (replay) {
            CHECK(Ov002_UpdateDuelStartDelay((char *)gOv002_DuelEffects+8)==1);
            CHECK(Ov002_RunDuelStep()==0 && duel_core_step()==0);
            CHECK(!memcmp(gOv002_CommandQueue,queued,24));
            CHECK(gOv002_CommandQueue[0x808]==2 && gOv002_CommandQueue[0x80c]==1);
            CHECK(gOv002_CommandQueue[0x810]==1 && gOv002_Duel[0x1d88]==1);
        }
        Ov002_AnimateOpeningBanner(gOv002_DuelBanner);
        Ov002_UpdateDuelStatus(gOv002_DuelStatus);
        CHECK(!trigger_failed() && gOv002_DuelBanner[2]==tick);
        CHECK(gOv002_DuelBanner[0]==(tick<104?2:0));
        for(int latch=0;latch<2;latch++) {
            if (latch) host_scanout();
            if (!getenv("GX_BANNER_TRACE")) continue;
            printf("%s %d",latch?"latched":"banner",tick);
            for(int j=0;j<16;j++) {
                unsigned v;
                memcpy(&v,gOv002_DuelScene+0x88+4*j,4);
                printf(" %u",v);
            }
            puts("");
        }
    }
    CHECK(gOv002_DuelStatus[0]==1 && gOv002_DuelStatus[4]==1);
    if (replay) {
        int advances=104;
        while (++advances<160) {
            int busy=Ov002_UpdateDuelStartDelay((char *)gOv002_DuelEffects+8);
            CHECK(Ov002_RunDuelStep()==0 && duel_core_step()==0);
            CHECK(gOv002_CommandQueue[0x80c]==busy);
            Ov002_UpdateDuelStatus(gOv002_DuelStatus);
            if (!busy) break;
        }
        CHECK(advances==152 && !gOv002_Duel[0x1d88]);
        CHECK(!memcmp(gOv002_CommandQueue+8,queued+2,16));
        puts("Duel command 1 released by mode 26 after 152 updates, two draws pending");
        unsigned player=queued[2]>>15;
        CHECK(player<2);
        unsigned char *row=gOv002_Duel+player*0x868;
        unsigned top,second,n;
        memcpy(&top,row+0x260,4);
        memcpy(&second,row+0x264,4);
        memcpy(&n,row+16,4);
        CHECK(n==40 && !row[12]);
        CHECK(Ov002_RunDuelStep()==0 && duel_core_step()==0 && gOv002_CommandQueue[0x810]==1);
        CHECK(Ov002_RunDuelStep()==0 && duel_core_step()==0 && gOv002_CommandQueue[0x810]==2);
        CHECK(!memcmp(row+0x120,&top,4) && !memcmp(row+0x260,&second,4));
        CHECK(row[12]==1 && row[16]==n-1 && gOv002_CommandQueue[0x808]==1);
        memcpy(&mode,gOv002_DuelEffects+0xc54+8,4);
        CHECK(mode==12 && !trigger_failed());
        printf("first-draw");
        for (unsigned i=0;i<sizeof snapshot/sizeof *snapshot;i++) {
            unsigned v;
            memcpy(&v,snapshot[i],4);
            printf(" %u",v);
        }
        puts("");
        printf("Duel first draw player %u card %u mode %d\n",player,top,mode);
    }
    puts("Duel 104 original banner updates and HUD handoff OK");
    if (replay) {
        extern int Ov002_UpdateCardMoveEffect(char *);
        extern unsigned char gOv002_SpriteEffects[];
        extern void *Script_FindObject(void *,int,int);
        CHECK(!Ov002_UpdateCardMoveEffect((char *)gOv002_DuelEffects));
        void *slot;
        memcpy(&slot,gOv002_SpriteEffects,sizeof slot);
        CHECK(slot && gOv002_SpriteEffects[8]==0x49);
        unsigned count;
        const Part *parts=duel_script_parts(2+0x49,&count);
        CHECK(parts && count==2);
        for (unsigned i=0;i<count;i++) {
            unsigned char *card=Script_FindObject(slot,3,i);
            CHECK(card && parts[i].kind==3);
            memcpy(&pc,card,sizeof pc);
            CHECK(pc==parts[i].commands);
            for(unsigned j=0;j<6;j++) {
                int v;
                unsigned short actual;
                memcpy(&v,gOv002_DuelEffects+8+0xc8c+j*4,4);
                memcpy(&actual,card+12+2*(3+j),2);
                CHECK(actual==(unsigned short)v);
            }
            commands[used]=pc;
            slots[used++]=card;
        }
        CHECK(!Script_FindObject(slot,3,2));
        puts("Effect 73 original slot, two objects and twelve position values OK");
        /* Isolate the original pending-command and hand motion providers.
         * Check release by their state, without assigning a frame deadline
         * as an input to the game. A full player must execute the scripts. */
        extern void Ov002_UpdateHandView(void *);
        extern void Ov002_UpdatePileView(void *);
        unsigned char *row=gOv002_Duel;
        unsigned hand=row[12];
        for(unsigned update=1;update<=64 && gOv002_CommandQueue[0x80c];update++) {
            for(int side=0;side<2;side++) {
                Ov002_UpdateHandView(gOv002_BoardView+0x3e0+side*0xcc);
                for(int pile=0;pile<4;pile++)
                    Ov002_UpdatePileView(gOv002_BoardView+0x280+side*0xb0+pile*44);
            }
            memcpy(&mode,gOv002_DuelEffects+8+0xc54,4);
            if(mode==12) {
                CHECK(!Ov002_UpdateCardMoveEffect((char *)gOv002_DuelEffects));
                memcpy(&slot,gOv002_SpriteEffects+16*(hand-1),sizeof slot);
                CHECK(slot && gOv002_SpriteEffects[16*(hand-1)+8]==0x49);
                for (unsigned i=0;i<2;i++) {
                    CHECK(used<112);
                    slots[used]=Script_FindObject(slot,3,i);
                    CHECK(slots[used]);
                    commands[used++]=parts[i].commands;
                }
            } else CHECK(!mode);
            unsigned top;
            memcpy(&top,row+0x260,4);
            CHECK(Ov002_RunDuelStep()==0 && duel_core_step()==0);

            Ov002_UpdateDuelStatus(gOv002_DuelStatus);
            if(row[12]!=hand) {
                CHECK(row[12]==hand+1 && !memcmp(row+0x120+4*hand,&top,4));
                hand++;
                CHECK(row[16]==40-hand);
                printf("opening %u %u %u %u\n",update,hand,row[16],top);
            }
        }
        CHECK(hand==5 && used==87 && !gOv002_CommandQueue[0x80c]);
        CHECK(gOv002_CommandQueue[0x808]==1 && !gOv002_Duel[0x1d88]);
        puts("Opening hand, five original effects and pending opponent command OK");
    }
    for(;used<112;used++) {
        commands[used]=commands[used-77];
        slots[used]=Script_CreateModel(commands[used]);
        CHECK(slots[used]);
    }
    CHECK(!Script_CreateModel(commands[0]));
    for(unsigned i=0;i<112;i++) {
        const void *pc;
        memcpy(&pc,slots[i],sizeof pc);
        CHECK(pc==commands[i]);
        for(unsigned j=0;j<i;j++) CHECK(slots[i]!=slots[j]);
    }
    if (replay) {
        extern int ScriptObject_RunCommand(void *),ScriptObject_GetValue(void *,int);
        for(unsigned i=77;i<87;i++) {
            const unsigned *pc,*start=commands[i];
            CHECK(start[0]==0xf5220043u+((i-77)&1) && start[1]==0x41000003u);
            CHECK(!ScriptObject_RunCommand(slots[i]));
            memcpy(&pc,slots[i],sizeof pc);
            CHECK(pc==start+1 && ScriptObject_GetValue(slots[i],2)==(int)(start[0]&65535));
        }
        extern int duel_active_scripts(void);
        extern unsigned char gOv002_SpriteEffects[];
        extern void *duel_path_at(unsigned);
        CHECK(duel_active_scripts()==7);
        CHECK(step_board_scripts(gOv002_SpriteEffects)==9);
        for(unsigned i=77;i<87;i++) {
            unsigned *at;
            memcpy(&at,slots[i],sizeof at);
            CHECK(*at==0xf2000004);
        }
        for(unsigned i=0;i<2;i++)
            CHECK(duel_pending_matches(i,(void *)slots[85+i],0x5800+0x400*i,0x2a00,duel_path_at(67+i)));
        CHECK(duel_pending_matches(2,NULL,0,0,NULL));
        for(unsigned i=1;i<=8;i++) {
            CHECK(step_board_scripts(gOv002_SpriteEffects)==0);
            printf("group tick %u %d\n",i,duel_active_scripts());
        }
        CHECK(duel_active_scripts()==2);
        for(unsigned i=0;i<5;i++) {
            void *active;
            memcpy(&active,gOv002_SpriteEffects+16*i,sizeof active);
            CHECK(!active && !gOv002_SpriteEffects[16*i+8]);
        }
        puts("Original group update, deferred card motion and automatic closure OK");
        extern void Ov002_UpdateHandView(void *),Ov002_UpdatePileView(void *);
        extern int Ov002_UpdateCardMoveEffect(char *);
        unsigned char *opponent=gOv002_Duel+0x868;
        CHECK(!opponent[12] && opponent[16]==64);
        unsigned started=0;
        for(unsigned tick=1;tick<=64;tick++) {
            for(int side=0;side<2;side++) {
                Ov002_UpdateHandView(gOv002_BoardView+0x3e0+side*0xcc);
                for(int pile=0;pile<4;pile++)
                    Ov002_UpdatePileView(gOv002_BoardView+0x280+side*0xb0+pile*44);
            }
            memcpy(&mode,gOv002_DuelEffects+8+0xc54,4);
            if(mode==12) {
                CHECK(!Ov002_UpdateCardMoveEffect((char *)gOv002_DuelEffects));
                started++;
            } else CHECK(!mode);
            step_board_scripts(gOv002_SpriteEffects);
            unsigned hand=opponent[12],card;
            memcpy(&card,opponent+0x260,4);
            if(gOv002_CommandQueue[0x808] || gOv002_CommandQueue[0x80c])
                CHECK(Ov002_RunDuelStep()==0);

            Ov002_UpdateDuelStatus(gOv002_DuelStatus);
            if(opponent[12]!=hand) {
                unsigned id;
                memcpy(&id,gOv002_DuelEffects+8+0xc5c,4);
                CHECK(opponent[12]==hand+1 && !memcmp(opponent+0x120+4*hand,&card,4));
                printf("rival %u %u %u %u\n",tick,opponent[12],opponent[16],id);
            }
            if(!gOv002_CommandQueue[0x808] && !gOv002_CommandQueue[0x80c] &&
                duel_active_scripts()==2) break;
        }
        CHECK(started==5 && opponent[12]==5 && opponent[16]==59);
        CHECK(duel_active_scripts()==2 && !gOv002_CommandQueue[0x80c]);
        unsigned step_state;
        memcpy(&step_state,gOv002_Duel+0x1d20,4);
        CHECK(duel_core_step()==1 && !step_state);
        extern unsigned Script_GetFrame(void);
        printf("core %u",Script_GetFrame());
        const unsigned fields[]={0x1d18,0x1d20,0x1d88,12,16,0x874,0x878,0x808,0x80c};
        for(unsigned j=0;j<9;j++) {
            unsigned value;
            memcpy(&value,(j<7?gOv002_Duel:gOv002_CommandQueue)+fields[j],4);
            printf(" %u",value);
        }
        puts("");
        puts("Original core advanced from step zero to one on opening queue release");
        unsigned life[2];
        memcpy(life,gOv002_DuelStatus+0x24,sizeof life);
        CHECK(life[0]==8000 && life[1]==8000 && !Ov002_IsDuelStatusBusy(gOv002_DuelStatus));
        for(unsigned phase=1; phase<=2;phase++) {
            CHECK(!Ov002_RunDuelStep());
            printf("turn %u",phase);
            for(unsigned j=0;j<9;j++) {
                unsigned value;
                memcpy(&value,(j<7?gOv002_Duel:gOv002_CommandQueue)+fields[j],4);
                printf(" %u",value);
            }
            puts("");
            unsigned turn_step;
            memcpy(&turn_step,gOv002_Duel+0x1d1c,4);
            memcpy(&step_state,gOv002_Duel+0x1d20,4);
            CHECK(duel_core_step()==1 && step_state==2-phase && turn_step==phase-1);
            CHECK(gOv002_CommandQueue[0x808]==2-phase);
            if(phase==1) CHECK(gOv002_CommandQueue[8]==2);
            Ov002_UpdateDuelStatus(gOv002_DuelStatus);
        }
        extern void duel_tick_timer(void);
        extern void Ov002_UpdateDuelBanner(int *);
        extern unsigned char gOv002_DuelSpriteOamManager[];
        extern void NNS_G2dApplyOamManagerToHW(void *);
        extern void NNS_G2dResetOamManagerBuffer(void *);
        for(unsigned tick=1;tick<90;tick++) {
            duel_tick_timer();
            CHECK(!Ov002_RunDuelStep());
            unsigned head[2],substate;
            memcpy(head,gOv002_CommandQueue,sizeof head);
            memcpy(&substate,gOv002_CommandQueue+0x810,4);
            printf("phase %u %u %u %u %d %d",tick,head[0],head[1],substate,
                   gOv002_DuelBanner[0],gOv002_DuelBanner[2]);
            for(unsigned j=0;j<9;j++) {
                unsigned value;
                memcpy(&value,(j<7?gOv002_Duel:gOv002_CommandQueue)+fields[j],4);
                printf(" %u",value);
            }
            puts("");
            if(tick==1) CHECK(gOv002_CommandQueue[8]==12 && gOv002_CommandQueue[16]==40);
            if(tick==2) CHECK(gOv002_DuelBanner[0]==3);
            Ov002_UpdateDuelBanner(gOv002_DuelBanner);
            Ov002_UpdateDuelStatus(gOv002_DuelStatus);
            memcpy(&step_state,gOv002_Duel+0x1d20,4);
            if(step_state==5) break;
        }
        CHECK(step_state==5 && gOv002_Duel[0x1d48]==1);
        CHECK(!gOv002_Duel[0x1d4c] && !gOv002_Duel[0x1d50]);
        duel_tick_timer();
        CHECK(!Ov002_RunDuelStep());
        CHECK(gOv002_Duel[0x1d4c]==1 && (gOv002_ActionMenu[0]&0xffff)==1);
        extern unsigned char gKeys[];
        unsigned key_tick=getenv("GX_TEST_DELAY_KEY")?28:21;
        for(unsigned t=1;t<=50;t++) {
            step_choice_controls(t==key_tick);
            CHECK(!Ov002_RunDuelStep());
            printf("choice %u",t);
            const unsigned offsets[]={0x1d20,0x1d48,0x1d4c,0x1d50,0x1d54,0x588,0x58c,0x590,0x592,0x594,
                0,2,28,32,36,44,56,60,64,68,0xd0,0xd4,0x52,0x54,0x56};
            for(unsigned j=0;j<sizeof offsets/sizeof *offsets;j++) {
                unsigned value=0;
                const unsigned char *base=j<5?gOv002_Duel:j<10?gOv002_BoardView:j<20?(unsigned char*)gOv002_ActionMenu:j<22?gOv002_DuelScene:gKeys;
                memcpy(&value,base+offsets[j],(j>=7 && j<12)||j>=22?2:4);
                printf(" %u",value);
            }
            puts("");
            if(gOv002_Duel[0x1d20]==6) break;
        }
        CHECK(gOv002_Duel[0x1d20]==6);
        if (getenv("GX_TEST_SIXTH")) {
            /* The next draw must be requested by state 6, never posted by
             * this probe. The optional continuation also exercises reactions. */
            const unsigned char *row=gOv002_Duel;
            unsigned sixth;
            memcpy(&sixth,row+0x260,4);
            for(unsigned t=1;t<=40;t++) {
                step_choice_controls(0);
                memcpy(&mode,gOv002_DuelEffects+8+0xc54,4);
                if(mode==12) CHECK(!Ov002_UpdateCardMoveEffect((char *)gOv002_DuelEffects));
                else CHECK(!mode);
                step_board_scripts(gOv002_SpriteEffects);
                CHECK(!Ov002_RunDuelStep());
                printf("sixth %u",t);
                for(unsigned j=0;j<sizeof snapshot/sizeof *snapshot;j++) {
                    unsigned word;
                    memcpy(&word,snapshot[j],4);
                    printf(" %u",word);
                }
                puts("");
                if (getenv("GX_TEST_REACTION_SCAN")) {
                    extern unsigned char gOv002_Chain[];
                    extern int Ov002_HasEventReply(int player, int mode);
                    const unsigned char *events = gOv002_Chain;
                    if (events[0x688] && row[12] == 6) {
                        int side, value;
                        memcpy(&side, events+0x684, sizeof side);
                        memcpy(&value, events+0x5fc, sizeof value);
                        CHECK(side == 0 && events[0x5d4] == 1 && events[0x5dc] == 25);
                        CHECK(row[12] == 6 && row[16] == 34);
                        /* Terminal test only. Scanning can change the message
                         * register. Never feed this state back into the turn. */
                        for (int i=0; i<2; ++i) {
                            int any = Ov002_HasEventReply(side ^ i, 0);
                            int filtered = Ov002_HasEventReply(side ^ i, 1);
                            CHECK(!filtered || any);
                            printf("reaction scan %u %d %d %d %d\n",t,side ^ i,value,any,filtered);
                        }
                        return;
                    }
                    CHECK(t < 40);
                    continue;
                }
                if (getenv("GX_TEST_REACTION")) {
                    extern unsigned char gOv002_Chain[];
                    const unsigned char *events = gOv002_Chain;
                    printf("response %u",t);
                    for(unsigned j=0;j<9;j++) {
                        unsigned value;
                        memcpy(&value,(j<7?gOv002_Duel:gOv002_CommandQueue)+fields[j],4);
                        printf(" %u",value);
                    }
                    printf(" %u %u %u %u %u\n", row[0x1d1c], events[0x680], events[0x684],
                            events[0x688], events[0x5dc]);
                    if(row[0x1d1c]==2) {
                        CHECK(!row[0x1d20] && !events[0x688] && !events[0x5d4]);
                        if (getenv("GX_TEST_STANDBY_SCAN")) {
                            /* Isolated check on the resulting board. This is not
                             * the actual phase transition or command 13. */
                            extern int pc_standby_scan(void);
                            CHECK(!row[0x1d24] && !row[0x1d28]);
                            unsigned waits = 0;
                            while (!pc_standby_scan()) {
                                printf("standby wait %u %u\n",row[0x1d24],row[0x1d28]);
                                CHECK(!gOv002_CommandQueue[0x808] && !gOv002_CommandQueue[0x80c]);
                                CHECK(++waits < 100);
                            }
                            CHECK(row[0x1d24]==67 && !row[0x1d28]);
                            puts("Original standby callback sweep complete");
                        }
                        break;
                    }
                    CHECK(t<40);
                } else if(row[12]==6) break;
            }
            CHECK(row[12]==6 && row[16]==34 && !memcmp(&sixth,row+0x120+5*4,4));
            if(getenv("GX_TEST_REACTION")) CHECK(!gOv002_CommandQueue[0x80c] && duel_active_scripts()==2);
            else CHECK(gOv002_CommandQueue[0x80c]==1 && gOv002_CommandQueue[0x810]==2);
            if (getenv("GX_TEST_STANDBY")) {
                CHECK(row[0x1d1c] == 2 && !getenv("GX_TEST_STANDBY_SCAN"));
                for(unsigned t=1; t<=140; ++t) {
                    step_choice_controls(0);
                    CHECK(!Ov002_RunDuelStep());
                    unsigned head[2],substate;
                    memcpy(head,gOv002_CommandQueue,sizeof head);
                    memcpy(&substate,gOv002_CommandQueue+0x810,4);
                    printf("standby phase %u %u %u %u %d %d", t,head[0],head[1],substate,
                           gOv002_DuelBanner[0],gOv002_DuelBanner[2]);
                    for(unsigned j=0;j<9;j++) {
                        unsigned value;
                        memcpy(&value,(j<7?gOv002_Duel:gOv002_CommandQueue)+fields[j],4);
                        printf(" %u",value);
                    }
                    printf(" %u %u %u\n",row[0x1d1c],row[0x1d24],row[0x1d28]);
                    if(t==1) CHECK(gOv002_CommandQueue[8]==13);
                    Ov002_UpdateDuelBanner(gOv002_DuelBanner);
                    if(row[0x1d1c]==3) break;
                }
                CHECK(row[0x1d1c]==3 && !row[0x1d20] && row[12]==6 && row[16]==34);
                if (getenv("GX_TEST_MAIN")) {
                    for (unsigned t=1; t<=140; ++t) {
                        step_choice_controls((44439+t-43100)%90==0);
                        CHECK(!Ov002_RunDuelStep());
                        unsigned head[2],substate;
                        memcpy(head,gOv002_CommandQueue,sizeof head);
                        memcpy(&substate,gOv002_CommandQueue+0x810,4);
                        printf("main phase %u %u %u %u %d %d", t,head[0],head[1],substate,
                               gOv002_DuelBanner[0],gOv002_DuelBanner[2]);
                        for(unsigned j=0;j<9;j++) {
                            unsigned value;
                            memcpy(&value,(j<7?gOv002_Duel:gOv002_CommandQueue)+fields[j],4);
                            printf(" %u",value);
                        }
                        printf(" %u %u %u\n",row[0x1d1c],row[0x1d48],row[0x1d4c]);
                        if(t==1) CHECK(gOv002_CommandQueue[8]==14);
                        Ov002_UpdateDuelBanner(gOv002_DuelBanner);
                        if(row[0x1d4c]) break;
                    }
                    CHECK(row[0x1d1c]==3 && row[0x1d20]==3 && row[0x1d48]==2 && row[0x1d4c]);
                    if (getenv("GX_TEST_HAND_INPUT")) {
                        /* Same clean-boot A cadence as tests/meet_route.py.
                         * This offset is used only by the input fixture. */
                        /* Negative control only. Hold the transfer service,
                         * never write to the model or script state. */
                        unsigned hold = getenv("GX_TEST_DEFER_UPLOAD") ? 64 : 0;
                        for (unsigned tick=44483; tick<=(getenv("GX_TEST_ACTIVATION") ? 44739u : getenv("GX_TEST_RESOLVE") ? 44899u : getenv("GX_TEST_PLACE") ? 44650u : 44638u); ++tick) {
                            step_choice_controls((tick-43100)%90==0);
                            Ov002_UpdateDuelBanner(gOv002_DuelBanner);
                            BoardMessage *msg = (BoardMessage *)gOv002_DuelEffects;
                            switch (msg->mode) {
                            case 0: break;
                            case 4: pc_place_message(msg, record_board_sound); break;
                            case 5: pc_activation_message(msg, record_board_sound); break;
                            case 12: CHECK(!Ov002_UpdateCardMoveEffect((char *)msg)); break;
                            default: fprintf(stderr,"Unbound board message %d\n",msg->mode); abort();
                            }
                            extern int ScriptPlayer_Update(void);
                            pc_collect_effects((BoardEffect *)gOv002_SpriteEffects);
                            CHECK(ScriptPlayer_Update());
                            extern void Object3d_Update(void);
                            Object3d_Update();
                            if (hold && msg->mode == 4) --hold;
                            int transfers = hold ? 0 : finish_model_uploads();
                            if (transfers) printf("model transfers %u %d\n",tick,transfers);
                            CHECK(!Ov002_RunDuelStep());
                            PcFieldSequence sequence;
                            memcpy(&sequence,gOv002_DuelBanner,sizeof sequence);
                            pc_draw_field(&sequence);
                            memcpy(gOv002_DuelBanner,&sequence,sizeof sequence);
                            NNS_G2dApplyOamManagerToHW(gOv002_DuelSpriteOamManager);
                            NNS_G2dApplyOamManagerToHW(gOv002_BoardOamManager);
                            NNS_G2dResetOamManagerBuffer(gOv002_DuelSpriteOamManager);
                            NNS_G2dResetOamManagerBuffer(gOv002_BoardOamManager);
                            if (getenv("GX_TEST_RESOLVE"))
                                printf("field %u %d %d\n",tick,sequence.state,sequence.step);
                            extern void trace_hand_action(unsigned,const void *,const BoardMessage *,int,int);
                            trace_hand_action(tick,gOv002_CommandQueue,msg,
                                              getenv("GX_TEST_RESOLVE")!=NULL,duel_active_scripts());
                        }
                    }
                }
            }
            return;
        }
        puts("Both opening hands and ten close callbacks OK");
    }
    /* Independent unit inputs for the shared camera/card motion helpers.
     * The playthrough never calls this test or advances its clock here. */
    {
        extern int Script_RunMotionCommand(void *,void *,void *),Script_UpdateMotion(void *,void *,void *);
        extern unsigned Script_GetFrame(void);
        extern int Script_CountFrame(void);
        struct { int x,y,z; short id; signed char mode; unsigned char flags; }
            camera={0,0,0,-1,0,0},card={0,0,0,-1,1,0};
        unsigned move[]={0x47010004,0xfffc0008,2},shake[]={0x47000004,0xfffc0008,2};
        unsigned *a=move,*b=shake;
        int pos[3],rot[3];
        unsigned frame=Script_GetFrame();
        CHECK(!Script_RunMotionCommand(&a,&camera,pos) && a==move+3 && camera.flags==1);
        for(int i=0;i<=4;i++) {
            if(i) CHECK(Script_CountFrame());
            CHECK(Script_GetFrame()==frame+(unsigned)i);
            CHECK(Script_RunMotionCommand(&b,&card,rot)==(i<4));
            CHECK(Script_UpdateMotion(&a,&camera,pos));
            CHECK(pos[0]==32*i && pos[1]==-16*i && pos[2]==8*i);
            int k=((4-i)&2)?i-4:4-i;
            CHECK(rot[0]==32*k && rot[1]==-16*k && rot[2]==8*k);
            if(i<4) CHECK(camera.id>0 && card.id>0 && camera.id!=card.id);
        }
        CHECK(camera.id==-1 && !camera.flags && card.id==-1 && b==shake+3);
        puts("Concurrent deferred and blocking vector updates and release OK");
    }
    check_archives();
    puts("Duel 77 card commands, 112 independent PC slots and overflow OK");
}
