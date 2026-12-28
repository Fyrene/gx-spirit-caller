/* Compile the original merge in the test only. Its two pointers widen with
 * the host compiler. No substituted loop, comparator or allocator. */
#define func_ov002_022ac8f0 eur_merge
#include "../../src/overlay002/func_ov002_022ac8f0.c"
#undef func_ov002_022ac8f0
extern const int gCardTableLength;
extern int Card_GetAttack(int),Card_GetDefence(int),Card_IsMonster(int),Card_GetFrame(int);
extern unsigned Card_GetLevel(int),Card_GetIcon(int);
_Static_assert(sizeof(ent_t)==4 && offsetof(PcMenu,count)==0x24 && offsetof(PcMenu,sort)==0x64 &&
               offsetof(PcMenu,entries)==offsetof(state_ov002_022ac8f0_t,f_68) &&
               offsetof(PcMenu,scratch)==offsetof(state_ov002_022ac8f0_t,f_6c),"EUR widened merge");
static int merge_cases(void) {
    static ent_t ref[1462],buf[732];
    static int words[1462],scratch[732];
    state_ov002_022ac8f0_t old={.f_68=ref,.f_6c=buf};
    PcMenu now={.entries=words,.scratch=scratch};
    CHECK(gCardTableLength==1460);
    for(int n=0;n<=1460;n++){
        for(int i=0;i<n+2;i++){
            ref[i].h[0]=n+1-i;
            ref[i].h[1]=(u16[]){0xffff,0x8000,0x7fff,0,1,1,0xffff,0}[i%8];
        }
        memcpy(words,ref,(n+2)*4);
        memset(buf,0x33,sizeof buf);
        memcpy(scratch,buf,sizeof scratch);
        eur_merge(&old,1,n);
        func_ov002_022ac8f0(&now,1,n);
        CHECK(!memcmp(words,ref,(n+2)*4) && !memcmp(scratch,buf,sizeof buf));
        CHECK(scratch[n/2+1]==0x33333333);
    }
    puts("1461 EUR merge comparisons");
    return 0;
}
static int sorted_lists(void){
    static int entries[1460];
    static ent_t expected[1460],work[731];
    state_ov002_022ac8f0_t ref={.f_68=expected,.f_6c=work};
    PcMenu *m=pc_menu_state();
    int live=duel_live_bytes(0);
    for(int kind=74;kind<=77;kind++){
        int collection=kind>=75;
        int n=collection?1459:255;
        data_ov002_022cdc78=(PcListState){.phase=collection?kind:1,.count=n};
        *m=(PcMenu){.mode=-data_ov002_022cdc78.phase,.count=n};
        if(collection) m->ids=entries;
        else m->entries=entries;
        for(int i=0;i<n;i++){
            int id=Card_GetId(n-i);
            CHECK(id>0);
            if(!collection) data_ov002_022cdc88[i]=(Ov002CardWord){.id=id};
            entries[i]=collection?id:n-i-1;
        }
        for(int sort=0;sort<8;sort++){
            for(int i=0;i<n;i++){
                int id=collection?entries[i]:data_ov002_022cdc88[entries[i]].id;
                int keys[]={collection?Card_GetSortOrder(id):entries[i],Card_GetSortOrder(id),
                    65535-Card_GetAttack(id)-Card_IsMonster(id),
                    65535-Card_GetDefence(id)-Card_IsMonster(id),
                    65535-(int)Card_GetLevel(id),Card_GetFrame(id),(int)Card_GetAttribute(id),
                    16*(int)Card_GetType(id)+(int)Card_GetIcon(id)};
                expected[i].h[0]=entries[i];
                expected[i].h[1]=(u16)keys[sort];
            }
            eur_merge(&ref,0,n-1);
            m->scroll=m->index=7;
            func_ov002_022ac9ec(m,sort);
            CHECK(m->sort==sort && !m->scroll && !m->index && !pc_menu_slider(m)->position);
            CHECK(!m->scratch && (collection?m->entries==NULL && m->ids==entries:m->entries==entries));
            for(int i=0;i<n;i++) CHECK(entries[i]==expected[i].h[0]);
            CHECK(duel_live_bytes(0)==live);
        }
        *m=(PcMenu){0};
    }
    data_ov002_022cdc78=(PcListState){0};
    return 0;
}
