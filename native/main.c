#include "card_context.h"
#include "island.h"
#include "bysc.h"
#include "duel.h"
#include "room.h"
#include "story.h"
#include "platform.h"
#include <stdio.h>
#include <stdlib.h>
#include "game/newgame.h"
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#include <mmsystem.h>
static int silent;
static Input pending;
static int draws;

void music(int play) {
    if (!silent && !PlaySoundA(play?"opening.wav":NULL,NULL,SND_FILENAME|SND_ASYNC|SND_NODEFAULT))
        fprintf(stderr,"Audio unavailable\n");
}

static LRESULT CALLBACK window(HWND hwnd,UINT msg,WPARAM key,LPARAM value) {
    switch (msg) {
    case WM_CLOSE: DestroyWindow(hwnd); return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    case WM_CHAR:
        if (typing() && key>=32 && key<256) pending.letter=(int)key;
        return 0;
    case WM_KEYDOWN:
        if (value & (1L<<30)) return 0;
        if (key==VK_F2) pending.pressed|=8;
        if (key==VK_UP) pending.pressed|=64;
        if (key==VK_DOWN) pending.pressed|=128;
        if (key==VK_LEFT) pending.pressed|=32;
        if (key==VK_RIGHT) pending.pressed|=16;
        if (key==VK_ESCAPE) DestroyWindow(hwnd);
        if (key==VK_RETURN || (key=='Z' && !typing())) pending.pressed|=1;
        if (key==VK_BACK || (key=='X' && !typing())) pending.pressed|=2;
        return 0;
    case WM_LBUTTONUP:
        if (!room_picking()) return 0;
        pending.touch=pending.touch==2?1:3;
        pending.x=LOWORD(value)/2;
        pending.y=HIWORD(value)/2-H;
        return 0;
    case WM_LBUTTONDOWN:
        pending.x=LOWORD(value)/2;
        pending.y=HIWORD(value)/2-H;
        pending.touch=pending.y>=0 && pending.y<H?(room_picking()?2:1):0;
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT paint;
        HDC dc=BeginPaint(hwnd,&paint);
        BITMAPINFO info={0};
        info.bmiHeader=(BITMAPINFOHEADER){sizeof(BITMAPINFOHEADER),W,-2*H,1,32,BI_RGB,0,0,0,0,0};
        if (StretchDIBits(dc,0,0,W*2,H*4,0,0,W,H*2,pixels,&info,DIB_RGB_COLORS,SRCCOPY)>0)
            draws++;
        EndPaint(hwnd,&paint);
        return 0;
    }
    }
    return DefWindowProcA(hwnd,msg,key,value);
}

static int run(int smoke) {
    WNDCLASSA wc={0};
    wc.lpfnWndProc=window;
    wc.hInstance=GetModuleHandleA(NULL);
    wc.hCursor=LoadCursor(NULL,IDC_ARROW);
    wc.lpszClassName="GXTitle";
    RECT rect={0,0,W*2,H*4};
    DWORD style=WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;
    if (!RegisterClassA(&wc) || !AdjustWindowRect(&rect,style,FALSE)) return 3;
    HWND hwnd=CreateWindowA(wc.lpszClassName,"GX Spirit Caller | EUR",style,
        CW_USEDEFAULT,CW_USEDEFAULT,rect.right-rect.left,rect.bottom-rect.top,
        NULL,NULL,wc.hInstance,NULL);
    if (!hwnd) return 4;
    ShowWindow(hwnd,SW_SHOW);
    LARGE_INTEGER hz,now;
    QueryPerformanceFrequency(&hz);
    QueryPerformanceCounter(&now);
    LONGLONG next=now.QuadPart;
    silent=smoke;
    for (int frame=0;;frame++) {
        MSG msg;
        if (smoke && frame==40) SendMessage(hwnd,WM_KEYDOWN,VK_RETURN,0);
        if (smoke && frame==110) SendMessage(hwnd,WM_LBUTTONDOWN,0,MAKELPARAM(256,560));
#ifdef GX_PROTOTYPE
        static int edit;
        if (smoke && stage==ROOM) {
            static int held;
            SendMessage(hwnd,held?WM_LBUTTONUP:WM_LBUTTONDOWN,0,MAKELPARAM(322,668));
            held=!held;
        }
        if (smoke && stage==STORY) SendMessage(hwnd,WM_KEYDOWN,VK_RETURN,0);
        if (smoke && stage==CREATION) {
            switch (edit++) {
            case 5: SendMessage(hwnd,WM_CHAR,'A',0); break;
            case 6: SendMessage(hwnd,WM_KEYDOWN,VK_RETURN,0); break;
            case 10: SendMessage(hwnd,WM_LBUTTONDOWN,0,MAKELPARAM(450,530)); break;
            case 11: SendMessage(hwnd,WM_LBUTTONDOWN,0,MAKELPARAM(380,620)); break;
            case 12: SendMessage(hwnd,WM_LBUTTONDOWN,0,MAKELPARAM(240,728)); break;
            case 13: SendMessage(hwnd,WM_LBUTTONDOWN,0,MAKELPARAM(150,600)); break;
            }
        }
#endif
        while (PeekMessage(&msg,NULL,0,0,PM_REMOVE)) {
            if (msg.message==WM_QUIT) return smoke?5:0;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        int done=game_tick(pending);
        pending=(Input){0};
        InvalidateRect(hwnd,NULL,FALSE);
        UpdateWindow(hwnd);
        if (done<0) return 11;
#ifndef GX_PROTOTYPE
        if (done) {
            fprintf(stderr,"Stopped at overlay %d step %d after %d frames, draws=%d.\n",dispatched_overlay(),data_021040ac.step,frame+1,draws);
            DestroyWindow(hwnd);
            return smoke && dispatched_overlay()==11 && draws>0?0:12;
        }
#else
        if (done && smoke) {
            printf("frames=%d draws=%d overlay=%d looks=%08x name=%s\n",frame+1,draws,
                   dispatched_overlay(),data_02104f4c.looks,data_02104f4c.name);
            DestroyWindow(hwnd);
            return draws>0 && data_02104f4c.looks==0x52008542 &&
                   !strcmp(data_02104f4c.name,"A") ? 0:6;
        }
#endif
#ifdef GX_PROTOTYPE
        if (smoke && frame>400) return 7;
#else
        if (smoke && frame==500) {
            fprintf(stderr,"overlay=%d step=%d draws=%d\n",dispatched_overlay(),data_021040ac.step,draws);
            DestroyWindow(hwnd);
            return dispatched_overlay()==11 && data_021040ac.step==2 && draws>0?0:7;
        }
#endif
        next+=hz.QuadPart/60;
        do {
            QueryPerformanceCounter(&now);
            if (now.QuadPart<next) Sleep(1);
        } while (now.QuadPart<next);
        if (now.QuadPart-next>hz.QuadPart/10) next=now.QuadPart;
    }
}
#else
void music(int play) { (void)play; }
#endif

#ifdef GX_PROTOTYPE
static int test(int touch) {
    int choose=touch?110:720;
    u32 hash=0;
    for (int i=0;i<850;i++) {
        Input input={0};
        if (touch && i==40) input=(Input){0,1,5,5,0};
        if (i==choose-5) input=(Input){0,1,1,1,0};
        if (i==choose) input=touch?(Input){0,1,128,88,0}:(Input){1,0,0,0,0};
        int done=tick(input);
        if (i==choose-1)
            for (int j=0;j<2*N;j++) hash=hash*31+pixels[j];
        if (done) {
            printf("menu=%08x frame=%d result=%d\n",hash,i,data_021040ac.result);
            u32 expected=touch?0x6d92abf0:0xba74379a;
            return !(hash==expected && i==choose+92 && data_021040ac.result==2);
        }
    }
    return 8;
}

static int starter_test(const Save *s) {
    const unsigned char *raw=(const unsigned char *)s;
    u16 count,index;
    memcpy(&count,raw+0x1aa4,2);
    memcpy(&index,raw+0x1aa6,2);
    if (count!=3 || index!=3 || raw[0x18c4]!=111 || raw[0x18ca]!=110 ||
        raw[0x18d0]!=109 || strcmp((const char *)raw+0xb01,art.labels[2])) return 0;
    for (int i=0;i<40;i++) {
        int id=art.deck[5+i];
        if (id<4000 || id>=7040) return 0;
        unsigned n=art.internal[id-4000],copies=0;
        for (int j=0;j<40;j++) copies+=art.deck[5+j]==id;
        if (((raw[0xc74+n/2]>>((n&1)*4))&15u)!=copies || (raw[0xf6c+n]&9)!=9) return 0;
    }
    return 1;
}

static int play_test(int answer) {
    int edit=0, branch=0;
    if (strcmp(story.lines[1070],"Jeune gar\xe7on") || strcmp(story.lines[1136],"Oui\nNon")) return 14;
    for (int i=0;i<400;i++) {
        Input p={0};
        if (i==40 || i==110 || stage==STORY) p.pressed=1;
        if (stage==STORY) {
            int id=story_line();
            if (id==1136) p=(Input){0,1,110,answer?170:140,0};
            if (id==1165) p=(Input){0,1,100,answer?170:110,0};
            if (id==1139 || id==1144) branch=id;
        }
        if (stage==CREATION) {
            int n=edit++;
            if (n>=5 && n<11) p.letter="Fyrene"[n-5];
            if (n==11) p.pressed=1;
            if (n==15) p=(Input){0,1,221,72,0};
            if (n==16) p=(Input){0,1,182,117,0};
            if (n==17 || n==19) p=(Input){0,1,90,170,0};
            if (n==18) p.pressed=2;
            if (n==20) p=(Input){0,1,78,100,0};
        }
        if (stage==ROOM) p=(Input){0,1,161,142,0};
        int done=game_tick(p);
        if (done<0) return 11;
        if (done) {
            printf("frames=%d branch=%d\n",i+1,branch);
            Save *s=&data_02104f4c;
            u32 count;
            memcpy(&count,(char *)s+0xb1c,4);
            printf("name=%s looks=%08x DP=%u cards=%u titles=%08x chapter=%u part=%u\n",
                   s->name,s->looks,s->points,count,s->titles[1],s->chapter,s->part);
            return !(dispatched_overlay()==11 && starter_test(s) && branch==(answer?1144:1139) && !strcmp(s->name,"Fyrene") && s->looks==0x52008542 &&
                s->points==500 && count==40 && s->titles[1]==0x7c0 && s->chapter==2 &&
                s->part==4 && s->level==1 && s->nameLanguage==3 && s->clothesAndDisks==65537);
        }
    }
    return 10;
}

static int chapter_test(int answer) {
    int result=play_test(answer);
    if (result) return result;
    game_tick((Input){.pressed=2});
    game_tick((Input){.touch=1,.x=239,.y=98});
    game_tick((Input){.touch=1,.x=80,.y=155});
    int branch=0,last=0,seen=0;
    for (int i=0;i<240 && stage==STORY;i++) {
        last=story_line();
        if (last==1280 || last==1281) branch=last;
        if (last==1184 || last==1216 || last==1236 || last==1248 || last==1275) seen++;
        Input p={.pressed=1};
        if (last==1278) p=(Input){.touch=1,.x=110,.y=answer?170:140};
        game_tick(p);
    }
    printf("visit=%d dinner=%d last=%d part=%u\n",seen,branch,last,data_02104f4c.part);
    return stage==ROOM && seen==5 && last==1294 && branch==1280+answer &&
           data_02104f4c.part==10?0:25;
}

static int class_test(int decline) {
    int result=chapter_test(decline);
    if (result) return result;
    game_tick((Input){.touch=1,.x=239,.y=98});
    game_tick((Input){.touch=1,.x=80,.y=155});
    extern char data_02102aa0[4];
    u32 seed=decline;
    memcpy(data_02102aa0,&seed,4);
    int asked=0,after=0,last=0,played=0;
    for (int i=0;i<220 && stage!=ROOM;i++) {
        Input p={.pressed=1};
        if (stage==DUEL) {
            if (++played>1 || duel_auto()) return 26;
        } else if (stage==STORY) {
            last=story_line();
            if (last==1326) {
                p=(Input){.touch=1,.x=110,.y=decline && !asked?170:140};
                asked++;
            }
            if (last==1330 || last==1332) after=last;
        } else return 27;
        game_tick(p);
    }
    printf("asked=%d played=%d after=%d last=%d chapter=%u part=%u\n",
           asked,played,after,last,data_02104f4c.chapter,data_02104f4c.part);
    return stage==ROOM && asked==1+decline && played==1 && after==(decline?1332:1330) && last==1352 &&
           data_02104f4c.chapter==3 && data_02104f4c.part==6?0:28;
}

static int guided_test(int save) {
    int result=class_test(0);
    if (result) return result;
    int matches=1,frames=0,last=0;
    for (unsigned chapter=4;chapter<=44;chapter++) {
        int runs=0;
        while (data_02104f4c.chapter<chapter) {
            if (++runs>150) return 30;
            game_tick((Input){.touch=1,.x=239,.y=98});
            game_tick((Input){.touch=1,.x=80,.y=155});
            if (stage!=STORY) return 31;
            while (stage!=ROOM && ++frames<100000) {
                Input p={.pressed=1};
                if (stage==DUEL) {
                    matches++;
                    int error=duel_auto();
                    if (error) return error;
                } else if (stage==STORY) {
                    last=story_line();
                    if (last==3468 && !save) p=(Input){.touch=1,.x=100,.y=170};
                } else return 32;
                game_tick(p);
            }
            if (stage!=ROOM || !checkpoint(data_02104f4c.chapter,data_02104f4c.part)) return 33;
        }
        printf("chapter=%u runs=%d matches=%d frames=%d last=%d\n",
               chapter,runs,matches,frames,last);
    }
    printf("distinct encounters=%d final line=%d\n",encounters(),last);
    if (encounters()!=42 || last!=(save?3472:3468)) return 34;
    if (save) {
        memset(&data_02104f4c,0,sizeof data_02104f4c);
        has_save=0;
        if (!load_slot(story_save_path)) return 36;
        data_021040ac=(Scene){0};
        stage=TITLE;
        for (int i=0;i<230 && stage!=ROOM;i++)
            game_tick((Input){.pressed=i==40 || i==110});
        if (stage!=ROOM || data_02104f4c.chapter!=44 || data_02104f4c.part!=4 ||
            strcmp(data_02104f4c.name,"Fyrene")) return 37;
        puts("Final save resumed through title");
    }
    return 0;
}

static int resume_test(void) {
    const char *path=story_save_path;
    if (play_test(0) || !save_slot(path)) return 16;
    memset(&data_02104f4c,0,sizeof data_02104f4c);
    has_save=0;
    if (!load_slot(path)) return 17;
    data_021040ac=(Scene){0};
    stage=TITLE;
    for (int i=0;i<230 && stage!=ROOM;i++)
        game_tick((Input){.pressed=i==40 || i==110});
    if (stage!=ROOM || dispatched_overlay()!=12 || strcmp(data_02104f4c.name,"Fyrene")) return 18;
    FILE *f=fopen(path,"r+b");
    if (!f) return 19;
    fseek(f,16,SEEK_SET);
    fputc(42,f);
    fclose(f);
    if (load_slot(path)) return 20;
    remove(path);
    puts("Continue: OK, corrupt slot rejected");
    return 0;
}

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <unistd.h>
#endif

static u32 screen_hash(int screen) {
    u32 hash=0;
    for (int i=0;i<N;i++) hash=hash*31+pixels[screen*N+i];
    return hash;
}

static int title_frames(void) {
    for (int i=0;i<=242;i++) {
        if (tick((Input){0})) return 56;
        if (i==31 || i==77 || i==92 || i==115 || i==182 || i==242)
            printf("%d %08x %08x\n",i,screen_hash(0),screen_hash(1));
    }
    return 0;
}

static int warning_test(int confirm) {
    int result=play_test(0);
    if (result || !save_slot(story_save_path)) return 51;
    data_021040ac=(Scene){0};
    stage=TITLE;
    u32 menu=0,warning=0;
    for (int i=0;i<600;i++) {
        Input p={0};
        if (i==40 || i==110 || i==390) p.pressed=1;
        if (i==106) p.pressed=128;
        if (i==244) p.pressed=confirm?8:2;
        int done=tick(p);
        if (i==109) menu=screen_hash(0);
        if (i==243) {
            if (data_021040ac.result) return 52;
            warning=screen_hash(0);
            printf("warning=%08x lower=%08x menu=%08x\n",warning,screen_hash(1),menu);
        }
        if (done) {
            printf("warning confirm=%d frame=%d result=%d\n",confirm,i,data_021040ac.result);
            if (warning!=0xb59aadf2 || menu!=0x8234d8f3 || i!=(confirm?277:482) || data_021040ac.result!=1+confirm) return 53;
            return load_slot(story_save_path)?0:54;
        }
    }
    return 55;
}

static int room_test(void) {
    int result=play_test(0);
    if (result) return result;
    game_tick((Input){.pressed=2});
    for (int id=1;id<=6;id++) {
        int n=0;
        for (;n<N;n++) {
            int x=n%W,y=n/W;
            int pos=(y/8*32+x/8)*32+y%8*4+x%8/2;
            if (((room.tiles[pos]>>(4*(x&1)))&15)==id) break;
        }
        if (n==N) return 57;
        Input p={.touch=2,.x=n%W,.y=n/W};
        image(N,room.bg[1]);
        u32 before=screen_hash(1);
        if (room_selection(p)) return 58;
        u32 after=screen_hash(1);
        if (before==after) return 59;
        p.touch=3;
        if (room_selection(p)!=id) return 60;
        printf("room object=%d highlight=%08x\n",id,after);
    }
    room_selection((Input){.pressed=16});
    return room_selection((Input){.pressed=1})==5?0:61;
}

static int isolated_test(int mode) {
    char dir[64],path[96];
    for (int i=0;;i++) {
        if (i>=100) return 38;
        snprintf(dir,sizeof dir,"gx-test-%d",i);
#ifdef _WIN32
        if (!_mkdir(dir)) break;
#else
        if (!mkdir(dir,0700)) break;
#endif
    }
    snprintf(path,sizeof path,"%s/test.pc-save",dir);
    story_save_path=path;
    int result;
    if (mode==4 || mode==5) result=warning_test(mode-4);
    else if (mode==3) { result=play_test(0); if (!result) result=island_test(); }
    else result=mode?guided_test(mode==2):resume_test();
    story_save_path="gx.pc-save";
    remove(path);
#ifdef _WIN32
    _rmdir(dir);
#else
    rmdir(dir);
#endif
    return result;
}

#endif

/* Binary output is RGB555 little endian, top display first. */
static int trace_frames(void) {
#ifdef _WIN32
    if (_setmode(_fileno(stdout),_O_BINARY)<0) return 9;
#endif
    static u16 out[2*N];
    Input p={0};
    char line[96];
#ifdef GX_CHOICE
    int tick=0,previous=-1;
    int inspect=getenv("GX_TRACE_STATE")!=NULL;
    int map_trace=getenv("GX_TRACE_MAP")!=NULL;
    extern int script_pc(void);
    extern unsigned char data_ov000_021c758c[];
#endif
    while (fgets(line,sizeof line,stdin)) {
        if (sscanf(line,"%d%d%d%d",&p.pressed,&p.touch,&p.x,&p.y)!=4) return 9;
        int done=game_tick(p);
#ifdef GX_CHOICE
        if (inspect) {
            unsigned selection;
            memcpy(&selection,data_ov000_021c758c+0x2a8,4);
            int pc=script_pc();
            if (pc!=previous || (selection>>24)) fprintf(stderr,"state %d %d %u %u\n",tick,pc,selection>>24,(selection>>12)&15);
#ifdef GX_MAP_QUEUE
            if (map_trace) {
                const unsigned char *base=(const unsigned char *)&data_021040ac;
                int scene;
                memcpy(&scene,base+0xb64,4);
                static int previous_scene=-1;
                if (getenv("GX_COUNTER")) {
                    extern char data_02102aa0[4];
                    unsigned rng;
                    memcpy(&rng,data_02102aa0,4);
                    fprintf(stderr,"clock %d %d %u %u\n",tick,scene,data_021040ac.frame,rng);
                }
                if (scene==52 && getenv("GX_JANKEN_TRACE")) {
                    extern void trace_janken(int);
                    trace_janken(tick);
                    extern void trace_duel_boot(int);
                    trace_duel_boot(tick);
                }
                if (scene==52 && done<0 && getenv("GX_CAPTURE_DECKS")) {
                    FILE *f=fopen("duel-start.bin","wb");
                    if (!f || fwrite(base+0xc38,0x22c,1,f)!=1 ||
                        fwrite((unsigned char *)&data_02104f4c+4,4,1,f)!=1 || fclose(f)) return 9;
                    extern unsigned char data_ov002_022cf16c[],data_ov002_022ce950[];
                    f=fopen("duel-field.bin","wb");
                    if (!f || fwrite(base+0xb84,4,1,f)!=1 || fclose(f)) return 9;
                    f=fopen("duel-shuffled.bin","wb");
                    if (!f || fwrite(data_ov002_022cf16c,1,0x1dc0,f)!=0x1dc0 ||
                        fwrite(data_ov002_022ce950,1,0x81c,f)!=0x81c || fclose(f)) return 9;
                }
                if (scene==52 && getenv("GX_CHECK_OPPONENT")) {
                    FILE *f=fopen("encounter.bin",previous_scene==52?"ab":"wb");
                    if (!f || fwrite(&tick,4,1,f)!=1 || fwrite(base+0xba0,8,1,f)!=1 ||
                        fwrite(base+0xd54,264,1,f)!=1 || fwrite(base+0xc1e,26,1,f)!=1 ||
                        fclose(f)) return 9;
                }
                if (scene==52 && previous_scene==52) {
                    unsigned stage,level,count;
                    memcpy(&stage,base+0xba0,4);
                    memcpy(&level,base+0xba4,4);
                    memcpy(&count,base+0xd54,4);
                    fprintf(stderr,"duel-stage %d %u %u %u\n",tick,stage,level,count);
                }
                int entered=scene!=previous_scene;
                previous_scene=scene;
                if (scene==52 && entered) {
                    static const unsigned words[]={0xb84,0xb88,0xba0,0xbbc,0xbc0,0xbc4,0xbc8,0xc38,0xc40,0xc44,0xc48};
                    fprintf(stderr,"duel-setup %d",tick);
                    for (unsigned k=0;k<sizeof words/sizeof words[0];k++) {
                        unsigned value;
                        memcpy(&value,base+words[k],4);
                        fprintf(stderr," %u",value);
                    }
                    fputc('\n',stderr);
                }
            }
            if (map_trace && dispatched_overlay()==12) {
                extern int room_internal_step(void),room_internal_object(void);
                fprintf(stderr,"room-local %d %d %d\n",tick,room_internal_step(),pc);
                if (getenv("GX_TRACE_OBJECT"))
                    fprintf(stderr,"room-object %d %d %d %d\n",tick,room_internal_step(),pc,room_internal_object());
            }
#endif
            if (map_trace && dispatched_overlay()==12)
                fprintf(stderr,"room-state %d %d %d\n",tick,data_021040ac.step,data_021040ac.result);
            if (map_trace && dispatched_overlay()==11) {
                /* Overlay base offsets used by the independent state observer.
                 * 0x26c and 0x270 are target coordinates, not the player. */
                extern unsigned char data_ov011_021d4000[];
                static const unsigned offsets[]={0x238,0x23c,0x26c,0x270,0x2a0,0x2a4,
                    0x2ac,0x2b0,0x2bc,0x2c0,0x2c4};
                extern void *native_random_state(void);
                static unsigned long long last_seed;
                unsigned long long seed;
                memcpy(&seed,native_random_state(),sizeof seed);
                if (last_seed!=seed) {
                    fprintf(stderr,"map-random %d %llx\n",tick,seed);
                    last_seed=seed;
                }
#ifdef GX_MAP_QUEUE
                extern void effect_trace(int,int);
                effect_trace(tick,134);
                extern void native_radar_trace(int);
                native_radar_trace(tick);
#endif
                fprintf(stderr,"map-state %d %d",tick,pc);
                for (unsigned j=0;j<sizeof offsets/sizeof offsets[0];j++) {
                    unsigned value;
                    memcpy(&value,data_ov011_021d4000+offsets[j],4);
                    fprintf(stderr," %u",value);
                }
                fputc('\n',stderr);
            }
            previous=pc;
            tick++;
        }
#endif
        if (done<0) return 11;
        for (int j=0;j<2*N;j++) {
            u32 v=pixels[j];
            out[j]=((v>>19)&31)|((v>>6)&992)|((v<<7)&31744);
        }
        if (fwrite(out,sizeof out,1,stdout)!=1) return 10;
        if (done) return 0;
    }
    return ferror(stdin)?9:0;
}

int main(int argc,char **argv) {
#ifdef _WIN32
    char path[MAX_PATH];
    DWORD length=GetModuleFileNameA(NULL,path,sizeof path);
    if (!length || length>=sizeof path || !strrchr(path,'\\')) return 9;
    *strrchr(path,'\\')=0;
    if (!SetCurrentDirectoryA(path)) return 9;
    silent=argc>1;
#endif
#ifndef GX_PROTOTYPE
    // Native boot starts at title entry. The independent EUR boot has
    // counter 489 during step 0, then 490 at step 1 (RAM 021040e4).
    data_021040ac.frame=489;
    if (!event_open()) return 2;
    if (!map_open()) { fprintf(stderr,"Missing or invalid map.bin\n"); return 2; }
#endif
    if (!host_open()) {
        fprintf(stderr,"Missing or invalid title.bin. Run make resources.\n");
        return 2;
    }

    FILE *f;
#ifdef GX_PROTOTYPE
    if (argc==2 && !strcmp(argv[1],"--title-frames")) return title_frames();
#endif
    f=fopen("character.bin","rb");
    if (!f || fread(&art,1,sizeof art,f)!=sizeof art || memcmp(art.magic,"CHR2",4) ||
        art.deck[4]!=40 || art.deck[45] || art.deck[46]) {
        if (f) fclose(f);
        fprintf(stderr,"Invalid character.bin. Run make resources.\n");
        return 2;
    }
    fclose(f);
    for (int i=0;i<3040;i++) if (art.internal[i]>=1460) return 2;
#ifdef GX_PROTOTYPE
    card_bind_tables(art.internal,NULL);
#else
    extern int card_bind_properties(uint16_t *);
    if (!card_bind_properties(art.internal)) return 2;
#endif
    for (int i=0;i<7;i++) art.labels[i][31]=0;
    for (int i=0;i<40;i++) art.cards[i][79]=0;
    if (argc==2 && !strcmp(argv[1],"--trace")) return trace_frames();
#ifdef GX_PROTOTYPE
    if (argc==2 && !strcmp(argv[1],"--keys")) return test(0);
    if (argc==2 && !strcmp(argv[1],"--touch")) return test(1);
    f=fopen("story.bin","rb");
    if (!f || fread(&story,1,sizeof story,f)!=sizeof story || memcmp(story.magic,"BSC6",4)) {
        if (f) fclose(f);
        fprintf(stderr,"Invalid story.bin. Run make resources.\n");
        return 2;
    }
    fclose(f);
    for (int i=0;i<LINE_COUNT;i++) story.lines[i][255]=0;
    for (int i=0;i<ACTOR_COUNT;i++) story.names[i][31]=0;
    if (!story_valid()) return 29;
    if (!island_load()) { fprintf(stderr,"Invalid island.bin. Run make resources.\n"); return 2; }
    if (argc==2 && !strcmp(argv[1],"--scripts")) return bysc_test();
    f=fopen("room.bin","rb");
    if (!f || fread(&room,1,sizeof room,f)!=sizeof room || memcmp(room.magic,"ROM1",4)) {
        if (f) fclose(f);
        fprintf(stderr,"Invalid room.bin. Run make resources.\n");
        return 2;
    }
    fclose(f);
    for (int i=0;i<22;i++) room.texts[i][127]=0;
    f=fopen("duel.bin","rb");
    if (!f || fread(&db,1,sizeof db,f)!=sizeof db || memcmp(db.magic,"DUE2",4)) {
        if (f) fclose(f);
        fprintf(stderr,"Invalid duel.bin. Run make resources.\n");
        return 2;
    }
    fclose(f);
    card_bind_tables(art.internal,db.props);
    for (int i=0;i<1460;i++) db.names[i][95]=0;
    if (argc==2 && !strcmp(argv[1],"--duel-test")) {
        int result=play_test(0);
        if (result) return result;
        game_tick((Input){.pressed=2});
        game_tick((Input){.touch=1,.x=239,.y=98});
        game_tick((Input){.touch=1,.x=80,.y=80});
        game_tick((Input){0});
        if (stage!=DUEL) return 24;
        return duel_test();
    }
    if (argc==2 && !strcmp(argv[1],"--warning")) return isolated_test(4);
    if (argc==2 && !strcmp(argv[1],"--confirm")) return isolated_test(5);
    if (argc==2 && !strcmp(argv[1],"--room")) return room_test();
    if (argc==2 && !strcmp(argv[1],"--island")) return isolated_test(3);
    if (argc==2 && !strcmp(argv[1],"--guided")) return isolated_test(1);
    if (argc==2 && !strcmp(argv[1],"--guided-save")) return isolated_test(2);
    if (argc==2 && !strcmp(argv[1],"--class")) return class_test(0);
    if (argc==2 && !strcmp(argv[1],"--class-alt")) return class_test(1);
    if (argc==2 && !strcmp(argv[1],"--visit")) return chapter_test(0);
    if (argc==2 && !strcmp(argv[1],"--visit-alt")) return chapter_test(1);
    if (argc==2 && !strcmp(argv[1],"--resume-test")) return isolated_test(0);
    if (argc==1) load_slot("gx.pc-save");
    if (argc==2 && !strcmp(argv[1],"--new-game")) return play_test(0);
    if (argc==2 && !strcmp(argv[1],"--alternate")) return play_test(1);
#else
    if (argc>1 && !(argc==2 && !strcmp(argv[1],"--smoke"))) return 9;
#endif
#ifdef _WIN32
    return run(argc==2 && !strcmp(argv[1],"--smoke"));
#else
    return 1;
#endif
}
