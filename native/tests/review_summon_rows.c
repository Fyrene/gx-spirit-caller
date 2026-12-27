/* Capture only the outgoing activation and command boundaries in this
 * executable. The selectors, table, row searches and adapters are game objects. */
#include "list_support/summon.h"
#include "card_list_storage.h"
#include "list_owner.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s (row=%d p=%d)\n",__LINE__,#x,i,p); return 1; } } while (0)
extern void func_ov002_02259ee8(int,int,int,int);
extern void func_ov002_02259b4c(int,int,int);
static unsigned seen,command,argument,extra,expected;
static int accept;
static int capture(unsigned a,unsigned b,unsigned c){
    ++seen;
    command=a;
    argument=b;
    extra=c;
    return a==expected && accept;
}
int func_ov002_021fd81c(unsigned a,u16 b,int c){return capture(a,b,c);}
int func_ov002_0226f4dc(int p,int key){return capture(p,key,0);}
int func_ov002_021e30b4(int a,int b,int c){return capture(a,b,c);}
int func_ov002_02271a78(int a,int b,int c){return capture(a,b,c);}
static int implicit(int id){
    return id==0x1315 || id==0x1449 || id==0x144c || id==0x1452 || id==0x1457;
}
int main(void){
    int trials=0;
    for(int i=0;i<27;i++)for(int p=0;p<2;p++){
        const PcSummonEntry *e=data_ov002_022c819c+i;
        int kind=e->kind,id=e->id,plain=implicit(id);
        CHECK((e->action==pc_summon_without_index)==plain);
        Ov002Duel *d=&data_ov002_022cf16c;
        memset(d,0,sizeof *d);
        memset(&data_ov002_022ce288,0,sizeof data_ov002_022ce288);
        Ov002Player *r=d->players+p;
        Ov002CardWord *row=kind==12?r->extra:kind==13?r->deck:r->grave;
        int n=kind==12?30:kind==13?80:110;
        if(kind==12)r->extraCount=n;
        if(kind==13)r->deckCount=n;
        if(kind==14)r->graveCount=n;
        for(int j=0;j<n;j++)row[j]=(Ov002CardWord){.id=4507,.index=j,.player=p};
        row[n-1].id=id;
        row[n-1].player=1-p;
        if(kind==14 && !plain)row[1].id=id;
        int key=2*(n-1)+1-p;
        unsigned packed=((unsigned)p<<31)|(plain?0x500000u:0x4e0000u)|id;
        int indexed=kind!=14 && !plain;
        expected=indexed?(unsigned)p:packed;
        for(accept=0;accept<=1;accept++){
            seen=0;
            CHECK(e->test(p,id)==accept);
            CHECK(seen==1 && command==expected && argument==(unsigned)(plain?0:key) && !extra);
            trials++;
            for(int block=0;block<2;block++){
                data_ov002_022ce288.reactions.count=1;
                data_ov002_022ce288.reactions.kind[0]=5+block;
                data_ov002_022cdc78.count=0;
                func_ov002_02259b4c(p,0,kind);
                int passed=accept && (!block || id==0x1aac || id==0x1b2c);
                int count=passed?(kind==14 && !plain?2:1):0;
                CHECK(data_ov002_022cdc78.count==count);
                for(int j=0;j<count;j++){
                    CHECK(data_ov002_022cdc88[j].id==id && data_ov002_022ce088[j]==(plain?16:kind));
                    CHECK(data_ov002_022cdc88[j].index==(plain?0:j?1:n-1));
                    CHECK(data_ov002_022cdc88[j].player==(plain||j?p:1-p));
                }
                trials++;
            }
        }
        data_ov002_022ce288.reactions.count=0;
        for(int k=1;k<=255;k+=127){
            seen=0;
            d->selectedCopy=d->selectedPlayer=-1;
            func_ov002_02259ee8(p,kind,id,k);
            CHECK(seen==1 && !extra);
            if(indexed){
                CHECK(command==1 && argument==1 && d->selectedCopy==k && d->selectedPlayer==p);
            }else{
                CHECK(command==packed && argument==(unsigned)(plain?0:k));
            }
            trials++;
        }
    }
    printf("%d summon table routing checks\n",trials);
    return 0;
}
