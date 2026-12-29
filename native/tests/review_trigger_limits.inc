#include <stdlib.h>
#undef NDEBUG
#include <stdint.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "list_owner.h"
#include "commands/screen.h"
LegacyEvents gOv002_Chain;
#define CE288 (&gOv002_Chain)
#define secondary (CE288->entries+32)
_Static_assert(offsetof(LegacyEvents,entries[32])==0x300 &&
    offsetof(LegacyEvents,secondary_count)==0x480 &&
    offsetof(LegacyEvents,primary_count)==0x490 &&
    offsetof(LegacyEvents,chain_active)==0x598 &&
    offsetof(LegacyEvents,chain_step)==0x59c,"trigger fields");

/* 02094688 forward access order. Use the same halfword carry across
 * the odd-source loop and snapshot each word before its store. */
static void forward(void *dst,const void *src,int n){
    unsigned char *d=dst;
    const unsigned char *s=src;
    if(!n)return;
    if((uintptr_t)d&1){
        *d++=*s++;
        if(!--n)return;
    }
    if((uintptr_t)s&1){
        unsigned char carry=*s++;
        while(n>=2){
            unsigned char lo=s[0],hi=s[1];
            d[0]=carry;d[1]=lo;carry=hi;
            s+=2;d+=2;n-=2;
        }
        if(n)*d=carry;
        return;
    }
    while(n>=2){
        int width=(((uintptr_t)s|(uintptr_t)d)&3)||n<4?2:4;
        unsigned char word[4];
        memcpy(word,s,width);memcpy(d,word,width);
        n-=width;s+=width;d+=width;
    }
    if(n)*d=*s;
}
int Ov002_IsSummonResponseCard(int);
/* SOURCE */
static void duplicate_prefix(void){
    LegacyEvents *e=CE288;
    unsigned counts[]={49,50,255,65535,UINT32_MAX};
    int n=0;
    for(unsigned i=0;i<5;i++)for(unsigned slot=0;slot<48;slot++)
    for(unsigned key=2;key<=511;key++){
        memset(e,0,sizeof *e);
        e->primary_count=counts[i];
        e->entries[slot].id=0x18ec;
        e->entries[slot].copy_bits=0x803fu|(key<<6);
        LegacyEvents before=*e;
        /* EUR always returns at this slot, before an invalid access. */
        local_insert(0,0x18ec,key,123);
        assert(!memcmp(e,&before,sizeof *e));
        assert(pc_insert_trigger(e->entries,48,&e->primary_count,0,0x18ec,key,123)==PC_DUPLICATE);
        assert(pc_insert_trigger(e->entries,48,&e->primary_count,0,0x18ec,key+512,123)==PC_FULL);
        assert(pc_insert_trigger(e->entries,48,&e->primary_count,0,0x1460,key,123)==PC_FULL);
        assert(!memcmp(e,&before,sizeof *e));
        n++;
    }
    assert(n==122400);
    printf("primary prefix %d duplicates, %d guarded misses\n",n,2*n);
}
static void insertions(void){
    LegacyEvents *e=CE288;
    int pairs=0,full=0;
    for(int sec=0;sec<=1;sec++)for(int n=0;n<=48;n++)
    for(int m=0;m<=16;m++)for(int kind=0;kind<2;kind++)
    for(unsigned idx=2;idx<514;idx+=7){
        memset(e,0,sizeof *e);
        e->primary_count=n;
        e->secondary_count=m;
        u32 packed=(idx*0x9e370000u)|(kind?0x18ec:0x1460);
        if(n){
            e->entries[n-1].id=packed;
            e->entries[n-1].copy=idx;
        }
        LegacyEvents before=*e;
        PcInsertResult r=pc_insert_trigger(e->entries+(sec?32:0),sec?16:48,
            sec?&e->secondary_count:&e->primary_count,sec,packed,idx,~packed);
        if(r==PC_FULL){
            assert((sec?m==16:n==48) && !memcmp(&before,e,sizeof *e));
            full++;
            continue;
        }
        LegacyEvents expected=*e;
        *e=before;
        local_insert(sec,packed,idx,~packed);
        assert(!memcmp(e,&expected,sizeof *e));
        pairs++;
    }
    printf("local insertions %d equal, %d capacity guards\n",pairs,full);
}
static void copies(void){
    int different=0,same=0;
    for(int n=0;n<=128;n++)for(int s=132;s<136;s++)
    for(int gap=-128;gap<=128;gap++){
        _Alignas(4) unsigned char a[400],b[400];
        for(unsigned j=0;j<sizeof a;j++)a[j]=j*71;
        memcpy(b,a,sizeof a);
        forward(a+s+gap,a+s,n);
        Ov002_CopyDuelBytes(b+s+gap,b+s,n);
        if(memcmp(a,b,sizeof a)){
            assert(gap>0 && gap<n);
            different++;
        }else same++;
    }
    assert(!different && same==132612);
    printf("copy %d equal %d different\n",same,different);
}
int main(void){
    copies();
    duplicate_prefix();
    insertions();
    LegacyEvents *e=CE288;
    int equal=0,guard=0,overwritten=0;
    const unsigned ids[]={0x12fd,0x1300,0x1517,0x1932,0x1a38,0x1b06};
    for(unsigned v=0;v<6;v++)
    for(unsigned n=0;n<=48;n++)for(unsigned k=0;k<=n;k++){
        memset(e,0,sizeof *e);
        for(unsigned j=0;j<n;j++)
            assert(pc_insert_trigger(e->entries,48,&e->primary_count,0,(j==k?ids[v]:0x1000+j)|(j<<16),2+j,j)==PC_INSERTED);
        e->secondary_count=16;
        e->chain_active=1;
        e->chain_step=77;
        LegacyEvents before=*e;
        assert(eur()==1);
        LegacyEvents expected=*e;
        *e=before;
        int r=Ov002_StartSummonResponseChain();
        assert(r==1 && !memcmp(e,&expected,sizeof *e));
        equal++;
        if(n>32 && k<n && expected.entries[32].id!=ids[v])overwritten++;
    }
    const unsigned invalid[]={49,50,255,65535,UINT32_MAX};
    for(int i=0;i<5;i++){
        e->primary_count=invalid[i];
        LegacyEvents before=*e;
        assert(checked_promotion()==-1 && !memcmp(e,&before,sizeof *e));
        guard++;
    }
    assert(equal==7350 && overwritten==2970 && guard==5);
    printf("promotion %d equal %d guarded %d overwritten\n",equal,guard,overwritten);
}
