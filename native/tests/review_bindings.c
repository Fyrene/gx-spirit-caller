/* Cross-check selection address identity through the production registry. */
#include "request/request.h"
#include "attack/stats.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
extern int func_ov002_021f9624(int,int,int),func_ov002_02229dcc(int,int,int);
extern int func_ov002_022476e8(int,int,int),func_ov002_022477a0(int,int,int);
extern int func_ov002_02270ba0(int,int,int),func_ov002_02270ca8(int,int,int);
int main(void) {
    const struct { int addr,kind; TargetFilter filter; } rows[]={
        {0x021f9624,7,func_ov002_021f9624},{0x02229dcc,7,func_ov002_02229dcc},
        {0x022476e8,9,func_ov002_022476e8},{0x022477a0,9,func_ov002_022477a0},
        {0x02270ba0,7,func_ov002_02270ba0},{0x02270ca8,7,func_ov002_02270ca8},
    };
    for (unsigned i=0;i<sizeof rows/sizeof rows[0];i++) {
        int n=pc_request_reference(rows[i].filter);
        CHECK(n==rows[i].addr);
        CHECK(pc_request_filter(rows[i].kind,n)==rows[i].filter);
        CHECK(!pc_request_filter(16-rows[i].kind,n));
        CHECK(!pc_request_filter(rows[i].kind,n+4));
    }
    AttackStatsBank *bank=&data_ov002_022cd538;
    unsigned char bytes[484]={0};
    memset(bank,0,sizeof *bank);
    for (int i=0;i<11;i++) {
        Ov002CardStats *s=i==10?&bank->trailing:&bank->cards[i/5][i%5];
        int atk=-301-i,def=900+i;
        s->attack=atk;
        s->defense=def;
        memcpy(bytes+44*i+20,&atk,4);
        memcpy(bytes+44*i+24,&def,4);
        CHECK(!memcmp(bank,bytes,sizeof bytes));
    }
    CHECK(pc_battle_stats(0,5)==&bank->cards[1][0]);
    CHECK(pc_battle_stats(1,5)==&bank->trailing);
    puts("6 filter IDs, 12 rejected keys, 11 attack records");
    return 0;
}
