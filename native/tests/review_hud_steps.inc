/* Each independent reference starts at the same hardware and HUD state. */
static int transitions(void){
    static u8 expected[0x40000];
    unsigned calls=0;
    for(int phase=0;phase<=256;phase+=8) for(int mode=0;mode<6;mode++)
    for(int n=0;n<11;n++) for(int state=0;state<8;state++){
        const int deltas[]={-5000,-101,-100,-99,-1,0,1,99,100,101,5000};
        gOv002_DuelInfo[1]=state&1;
        gOv002_Duel.selectionKind=!!(state&2);
        duel_keys_update((state&4)?1:0);
        PcLifeHud a={.enabled=1,.visible=state&1,.held=!!(state&2),.progress=n%5,
            .first=n%2,.second=7,.scale=phase,.mode=mode,.delay=n==3,
            .life={0,n*17},.delta={deltas[n],-deltas[n]},.change={4,5},
            .portrait={mode?2:1,mode?2:1},.timer={2,0},
            .slide={n*16,n*16},.character={1,2}}, b=a;
        static_reference_394c((char *)&a);
        Ov002_UpdateDuelStatus(&b);
        CHECK(!memcmp(&a,&b,sizeof a));
        calls++;
    }
    for(int local=0;local<2;local++){
        gOv002_DuelInfo[1]=local;
        PcLifeHud a={.enabled=1,.visible=1,.character={1,2},.timer={1,1},
            .portrait={1,2},.first=local,.second=4,.slide={128,128}},b=a;
        memset(host_obj_tiles[0],0xa7,sizeof expected);
        static_reference_394c((char *)&a);
        memcpy(expected,host_obj_tiles[0],sizeof expected);
        memset(host_obj_tiles[0],0xa7,sizeof expected);
        Ov002_UpdateDuelStatus(&b);
        CHECK(!memcmp(&a,&b,sizeof b) && !memcmp(expected,host_obj_tiles[0],sizeof expected));
        CHECK(!b.timer[0] && !b.timer[1] && !b.portrait[0] && !b.portrait[1]);
        calls++;
    }
    for(int view=0;view<2;view++) for(int side=0;side<2;side++)
    for(int kind=0;kind<3;kind++) for(int prior=0;prior<3;prior++){
        PcLifeHud a={.visible=view,.character={1,2},.portrait={prior,prior}},b=a;
        struct FuncOv002022b36f0Self raw={0};
        memcpy(&raw,&a,sizeof a);
        memset(host_obj_tiles[0],0xa7,sizeof expected);
        static_reference_36f0(&raw,side,kind);
        memcpy(expected,host_obj_tiles[0],sizeof expected);
        memset(host_obj_tiles[0],0xa7,sizeof expected);
        Ov002_SetDuelistExpression(&b,side,kind);
        CHECK(!memcmp(&raw,&b,sizeof b) && !memcmp(expected,host_obj_tiles[0],sizeof expected));
        CHECK(b.timer[side]==60 && b.portrait[side]==kind);
    }
    printf("%u HUD steps and 36 portrait refreshes\n",calls);
    return 0;
}
static int display(void){
    unsigned words[6];
    CHECK(card_overlay_data(2,0x022b303c-0x021aa4a0,words,sizeof words));
    CHECK(words[2]==0xe59f014c && words[4]==0xe1d005b2 && words[5]==0xe3500000);
    CHECK(card_overlay_data(2,0x022b303c+0x15c-0x021aa4a0,words,4) && words[0]==0x02104bac);
    static u8 io[8192],tiles[2][0x40000],pal[2048];
    for(int state=0;state<64;state++){
        PcLifeHud a={.enabled=state&1,.visible=1,.character={1,2},.portrait={1,2},
            .first=(state>>2)&1,.second=state%6,.countdown=state&8},b=a;
        gOv002_DuelInfo[1]=(state>>3)&1;
        gSharedState.duelType=(state>>4)&3;
        gSharedState.duelResult=state%3+1;
        duel_keys_update(state&16);
        duel_keys_update(state&16);
        for(int t=0;t<2;t++){
            memset(host_io,0,8192);
            memset(host_obj_tiles,0xa5,sizeof tiles);
            memset(host_palette,0xa5,sizeof pal);
            memset(host_io,state*13,96);
            if(!t){
                static_reference_303c((char *)&a,(state>>1)&1);
                memcpy(io,host_io,sizeof io);
                memcpy(tiles,host_obj_tiles,sizeof tiles);
                memcpy(pal,host_palette,sizeof pal);
            } else {
                Ov002_SetDuelStatusVisible(&b,(state>>1)&1);
                CHECK(!memcmp(&a,&b,sizeof b) && !memcmp(io,host_io,sizeof io));
                CHECK(!memcmp(tiles,host_obj_tiles,sizeof tiles) && !memcmp(pal,host_palette,sizeof pal));
            }
            CHECK(!duel_live_bytes(0));
        }
    }
    puts("64 HUD display transitions");
    return 0;
}
static int images(const char *path){
    FILE *f=fopen(path,"rb");
    CHECK(f);
    unsigned char args[4],pal[2048];
    static unsigned char obj[2][0x40000];
    for(int i=0;i<1278;i++){
        memset(obj,0xa5,sizeof obj);
        memset(pal,0xa5,sizeof pal);
        memcpy(host_obj_tiles,obj,sizeof obj);
        memcpy(host_palette,pal,sizeof pal);
        CHECK(fread(args,1,4,f)==4 && fread(obj,1,0x7400,f)==0x7400);
        CHECK(fread(pal+512,1,512,f)==512);
        int a=args[1],b=args[2],c=args[3],local=i/2%2;
        gOv002_DuelInfo[1]=local;
        PcLifeHud hud={.visible=1};
        switch(args[0]){
        case 1:{
            int side=local^(c&1);
            if(c&2) hud.character[side]=a;
            unsigned looks=((a-1)/10+1)*32+(a-1)%10+1;
            gSave.looks=(c&1)?32:looks;
            gSharedState.opponentLooks=(c&1)?looks:32;
            Ov002_LoadDuelistPortrait(&hud,side,b);
            CHECK(hud.portrait[side]==b);
            break;
        }
        case 2:
            hud.first=local^b;
            Ov002_LoadStatusPhase(&hud,a);
            break;
        case 3:
            gSave.language=a;
            gSharedState.duelType=b?3:0;
            Ov002_LoadResultBanner(&hud,c,1);
            break;
        case 4:
            gSave.language=a;
            gSharedState.duelType=b;
            memcpy(&gSharedState.gameNumber,&c,4);
            Ov002_LoadDuelStatusSprites(&hud);
            break;
        default: return 1;
        }
        if(memcmp(host_obj_tiles,obj,sizeof obj)||memcmp(host_palette,pal,sizeof pal)){
            fprintf(stderr,"sheet %d: type %u args %d %d %d\n",i,args[0],a,b,c);
            return 1;
        }
        CHECK(!duel_live_bytes(0));
    }
    CHECK(fgetc(f)==EOF && !ferror(f) && !fclose(f));
    puts("1278 EUR HUD sheets, both OBJ banks and palettes");
    return 0;
}
