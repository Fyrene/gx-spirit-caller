#undef NDEBUG
#include <assert.h>
#include <string.h>
#include "pc/effects/query.c"
LegacyEvents data_ov002_022ce288;
Ov002Duel data_ov002_022cf16c;
static PcTrigger *current;
PcTrigger *pc_list_owner(void){return current;}
static int result,reads;
int func_ov002_02257a44(void *p){assert(p==current);reads++;return result;}
int Ov002_CountSpellsAndTraps(int p){assert(p!=current->side);reads++;return result;}
/* SOURCES */
u16 Ov002_GetTargetSlot(PcTrigger *p,int i){
    assert(p==current||p==current-1);reads++;return target(p,i);
}
int main(void){
    int n=0;
    for(int id=0;id<8192;id++)
    for(int j=0;j<128;j++){
        current=&data_ov002_022ce288.entries[1+j%47];
        *current=(PcTrigger){.id=id,.location=(u16)(j*3179),.target_count=j%12,.extra=127};
        current[-1].slot=j%32;
        current->target_slots[2]=j%3;current->target_slots[0]=j%2;
        data_ov002_022ce288.list_ring[127]=(j%16)*2;
        data_ov002_022cf16c.players[1-current->side].slots[9-current->slot%5].card.id=j&2;
        result=j&4;reads=0;
        int r=eur_query((struct node *)current),m=reads;reads=0;
        assert(func_ov002_021b59b0(current)==r && m==reads);n++;
    }
    int ids[]={0x162b,0x1a35,0x1a28,0x1afe,0x12fd,0x1517,0x1a9f,0x14de,0x1298,0x1a80};
    for(int k=0;k<10;k++)
    for(int i=1;i<48;i++)
    for(int j=0;j<512;j++){
        current=&data_ov002_022ce288.entries[i];
        *current=(PcTrigger){.id=ids[k],.side=j&1,.slot=(j>>1)&31,.kind=(j>>2)&63,.mode=(j>>6)&3,
            .target_count=j%13,.extra=j%128};
        current[-1].slot=(i+j)%32;
        current->target_slots[2]=j%3;current->target_slots[0]=(j>>1)%3;
        data_ov002_022ce288.list_ring[j%128]=j&31;
        data_ov002_022cf16c.players[1-current->side].slots[9-current->slot%5].card.id=j&256;
        result=j&8;reads=0;
        int r=eur_query((struct node *)current),m=reads;reads=0;
        assert(func_ov002_021b59b0(current)==r && m==reads);n++;
    }
    printf("%d query pairs\n",n);
    n=0;
    int base=0;
    for(int idx=32;idx<48;idx++)
    for(int p=0;p<2;p++)
    for(int slot=0;slot<16;slot++)
    for(int j=0;j<256;j++){
        current=&data_ov002_022ce288.entries[idx];
        assert(previous_owner(0)==(idx==32?NULL:current-1));
        current[-1]=(PcTrigger){.side=1-p,.target_count=1+j%12,.extra=j%128};
        memset(data_ov002_022ce288.list_ring,0,sizeof data_ov002_022ce288.list_ring);
        int last=current[-1].target_count-1;
        u16 *dst=last<5?&current[-1].target_slots[last]:&data_ov002_022ce288.list_ring[(last-5+j)%128];
        *dst=2*slot+p;reads=0;
        int r=eur_previous(p,slot),m=reads;reads=0;
        assert(r==1);
        int q=func_ov002_0228dc90(p,slot);
        if(idx==32){assert(q==r && m==reads);base++;}
        else{assert(q==r && m==reads);n++;}
    }
    assert(n==122880 && base==8192);
    printf("%d prior-owner matches, %d base matches\n",n,base);
}
