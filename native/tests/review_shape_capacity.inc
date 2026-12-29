#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "card_model.h"
#include "script_request.h"
static Requests q;
static int submitted,accepted;
int LoadQueue_AddOrReplace(Request *r){
    submitted++;
    return accepted=pc_submit_request(&q,r,NULL);
}
/* SOURCE */
int main(void){
    int pairs=0,rejected=0,replaced=0;
    for(int start=0;start<144;start++)for(int n=0;n<144;n++){
        q=(Requests){.start=start,.end=start};
        for(int i=0;i<n;i++){
            Request r={.name="other",.a=i+1,.b=10};
            assert(pc_submit_request(&q,&r,NULL));
        }
        Requests before=q;
        for(int kind=0;kind<4;kind++)for(int bits=0;bits<4;bits++){
            PcCardObject o={.shape={.texture=kind==0?NULL:kind==1?"":"shape",
                .texture_address=kind==2?n:300,.palette=10,.options=bits},.flags=5};
            q=before;submitted=accepted=0;
            assert(eur(&o)==1);
            Requests after=q;
            int sent=submitted,ok=accepted,flags=o.flags;
            q=before;submitted=accepted=0;o.flags=5;
            int status=Script_QueueModelLoad(&o);
            assert(sent==submitted && ok==accepted && q.start==after.start && q.end==after.end);
            for(int i=0;i<144;i++){
                Request *p=q.entries+i,*r=after.entries+i;
                assert(p->a==r->a && p->b==r->b && p->arg==r->arg && p->callback==r->callback);
                assert(!memcmp(p->name,r->name,32) && p->type==r->type && p->sub==r->sub && p->data==r->data);
            }
            assert(status==1 && flags==o.flags);
            if(sent && !ok && kind>=2){
                assert(n==143 && flags==1029);
                rejected++;
            }
            if(n==143 && ok)replaced++;
            if(ok){
                int pos=(q.end+143)%144;
                Request *entry=&q.entries[pos];
                assert(entry->arg==&o && entry->callback);
                entry->callback(entry->arg);
                assert(o.flags==5);
            }
            pairs++;
        }
    }
    assert(pairs==331776 && rejected==720 && replaced==144);
    printf("shape requests %d equal, %d full rejections, %d full replacements\n",pairs,rejected,replaced);
}
