/* Isolated tests with volatile in-memory saves. This is a separate target
 * and never changes the game executable or the natural input trace. */
#define main replay_application
#include "main.c"
#undef main
#include <stdlib.h>
#define CHECK(expr) do { if (!(expr)) { fprintf(stderr,"failed at %d %s\n",__LINE__,#expr); exit(1); } } while(0)
extern int load_placement(void), Story_GetChapter(void), Story_GetPart(void);
extern int SysWork_GetTimeSlot(void),func_020190c0(void),func_02019210(int);
extern void Area_ClearAllDuelists(void),Area_PlaceAllDuelists(void),SysWork_SetTime(unsigned);
extern void *native_random_state(void);
extern unsigned char *native_save_base(void);
extern unsigned char native_schedule[];
extern void *Duelist_GetState(int);
static unsigned run_case(int chapter,int part,int day,int slot,unsigned long long seed) {
    unsigned long long rng[]={seed,0x5d588b656c078965ULL,0x269ec3};
    memcpy(native_random_state(),rng,sizeof rng);
    memset(&data_02104f4c,0,sizeof data_02104f4c);
    unsigned char *sys=native_save_base()+12;
    data_02104f4c.chapter=chapter;
    data_02104f4c.part=part;
    memcpy(sys+0x8d4,&day,2);
    SysWork_SetTime(slot*16);
    CHECK(Story_GetChapter()==chapter && Story_GetPart()==part);
    CHECK(SysWork_GetTimeSlot()==slot && func_020190c0()==day%7);
    Area_ClearAllDuelists();
    Area_PlaceAllDuelists();
    unsigned count=0;
    for (int i=1;i<=95;i++) {
        unsigned char *row=Duelist_GetState(i);
        CHECK(row==sys+(func_02019210(i)-1)*24);
        unsigned id;
        memcpy(&id,row+8,4);
        if (!row[8] || ((id>>9)&255)!=(unsigned)i) continue;
        int weekend=day%7==0 || day%7==6;
        unsigned char *schedule=native_schedule+20*(2*i+weekend);
        short start,end;
        memcpy(&start,schedule,2);
        memcpy(&end,schedule+2,2);
        CHECK(chapter*100+part>=start && chapter*100+part<=end);
        CHECK(row[8]==schedule[4+slot]);
        count++;
    }
    CHECK(count==sys[0x8f8]);
    Area_ClearAllDuelists();
    CHECK(!sys[0x8f8]);
    for (int i=0;i<86;i++) CHECK(!sys[i*24+8]);
    return count;
}
extern void Story_HandleChapter2(int *);
extern int *story_place_bits(void);
extern void Story_HandleChapter3(int *);
extern unsigned Save_GetSchoolLevel(void);
static void check_next_day(void) {
    extern int next_day_script(int *),Ov000_CmdSetFold(int *),Sleep_IsDisabled(void);
    extern int data_02104f3c[4];
    extern unsigned SysWork_GetTime(void);
    data_02104f3c[1]=123;
    for (int fold=0;fold<2;fold++) {
        CHECK(Ov000_CmdSetFold(&fold) && Sleep_IsDisabled()==fold && data_02104f3c[1]==123);
    }
    memset(data_02104f3c,0,16);
    for (unsigned day=0;day<7;day++) {
        memset(&data_02104f4c,0,sizeof data_02104f4c);
        unsigned char *save=native_save_base(),*sys=save+12;
        sys[0x8d4]=day;
        sys[0x10]=255;
        save[0xa82]=3;
        save[0x18c4]=1;
        save[0x18c8]=5;
        SysWork_SetTime(200);
        CHECK(next_day_script(NULL)==1);
        CHECK(sys[0x8d4]==day+1 && !SysWork_GetTime());
        CHECK(sys[0x10]==15 && save[0xa82]==2 && save[0x18c8]==4);
        CHECK(save[0x156c]==4 && save[0x156d]==50 && save[0x156e]==0);
        CHECK(save[0x156d+5*28]==50);
    }
    puts("Seven original day transitions, shop, mail, timer and fold words verified");
}
static void check_chapter_three(void) {
    unsigned char *sys=native_save_base()+12;
    for (int part=1;part<=6;part++)
    for (int day=0;day<7;day++)
    for (int result=0;result<2;result++) {
        memset(&data_02104f4c,0,sizeof data_02104f4c);
        data_02104f4c.chapter=3;
        data_02104f4c.part=part;
        sys[0x8d8]=1;
        sys[0x8d4]=day;
        sys[0x8d6]=0x6a;
        sys[0x8d7]=4;
        sys[0x8d1]=result<<4;
        sys[0x924]=part==3?2:1;
        native_save_base()[0xa52]=day;
        CHECK(Save_GetSchoolLevel()==(unsigned)day);
        SysWork_SetTime(0);
        int dst[4]={0,0,-1,part==5?5:4};
        Story_HandleChapter3(dst);
        int expected=0x30000+256*part;
        if (part==3) expected+=1+result;
        if ((part==1 && (day<1 || day>5)) || (part==4 && (day<1 || day>4))) expected=-1;
        CHECK(dst[2]==expected);
        if (part==1) CHECK(sys[0x924]==3);
    }
    puts("84 chapter 3 trigger cases verified");
}
static void check_story(void) {
    unsigned char *sys=native_save_base()+12;
    for (int enabled=0;enabled<=1;enabled++)
    for (int part=0;part<=11;part++)
    for (int trigger=3;trigger<=6;trigger++) {
        int dst[4]={0,0,-1,trigger};
        data_02104f4c.part=part;
        sys[0x8d8]=enabled;
        *story_place_bits()=0x2011;
        Story_HandleChapter2(dst);
        int accept=enabled && part>=1 && part<=10 &&
            (part!=5 || trigger==4) && (part!=6 || trigger==5);
        CHECK(dst[2]==(accept ? 0x20000+part*256 : -1));
        CHECK(*story_place_bits()==(enabled && part==2 ? 0x11 : 0x2011));
    }
    puts("96 chapter 2 trigger cases verified");
}
extern int card_open(void),story_file_exists(const char *);
extern void Ov000_WriteBackgroundPath(int,int,int,int,char *);
static void check_backgrounds(void) {
    CHECK(card_open());
    extern int effect_begin(int,int,int,int),effect_stop(unsigned,int);
    extern void effect_step(void);
    extern int Sound_GetStatus(int),Sound_SetPitch(int,int,int,int);
    CHECK(!Sound_GetStatus(0) && !Sound_GetStatus(134));
    CHECK(effect_begin(49,-1,0,1) && effect_begin(134,-1,0,1));
    CHECK(Sound_GetStatus(134)==8 && Sound_GetStatus(49)==8);
    CHECK(Sound_SetPitch(134,236,1,0));
    effect_step();
    CHECK(Sound_GetStatus(134)==3 && Sound_GetStatus(49)==3);
    CHECK(effect_stop(49,0) && !Sound_GetStatus(49));
    int slow=0,fast=0;
    while (Sound_GetStatus(134) && slow<100) { effect_step(); slow++; }
    CHECK(!Sound_GetStatus(134) && effect_begin(134,-1,0,1));
    CHECK(Sound_SetPitch(134,379,1,0));
    effect_step();
    while (Sound_GetStatus(134) && fast<100) { effect_step(); fast++; }
    CHECK(!Sound_GetStatus(134) && fast>0 && fast<slow);
    printf("effect clock 49,134 release and relative duration %d > %d OK\n",slow,fast);
    char path[48],expected[48];
    for (unsigned i=0;i<3;i++) {
        unsigned value=i<<19;
        memcpy(native_save_base()+12+0x8f8,&value,sizeof value);
        for (int t=0;t<3;t++) {
            Ov000_WriteBackgroundPath(1,15,t,0,path);
            snprintf(expected,sizeof expected,"BustupBG/b_bg15_%02u_%c.LZ5bg",i+1,'a'+t);
            CHECK(!strcmp(path,expected) && story_file_exists(path));
        }
    }
    for (int object=0;object<=6;object++) for (int t=0;t<3;t++) {
        Ov000_WriteBackgroundPath(object,16,t,0,path);
        if (object==0 || object==1 || object==4 || (object==3 && !t))
            snprintf(expected,sizeof expected,"BustupBG/b_bg16_%02d_%c.LZ5bg",object,'a'+t);
        else
            snprintf(expected,sizeof expected,"BustupBG/b_bg16_%02d.LZ5bg",object);
        CHECK(!strcmp(expected,path) && story_file_exists(path));
    }
    puts("21 original room picture paths verified");
    Ov000_WriteBackgroundPath(1,67,0,0,path);
    CHECK(!strcmp(path,"BustupBG/b_bg67.LZ5bg") && story_file_exists(path));
    Ov000_WriteBackgroundPath(1,99,0,0,path);
    CHECK(!strcmp(path,"BustupBG/b_bg01_a.LZ5bg") && story_file_exists(path));
    puts("9 save/time variants, plain and fallback background paths verified");
}
static void check_mail(void) {
    extern int Mail_HasUnread(void),Mail_TakeNew(void);
    extern void Mail_ClearDayMarks(void);
    extern void *native_mail_get(int);
    _Static_assert(sizeof(data_02104f4c)>=0x1aa8,"mail ring capacity");
    unsigned char *mail=native_save_base()+0x18c4;
    memset(mail,0,484);
    CHECK(!native_mail_get(0) && !Mail_HasUnread() && !Mail_TakeNew());
    mail[480]=80;
    for (unsigned i=0;i<80;i++) {
        unsigned char *item=mail+6*i;
        item[0]=1;
        item[4]=0xf9;
        mail[482]=(i+1)%80;
        CHECK(native_mail_get(0)==item && !native_mail_get(80));
        CHECK(Mail_HasUnread() && Mail_TakeNew() && !Mail_TakeNew());
        CHECK(item[4]==0xfd);
        Mail_ClearDayMarks();
        CHECK(item[4]==0xfc);
        item[4]|=2;
        CHECK(!Mail_HasUnread());
    }
    CHECK(native_mail_get(79)==mail);
    puts("80 mail ring positions, unread, notification and daily bits OK");
}
static void check_room_layers(void) {
    extern int check_room_hit(const unsigned char *),check_room_layer(int);
    extern int match_scroll_layer(unsigned,const unsigned short *);
    static unsigned short pixels_expected[256*192];
    static unsigned char hit[256*192];
#ifdef _WIN32
#define ROOM_DATA "../../../../room-abi/"
#else
#define ROOM_DATA "../../../room-abi/"
#endif
    FILE *f=fopen(ROOM_DATA "input.bin","rb");
    CHECK(f && fseek(f,30,SEEK_SET)==0 && fread(hit,1,sizeof hit,f)==sizeof hit);
    fclose(f);
    CHECK(check_room_hit(hit));
    f=fopen(ROOM_DATA "layers.bin","rb");
    CHECK(f);
    for (int i=0;i<9;i++) {
        unsigned bytes;
        CHECK(!fseek(f,48,SEEK_CUR) && fread(&bytes,4,1,f)==1);
        CHECK(bytes<0x100000 && !fseek(f,bytes,SEEK_CUR));
        CHECK(fread(pixels_expected,sizeof pixels_expected,1,f)==1);
        if (i<3) SysWork_SetTime(i==0 ? 0x8f : i==1 ? 0x90 : 0xc0);
        CHECK(check_room_layer(i));
        CHECK(match_scroll_layer(i<3,pixels_expected));
    }
    CHECK(fgetc(f)==EOF);
    fclose(f);
    puts("Replay NitroFS, 49152 hit pixels and 9 room layers OK");
}
extern int card_task_running(void),card_resume(int (*)(void));
extern void card_expand_cost(unsigned),card_sector_cost(void);
extern int card_frame_stalled(void);
static void check_school(void) {
    extern int StoryEvent_CheckGoHome(void *),StoryEvent_CheckGoToSchool(void *);
    extern int StoryEvent_CheckDuelist(unsigned *),Duelist_GetDuelCount(int),SysWork_GetDuelistThunk(void *);
    unsigned char *sys=native_save_base()+12;
    memset(&data_02104f4c,0,sizeof data_02104f4c);
    sys[0x8d7]=47;
    CHECK(SysWork_GetDuelistThunk(sys)==47);
    unsigned encounter[8]={0,0,0,6};
    CHECK(!StoryEvent_CheckDuelist(encounter) && encounter[4]==16);
    for (int id=1;id<=95;id++) {
        unsigned char *record=Duelist_GetState(id);
        record[20]=id; record[21]=200; record[22]=150;
        CHECK(Duelist_GetDuelCount(id)==id+350);
    }
    for (int day=1;day<=7;day++) for (int mode=1;mode<=8;mode++)
    for (int late=0;late<=1;late++) for (int blocked=0;blocked<=2;blocked++) {
        unsigned work[8]={0,0,blocked==1,mode};
        sys[0x918]=blocked==2;
        memcpy(sys+0x8d4,&day,2);
        SysWork_SetTime(late?255:0);
        int home=late && !blocked && (mode==2 || mode==5 || mode==7);
        CHECK(StoryEvent_CheckGoHome(work)==home);
        CHECK(!StoryEvent_CheckGoToSchool(work));
        unsigned school=!late && !blocked && day<=5 && (mode==4 || mode==5)
            ? (day==1?0x10000u:0x4000u)<<(mode==4) : 0;
        CHECK(work[4]==(school | (home?0x2000u:0)));
    }
    puts("336 school and home conditions, special encounter and 95 duel count records OK");
}
static unsigned read_stage;
static int cross_display(void) {
    volatile unsigned local=0x5aa5;
    read_stage=1;
    card_expand_cost(140048); /* 1,120,384 ticks, four above two frames */
    CHECK(local==0x5aa5);
    read_stage=2;
    return 0;
}
static int short_display(void) { card_sector_cost(); read_stage=3; return 0; }
static void check_read_task(void) {
    for (int i=0;i<3;i++) {
        read_stage=0;
        CHECK(!card_task_running() && card_resume(cross_display)==0 && read_stage==1);
        CHECK(card_task_running() && card_resume(cross_display)==0 && read_stage==1);
        CHECK(card_resume(cross_display)==1 && read_stage==2 && !card_frame_stalled());
        CHECK(card_resume(short_display)==1 && read_stage==3 && !card_task_running());
    }
    puts("Three long and short native card tasks preserve stack and consume each interval once");
}
static int shared_word(unsigned off) {
    int word;
    CHECK(off+4<=sizeof data_021040ac);
    memcpy(&word,(char *)&data_021040ac+off,4);
    return word;
}
static void check_deck_setup(void) {
    extern void Duel_SetUpStory(int,int,int),Duel_SetUpFixedOpponent(int);
    extern int Duelist_ChooseDeck(int,int),Duelist_GetDeckChapterTier(int);
    static const int chapters[]={1,3,7,18,24,34,40};
    static const int decks[]={0,1,2,3,3,3,4};
    for (int i=0;i<7;i++) {
        data_02104f4c.chapter=chapters[i];
        CHECK(Duelist_GetDeckChapterTier(Story_GetChapter())==i);
        CHECK(Duelist_ChooseDeck(1,0)==decks[i]);
        Duel_SetUpStory(1,2,19);
        CHECK(!shared_word(0xba0) && !shared_word(0xbbc) && shared_word(0xbc0)==1);
        CHECK(shared_word(0xb84)==19 && shared_word(0xb88)==2);
        CHECK(!shared_word(0xbc4) && shared_word(0xbc8)==decks[i]);
        CHECK(!shared_word(0xc40) && shared_word(0xc44)==1 && shared_word(0xc48)==2);
    }
    Duel_SetUpFixedOpponent(1);
    CHECK(shared_word(0xbbc)==1 && shared_word(0xbc0)==38 && shared_word(0xbc4)==-1);
    CHECK(shared_word(0xc40)==1 && shared_word(0xb84)==1);
    puts("Seven original deck thresholds and both scene setup callers OK");
}
#include "../../../../../tests/duel_init.inc"
int main(void) {
    extern int check_obj_boundaries(void),Link_GetKind(void),Link_ReadKind(void);
    extern void Link_SetKind(unsigned);
    for (unsigned i=0;i<=3;i++) {
        Link_SetKind(i);
        CHECK(Link_ReadKind()==(int)i && Link_GetKind()==(i>2?0:(int)i));
    }
    Link_SetKind(0);
    CHECK(check_obj_boundaries());
    puts("Independent OBJ boundaries 32/128 on both engines and shared link mode OK");
    check_read_task();
    extern int check_room_shared(void);
    extern void Ov000_SetPlace(unsigned);
    extern unsigned char vm_ram[];
    data_021040ac.result=12;
    data_021040ac.choice=5;
    extern unsigned host_pressed_keys(void);
    host_controls((Input){.pressed=64});
    data_02104f4c.language=3;
    CHECK(check_room_shared());
    int music[2];
    memcpy(music,(char *)&data_021040ac+0xb7c,sizeof music);
    CHECK(music[0]==71 && music[1]==90 && data_021040ac.choice==7);
    CHECK(host_pressed_keys()==128 && data_02104f4c.language==1);
    extern int story_get_flag(int *),story_set_flag(int *);
    unsigned char *flags=native_save_base()+0x938;
    unsigned char snapshot[136];
    memcpy(snapshot,flags-4,sizeof snapshot);
    for (int i=0;i<32;i++) CHECK(story_set_flag((int[]){i,100+i}));
    for (int i=0;i<32;i++) {
        int word;
        memcpy(&word,flags+4*i,4);
        CHECK(word==100+i && story_get_flag(&i)==word);
    }
    CHECK(!memcmp(snapshot,flags-4,4) && !memcmp(snapshot+132,flags+128,4));
    memcpy(flags-4,snapshot,sizeof snapshot);
    puts("32 story flags round trip and adjacent words OK");
    check_deck_setup();
    memset(&data_021040ac,0,sizeof data_021040ac);
    host_controls((Input){0});
    for (int i=0;i<256;i++) for (int place=0;place<3;place++) {
        vm_ram[0x1fd0]=i;
        Ov000_SetPlace(place);
        CHECK(vm_ram[0x1fd0]==((i&0xf0)|place));
    }
    vm_ram[0x1fd0]=0;
    puts("Room and replay share scene, keys, language and 768 VM menu/location combinations");
    check_mail();
    CHECK(load_placement());
    check_school();
    CHECK(!run_case(1,1,1,0,0x2b2));
    unsigned long long state;
    memcpy(&state,native_random_state(),8);
    CHECK(state==0x43b51c70b6435503ULL);
    unsigned max=0,total=0;
    for (int day=1;day<=7;day++) for (int slot=0;slot<16;slot++) {
        unsigned n=run_case(2,1,day,slot,0x2b2);
        total+=n;
        if (n>max) max=n;
    }
    CHECK(max>1);
    check_next_day();
    check_chapter_three();
    check_story();
    check_backgrounds();
    extern int check_room_init(void);
    CHECK(check_room_init());
    extern int event_open(void),check_room_camera(void);
    CHECK(event_open());
    extern int check_obj_affine(void);
    CHECK(check_obj_affine());
    puts("64 OBJ matrix slots, identity and quarter turn, both bounds OK");
    extern int Ov000_HasDuelScript(int,int,int,int),Ov000_FindScript(char *,int,int,int,int);
    char path[36];
    CHECK(!Ov000_HasDuelScript(45,0,1,0));
    CHECK(Ov000_HasDuelScript(45,1,1,0));
    CHECK(Ov000_FindScript(path,45,1,1,1) && !strcmp(path,"/BSC/U01_S4501_BEBTL.bysc"));
    CHECK(Ov000_FindScript(path,1,1,1,10) && !strcmp(path,"/BSC/U01_S0000_PLZCARD.bysc"));
    unsigned hits=0;
    for (int id=1;id<=94;id++) for (int type=0;type<15;type++) {
        int found=Ov000_FindScript(path,99,99,id,type);
        if (type==1) CHECK(found==Ov000_HasDuelScript(99,99,id,0));
        if (found) hits++;
    }
    printf("1410 duelist lookups, %u scripts found\n",hits);
    extern int trigger_text(void),func_ov000_021b142c(void);
    data_02104f4c.language=3;
    memset(vm_ram+4,0x55,0x1fd4);
    vm_ram[3]=17;
    vm_ram[0x1fd8]=23;
    CHECK(trigger_text() && func_ov000_021b142c());
    CHECK(vm_ram[3]==17 && vm_ram[0x1fd8]==23);
    for (unsigned i=4;i<0x1fd8;i++) CHECK(vm_ram[i]==(i==0x1fc2 ? 8 : 0));
    CHECK(trigger_text() && func_ov000_021b142c());
    puts("Two original script initializations, interpreter flags and VM bounds OK");
    check_room_layers();
    extern int check_story_window(void);
    CHECK(check_story_window());
    puts("Original story window load, reopen, palettes and cleanup OK");
    extern void Text_LoadFonts(int);
    extern size_t native_font_bytes(unsigned);
    /* EUR has no fw_r1616 pair. Never substitute another face. */
    for (unsigned i=0;i<9;i++) if (i!=4) {
        Text_LoadFonts(1<<i);
        for (unsigned j=0;j<18;j++) CHECK((native_font_bytes(j)>0)==(i==j/2));
    }
    Text_LoadFonts(0x80);
    CHECK(native_font_bytes(14) && native_font_bytes(15));
    puts("Eight EUR font pairs and room mask 0x80 OK");
    extern int check_room_banks(void);
    for (int lang=0;lang<6;lang++) {
        data_02104f4c.language=lang;
        CHECK(check_room_banks());
    }
    puts("29 independent animation slots, 24 room bank lifecycles across six language codes OK");
    extern int read_routes(void *,void *,void *);
    unsigned char points[20],routes[125],sections[144];
    CHECK(read_routes(points,routes,sections));
    int camera=check_room_camera();
    if (camera!=1) fprintf(stderr,"camera failure at room_init.c line %d\n",-camera);
    CHECK(camera==1);
    puts("Two cameras, 32 control points and 4096 callback steps OK");
    puts("Original room init with replay providers OK");
    extern int check_room_start(void);
    CHECK(check_room_start());
    extern int check_room_update(void);
    CHECK(check_room_update());
    extern int check_room_finish(void);
    CHECK(check_room_finish());
    puts("Room update, door result, release and terminal callback OK");
    puts("Ov012_StartRoom door entry and first VBlank OK");
    extern int check_janken_control(void);
    CHECK(check_janken_control());
    CHECK(verify_duel_init());
    verify_script_pool();
    printf("112 schedule cases, %u assignments, maximum %u, clear verified\n",total,max);
    return 0;
}
