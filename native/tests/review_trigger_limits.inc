#undef NDEBUG
#include <stdint.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "list_owner.h"
#include "commands/screen.h"
LegacyEvents data_ov002_022ce288;
#define CE288 (&data_ov002_022ce288)
#define secondary (CE288->entries+32)
_Static_assert(offsetof(LegacyEvents,entries[32])==0x300 &&
    offsetof(LegacyEvents,secondary_count)==0x480 &&
    offsetof(LegacyEvents,primary_count)==0x490 &&
    offsetof(LegacyEvents,chain_active)==0x598 &&
    offsetof(LegacyEvents,chain_step)==0x59c,"trigger fields");
static int match;
int func_ov002_021b4b64(int id){return id==match;}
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
/* SOURCE */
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
        func_ov002_0229cd70(b+s+gap,b+s,n);
        if(memcmp(a,b,sizeof a)){
            assert(gap>0 && gap<n);
            different++;
        }else same++;
    }
    assert(different);
    printf("copy %d equal %d different\n",same,different);
}
int main(void){
    copies();
    insertions();
    LegacyEvents *e=CE288;
    int equal=0,guard=0,overwritten=0;
    for(unsigned n=0;n<=48;n++)for(unsigned k=0;k<=n;k++){
        memset(e,0,sizeof *e);
        for(unsigned j=0;j<n;j++)
            assert(pc_insert_trigger(e->entries,48,&e->primary_count,0,0x1000+j,2+j,j)==PC_INSERTED);
        match=0x1000+k;
        e->chain_step=77;
        LegacyEvents before=*e;
        assert(eur()==1);
        LegacyEvents expected=*e;
        *e=before;
        int r=func_ov002_021e72a8();
        if(n<=32){
            assert(r==1 && !memcmp(e,&expected,sizeof *e));
            equal++;
        }else{
            assert(r==-1 && !memcmp(e,&before,sizeof *e));
            guard++;
            if(k<n && expected.entries[32].id!=match)overwritten++;
        }
    }
    assert(overwritten);
    printf("promotion %d equal %d guarded %d overwritten\n",equal,guard,overwritten);
}
