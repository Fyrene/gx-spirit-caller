#include "list_owner.h"
#include <stdio.h>
#include <string.h>
extern void eur_primary(u32,int), eur_secondary(u32,int,void *);
extern void Ov002_QueueEffectForEvent(u32,int),Ov002_AppendChainReply(u32,int,void *);
extern void eur_insert(int,u32,int,u32),Ov002_QueuePackedEffect(int,u32,int,u32);
extern PcTrigger gOv002_ChainLinks[];
_Static_assert(offsetof(LegacyEvents,reactions.kind)==0x5dc &&
               offsetof(LegacyEvents,reactions.value)==0x5fc,"EUR reaction arrays");
#define CHECK(x) do { if(!(x)){ fprintf(stderr,"pair line %d: %s\n",__LINE__,#x); return 1; } } while(0)
/* Build both lists through the reaction producers. A primary entry in
 * 32..47 and a secondary entry in 0..15 share one physical destination. */
#ifndef GX_ORDINARY_ONLY
static int interleave(void){
    LegacyEvents *e=&gOv002_Chain;
    int pairs=0,alias=0,dupes=0;
    for(int reverse=0;reverse<2;reverse++)for(int n=0;n<=48;n++)
    for(int m=0;m<=16;m++)for(int side=0;side<2;side++){
        *e=(LegacyEvents){.list_start=127,.owner_handle=0x5a5a,.first_result=123};
        for(int batch=0;batch<2;batch++){
            int secondary=reverse^batch;
            for(int j=0;j<(secondary?m:n);j++){
                int key=2*(j+1+secondary*48)+side;
                u32 packed=((u32)side<<31)|((j%11)<<16)|0x18ec;
                LegacyEvents before=*e;
                /* Current EUR C declares pending[32]. Above that only
                 * check the port's own shared backing store invariants. */
                int comparable=secondary || j<32;
                if(secondary)eur_secondary(packed,key,NULL);
                else if(comparable)eur_primary(packed,key);
                LegacyEvents expected=*e;
                *e=before;
                if(secondary)Ov002_AppendChainReply(packed,key,NULL);
                else Ov002_QueueEffectForEvent(packed,key);
                if(comparable)CHECK(!memcmp(&expected,e,sizeof expected));
                CHECK(e->entries[(secondary?32:0)+j].copy==key);
                pairs++;
            }
        }
        CHECK(e->primary_count==(unsigned)n && e->secondary_count==(unsigned)m);
        for(int j=0;j<n;j++){
            int overlap=j>=32 && j-32<m;
            unsigned key=2*(j+1+(overlap && !reverse?16:0))+side;
            alias+=overlap;
            CHECK(e->entries[j].copy==key);
            LegacyEvents before=*e;
            if(n<=32)eur_primary(0x18ec,key);
            CHECK(!memcmp(&before,e,sizeof before));
            Ov002_QueueEffectForEvent(0x18ec,key);
            CHECK(!memcmp(&before,e,sizeof before));
            dupes++;
        }
    }
    CHECK(pairs==106624 && alias==5984 && dupes==79968);
    printf("shared lists %d appends %d aliases %d duplicate returns\n",pairs,alias,dupes);
    return 0;
}

/* Index zero and one trigger a search before even the empty-ID test.
 * Two copies on the preferred side and one on the other distinguish
 * side-first from globally increasing order. */
static int lookups(void){
    LegacyEvents *e=&gOv002_Chain;
    Ov002Duel *d=&gOv002_Duel;
    int total=0;
    for(unsigned side=0;side<2;side++)for(int key=0;key<=1;key++)
    for(unsigned pos=0;pos<128;pos++)for(int pattern=0;pattern<4;pattern++)
    for(int secondary=0;secondary<2;secondary++)for(int pass=0;pass<2;pass++){
        unsigned id=pattern?0x18ec:0;
        u32 packed=(side<<31)|0x7fff0000u|id;
        memset(d->records,0,sizeof d->records);
        unsigned want=0;
        if(pattern>=2){
            want=2*(127-pos)+1-side;
            d->records[want].id=id;
        }
        if(pattern==3){
            want=2*pos+side;
            d->records[want].id=d->records[254+side].id=id;
        }
        *e=(LegacyEvents){.primary_count=pass?48:32,.secondary_count=pass?15:0};
        e->entries[31]=(PcTrigger){.id=0x18ec,.copy=pass?want:want+1};
        LegacyEvents before=*e;
        if(secondary || !id || pass)eur_insert(secondary,packed,key,~packed);
        LegacyEvents expected=*e;
        *e=before;
        Ov002_QueuePackedEffect(secondary,packed,key,~packed);
        if(secondary || !id || pass)CHECK(!memcmp(e,&expected,sizeof expected));
        if(!id || (!secondary && pass))CHECK(!memcmp(e,&before,sizeof before));
        else{
            unsigned dest=secondary?32+before.secondary_count:before.primary_count;
            PcTrigger *r=e->entries+dest;
            CHECK(r->id==id && r->copy==want && r->side==side && r->slot==31);
            CHECK(r->kind==63 && r->mode==3 && r->flag14 && r->value==~packed);
        }
        total++;
    }
    CHECK(total==8192);
    printf("fallback lookup %d insertion pairs\n",total);
    return 0;
}
#endif
int main(void){
    LegacyEvents *e=&gOv002_Chain, before, expected;
    CHECK(e->entries+32==gOv002_ChainLinks);
#ifndef GX_ORDINARY_ONLY
    CHECK(!interleave() && !lookups());
#endif
    unsigned pairs=0, inserts=0;
    PcTrigger prev={.id=4507};
    for(int path=0;path<3;path++) for(unsigned n=0;n<=32;n++)
    for(int lp=3000;lp<=3001;lp++) for(unsigned k=0;k<64;k++){
        *e=(LegacyEvents){0};
        unsigned side=k&1;
        gOv002_Duel.players[1-side].lifePoints=lp;
        gOv002_Duel.players[side].lifePoints=6000-lp+1;
        u32 packed=(side<<31)|(k<<25)|((k&2)<<23)|((k&28)<<19)|((31-k%32)<<16)|0x1460;
        int idx=2+k*8;
        e->reactions.count=n;
        for(unsigned j=0;j<n;j++){
            e->reactions.kind[j]=(j==n-1 && k<32)?0x23:0x41+j;
            e->reactions.value[j]=0xcdef0000u+j;
        }
        void *q=path==2?&prev:NULL;
        before=*e;
        if(path) eur_secondary(packed,idx,q); else eur_primary(packed,idx);
        expected=*e;
        *e=before;
        if(path) Ov002_AppendChainReply(packed,idx,q); else Ov002_QueueEffectForEvent(packed,idx);
        CHECK(!memcmp(&expected,e,sizeof expected));
        CHECK(e->secondary_count==(path!=0) && e->primary_count==(path==0));
        PcTrigger t=e->entries[path?32:0];
        CHECK(t.id==0x1460 && t.copy==idx && t.side==side);
        CHECK(t.value==(!n?0:((k&12) || lp>3000)?0xcdef0000u:k<32?0xcdef0000u+n-1:0));
        pairs++;
    }
    for(int sec=0;sec<2;sec++) for(unsigned n=0;n<(sec?16u:32u);n++)
    for(unsigned k=0;k<512;k++){
        *e=(LegacyEvents){0};
        if(sec) e->secondary_count=n; else e->primary_count=n;
        memset(e->entries,0xa5,sizeof e->entries);
        u32 word=(k*0x9e370000u)|0x1460;
        int idx=2+k;
        if(n && (k&1)){
            e->entries[n-1].id=0x1460;
            e->entries[n-1].copy=idx;
        }
        before=*e;
        eur_insert(sec,word,idx,~word);
        expected=*e;
        *e=before;
        Ov002_QueuePackedEffect(sec,word,idx,~word);
        CHECK(!memcmp(&expected,e,sizeof expected));
        inserts++;
    }
    printf("%u EUR reaction pairs and %u in-capacity insertions\n",pairs,inserts);
}
