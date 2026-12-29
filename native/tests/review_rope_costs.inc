/* Skip presentation. The list still builds and selects its first entry. */
char *Card_GetTypeName(int id){assert(id==1);return "type";}
int Ov002_AskForMonsterType(int x,int y){assert(x==0xf1 && !y);return 1;}
void pc_request_text(int p,const char *s){assert((unsigned)p<2 && s);}
void pc_request_name(int p,const char *s){assert((unsigned)p<2 && s);}
int Ov002_StartScreenCommand(int cmd,int a,int b,int c){
    (void)a;(void)b;(void)c;assert(cmd>0);return 1;
}
extern void Ov002_CommandMoveCopy(void);
int Ov002_ShowHandCardPrompt(int x){assert(x==0xeb || x==0x14 || x==0x3d);return 1;}
extern void Ov002_CommandAddSlotEffect(void);
extern int Ov002_FilterHandDiscardOrSend(int,int,int);
static void costs(void){
    static const int costs[][3]={
        {0x15b1,3,0x223f684},{0x15b4,3,0x223f684},{0x15f9,3,0x223f684},
        {0x15fa,3,0x223f684},{0x15fc,3,0},{0x161c,3,0x2241400},
        {0x190e,3,0x223f684},{0x1953,3,0x223f684},{0x19f3,3,0x223f684},
        {0x1adf,3,0x223f684},{0x12f8,0,0x223f684},{0x12fe,0,0},
        {0x1321,0,0},{0x1326,0,0x223f684},{0x1461,0,0},
        {0x1470,0,0},{0x15a6,0,0},{0x15a8,0,0x223f684},
        {0x15ad,0,0},{0x15c7,0,0},{0x15e9,0,0x223f684},
        {0x1638,0,0x223fa20},{0x16a6,0,0},{0x179e,0,0},
        {0x1805,0,0},{0x1844,0,0x223f684},{0x1845,0,0x223fa20},
        {0x1848,0,0},{0x1849,0,0},{0x1851,0,0},
        {0x187a,0,0x223fa20},{0x1887,0,0x223f684},{0x188e,0,0},
        {0x192d,0,0x223f684},{0x19ae,0,0},{0x19b6,0,0},
        {0x19db,0,0x223f684},{0x1a42,0,0},{0x1a9b,0,0x223fa20},
        {0x16b2,3,0x223f684},{0x18c6,3,0x223f684},{0x1900,3,0},
        {0x191e,3,0x223fa20},{0x198c,3,0},
        {0x165f,0,0x223fb48},{0x1661,0,0x223fb48},
    };
    int saved=gOv002_DuelInfo[1],n=0,counters=0;
    u32 flags=gOv002_LinkState;
    for(int p=0;p<2;p++)for(int k=0;k<2;k++)
    for(unsigned i=0;i<sizeof costs/sizeof *costs;i++){
        int id=costs[i][0],count=id==0x1321?5:id==0x1326||id==0x1638||id==0x16a6?2:1;
        init(0,p,1);
        resumes=0;
        gOv002_DuelInfo[1]=p;
        gOv002_LinkState=0;
        D.phase=3;
        D.players[p].handCount=count+k;
        for(int h=0;h<count+k;h++){
            D.players[p].hand[h]=(Ov002CardWord){.id=0x1318,.index=3+h,.player=p};
            D.records[6+2*h+p].id=0x1318;
        }
        R.player=p;R.step=30;R.count=1;R.kind[0]=0x16;R.blocked=1;
        E.chain_active=1;E.secondary_count=1;E.chain_step=2;
        PcTrigger *t=E.entries+32;
        *t=(PcTrigger){.id=id,.mode=costs[i][1],.side=p,.slot=5,.index=4+p,.kind=22};
        PcTrigger *old=pc_swap_list_owner(t);
        assert(tick() && E.chain_step==4 && t->disabled);
        assert(D.requestActive && D.requestPlayer==p && D.requestValues[0]==count);
        int flags16=D.requestValues[1];
        assert(flags16==(i<39?16:i<43?24:48));
        if(flags16==24){
            assert(Q.count==1 && (Q.entries[0].number&32767)==0x36);
            Q.current=Q.entries[0];Q.count=0;
            Ov002_CommandAddSlotEffect();
        }
        for(int h=0;h<count;h++){
            assert(Ov002_FilterHandDiscardOrSend(p,11,0)==0x800);
            if(!h)assert(tick() && D.requestState==2);
            for(int answer=0;answer<2;answer++){
                assert(tick() && D.selectionKind==9);
                D.selectionActive=1;
                assert(tick() && E.chain_step==4 && D.requestState==3);
                if(answer)Ov002_RecordSelectedAction(p,11,0,11);
                else Ov002_ClearSelectionAction();
                assert(tick() && D.requestState==(answer?4:1));
                if(!answer)assert(tick() && D.requestState==2);
            }
            assert(tick() && Q.count==1 && D.requestState==2);
            assert(Q.entries[0].number==0x3f);
            Q.current=Q.entries[0];Q.next=1;
            Ov002_CommandMoveCopy();
            Q.count=0;
            assert((int)D.players[p].handCount==count+k-h-1);
        }
        assert(tick() && !D.requestActive && E.chain_step==4);
        assert(tick() && !resumes);
        assert(D.selectionDone && D.selectedArea==11 && !D.selectedIndex);
        if(id==0x161c || id==0x1638 || id==0x187a){
            assert(E.chain_step==5 && !t->blocked);
            assert(!!D.requestActive==(id==0x161c));
            if(id==0x161c){
                assert(D.requestKind==13 && tick() && D.requestState==1);
                D.dialogResult=1;
                assert(tick() && !D.requestActive);
                assert(tick() && Q.count==1 && (Q.entries[0].number&32767)==0x3a);
                Q.count=0; /* Acknowledge the counter command. */
                assert(tick() && D.requestActive && D.requestKind==18);
                assert(tick() && D.requestState==1);
                assert(tick() && D.requestState==2);
                assert(tick() && !D.requestActive);
                assert(tick() && E.chain_step==6 && t->blocked);
                counters++;
            }else{
                assert(tick() && E.chain_step==5 && gOv002_CardList.count>0);
                assert(!gOv002_CardList.index);
                assert(tick() && E.chain_step==6 && t->blocked);
            }
        }else{
            assert(E.chain_step==6 && t->blocked);
        }
        pc_swap_list_owner(old);
        n++;
    }
    gOv002_DuelInfo[1]=saved;
    gOv002_LinkState=flags;
    assert(n==184 && counters==4);
    printf("Rope indirect costs %d, counters %d\n",n,counters);
}
extern int Ov002_FilterRequestedTribute(int,int,int);
static void tributes(void){
    static const int rows[][3]={
        {0x11a6,3,1},{0x1386,3,2},{0x144b,3,2},{0x1455,3,2},
        {0x1565,3,1},{0x1627,3,1},{0x1319,0,1},{0x15ed,0,1},
        {0x175c,0,1},{0x195d,0,1},
    };
    int saved=gOv002_DuelInfo[1],n=0;
    u32 flags=gOv002_LinkState;
    for(int p=0;p<2;p++)for(int first=0;first<5;first++)
    for(unsigned i=0;i<sizeof rows/sizeof *rows;i++){
        int count=rows[i][2];
        init(0,p,1);
        resumes=0;
        gOv002_DuelInfo[1]=p;
        gOv002_LinkState=0;
        D.phase=3;
        D.players[p].handCount=1;
        D.players[p].hand[0]=(Ov002CardWord){.id=0x1318,.index=3,.player=p};
        D.records[6+p].id=0x1318;
        Ov002_RecordSelectedAction(p,11,0,11);
        for(int j=0;j<count;j++){
            D.players[p].slots[(first+j)%5]=(Ov002Slot){
                .card={.id=0xfa7,.player=p,.index=4+j},.active=1};
            D.records[8+2*j+p].id=0xfa7;
        }
        R.player=p;R.step=30;R.count=1;R.kind[0]=0x16;R.blocked=1;
        E.chain_active=1;E.secondary_count=1;E.chain_step=2;
        PcTrigger *t=E.entries+32;
        *t=(PcTrigger){.id=rows[i][0],.mode=rows[i][1],.side=p,.slot=5,.index=4+p,.kind=22};
        PcTrigger *old=pc_swap_list_owner(t);
        assert(tick() && E.chain_step==4 && t->disabled);
        assert(D.requestActive && D.requestKind==9 && D.requestValues[1]==count);
        assert(tick() && D.requestState==1);
        for(int j=0;j<count;j++){
            int slot=(first+j)%5;
            assert(!Ov002_FilterRequestedTribute(p,11,0));
            assert(Ov002_FilterRequestedTribute(p,slot,0)==0x800);
            assert(tick() && D.selectionKind==7);
            D.selectionActive=1;
            assert(tick() && D.requestState==2);
            Ov002_ClearSelectionAction();
            assert(tick() && !D.requestState && E.chain_step==4);
            assert(tick() && D.requestState==1 && !D.replyValues[p+1]);
            for(int r=0;r<=j;r++){
                int pos=(first+r)%5;
                assert(tick() && D.selectionKind==7);
                Ov002_RecordSelectedAction(p,pos,0,11);
                assert(tick() && D.requestState==3);
                assert(!Ov002_FilterRequestedTribute(p,pos,0));
                assert(tick() && D.requestState==(r+1<count?1:4));
            }
        }
        assert((int)Q.count==2*count);
        for(int j=0;j<count;j++){
            assert((Q.entries[2*j].number&32767)==0x46);
            assert((Q.entries[2*j+1].number&32767)==0x36);
        }
        assert(tick() && D.requestActive && E.chain_step==4);
        /* Acknowledge the queued departures, without running movement. */
        Q.count=0;
        assert(tick() && !D.requestActive && E.chain_step==4);
        assert(tick() && E.chain_step==6 && t->blocked && !resumes);
        assert((int)D.selectedArea==(first+count-1)%5 && D.players[p].handCount==1);
        pc_swap_list_owner(old);
        n++;
    }
    gOv002_DuelInfo[1]=saved;
    gOv002_LinkState=flags;
    assert(n==100);
    printf("Rope indirect tribute costs %d\n",n);
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    static DuelCardTables db;CardData_SetWork(&db);CardData_Load(-1);
    costs();
    tributes();
}
