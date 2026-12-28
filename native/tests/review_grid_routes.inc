static int island(void){
    int dist[5][5];
    signed char table[5][5][5];
    short points[6][6][2];
    CHECK(card_overlay_data(11,0x21d31d8-0x21c9d60,dist,sizeof dist));
    CHECK(card_overlay_data(11,0x21d323c-0x21c9d60,table,sizeof table));
    CHECK(card_overlay_data(11,0x21d32ba-0x21c9d60,points,sizeof points));
    MapWork *m=&gOv011_Map;
    m->view=VIEW_ISLAND;
    int reverse=0,total=0;
    for(int from=0;from<5;from++) for(int to=0;to<5;to++){
        m->playerArea=from+1;
        m->area=to+1;
        m->pathLength=17;
        m->hasPath=0;
        m->pathTime=53;
        Ov011_FindPathToArea(to+1);
        if(from==to){
            CHECK(!m->path && m->pathLength==17 && !m->hasPath && m->pathTime==53);
            continue;
        }
        CHECK(m->hasPath && !m->pathTime && m->pathLength==dist[from][to] && m->path);
        int n=0;
        for(int i=0;i<5 && table[from][to][i];i++){
            int section=table[from][to][i];
            int row=(section<0?-section:section)-1;
            CHECK(row>=0 && row<6);
            int length=0;
            while(length<6 && points[row][length][0]!=-1) length++;
            CHECK(length>0 && length<6);
            reverse+=section<0;
            for(int j=!!i;j<length;j++){
                int k=section<0?length-1-j:j;
                CHECK(n<m->path->count);
                Vec3 v=m->path->points[n++].position;
                CHECK(v.x==points[row][k][0]*4096 && v.y==points[row][k][1]*4096 && !v.z);
            }
        }
        CHECK(n==m->path->count);
        total+=n;
        Ov000_FreePath(m->path);
        m->path=NULL;
    }
    printf("25 routes, %d reversed sections and %d points\n",reverse,total);
    return 0;
}
static int people(void){
    unsigned insn;
    CHECK(card_overlay_data(11,0x21d12bc-0x21c9d60,&insn,4) && insn==0xe12fff1e);
    for(int used=0;used<1024;used++) for(int step=1;step<=11;step++){
        MapPerson *p=gOv011_People.people;
        memset(&gOv011_People,0,sizeof gOv011_People);
        for(int i=0;i<10;i++){
            p[i].used=(used>>i)&1;
            p[i].y=4096*((step*i)%11);
            p[i].order=31;
        }
        People before=gOv011_People;
        Ov011_SortPeople();
        unsigned seen=0;
        for(int i=0;i<10;i++) if(p[i].used){
            unsigned rank=18;
            for(int j=0;j<10;j++) rank+=p[j].used && p[j].y>p[i].y;
            if(step!=11) CHECK(p[i].order==rank);
            CHECK(p[i].order>=18 && p[i].order<28 && !(seen&(1u<<p[i].order)));
            seen|=1u<<p[i].order;
            before.people[i].order=p[i].order;
        }
        CHECK(!memcmp(&before,&gOv011_People,sizeof before));
    }
    puts("11264 person orderings");
    return 0;
}
extern u8 host_io[];
static int zoom(void){
    u8 pivot[5][2];
    CHECK(card_overlay_data(11,0x21d2fbe - 0x21c9d60,pivot,sizeof pivot));
    CHECK(!memcmp(pivot,&gOv011_ZoomCentres,sizeof pivot));
    MapWork *m=&gOv011_Map;
    unsigned cases=0;
    for(int value=0;value<=512;value++) for(int area=value?1:0;area<=(value?5:255);area++){
        for(int i=0;i<4;i++){
            int sx=i*121-105,sy=257-i*134;
            m->scroll.x=sx*4096+123;
            m->scroll.y=sy*4096+4001;
            m->highlight=area;
            int scale=4096+10*(value+(value*value+2048)/4096);
            int inv=((1LL<<44)/scale+0x80000)>>20;
            int px=value?pivot[area-1][0]:0,py=value?pivot[area-1][1]:0;
            int expected[4]={inv>>4,(inv>>4)<<16,
                (px*4096+(sx-px)*inv)>>4,(py*4096+(sy-py)*inv)>>4};
            memset(host_io+0x2f,0x6a,18);
            Ov011_ZoomIntoArea(value);
            CHECK(!memcmp(expected,host_io+0x30,16) && host_io[0x2f]==0x6a && host_io[0x40]==0x6a);
            cases++;
        }
    }
    printf("%u BG3 pivots including all identity highlights\n",cases);
    return 0;
}
