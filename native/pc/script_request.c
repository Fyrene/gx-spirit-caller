#include "script_request.h"

/* EUR 02022b74. A replacement keeps its queue position, even at capacity. */
static int same_target(const Request *a, const Request *b)
{
    if (a->type != b->type) return 0;
    switch (a->type) {
    case 0: return a->a==b->a && a->b==b->b;
    case 1: case 2:
        return a->sub->mode==b->sub->mode && a->sub->a==b->sub->a &&
               a->sub->b==b->sub->b && a->sub->flag==b->sub->flag;
    default: return 0;
    }
}

static int next_request(int i) { return (i+1)%PC_REQUEST_COUNT; }

int pc_submit_request(Requests *r, const Request *request, void (*release)(void *))
{
    if (!request->name[0]) return 0;
    for (int i=r->start; i!=r->end; i=next_request(i)) {
        Request *entry=&r->entries[i];
        if (!same_target(entry,request)) continue;
        if (entry->data) release(entry->data);
        *entry=*request;
        return 1;
    }
    if (next_request(r->end)==r->start) return 0;
    r->entries[r->end]=*request;
    r->end=next_request(r->end);
    return 1;
}

/* EUR 02022d54. Invalidate the matching fields without consuming a slot. */
int pc_cancel_request(Requests *r, const Query *q)
{
    if (q->type!=0) return 0;
    for (int i=r->start; i!=r->end; i=next_request(i)) {
        Request *e=&r->entries[i];
        if (e->arg!=q->id) continue;
        if (e->type==0) {
            if (q->mode==0 || q->mode==1) e->a=-1;
            if (q->mode==0 || q->mode==2) e->b=-1;
        } else if (e->type==1 || e->type==2) {
            if (q->mode==0 || q->mode==1) e->sub->a=-1;
            if (q->mode==0 || q->mode==2) e->sub->b=-1;
        } else return 1;
        if (q->mode==0 || q->mode==3) {
            e->callback=0;
            e->arg=0;
        }
        return 1;
    }
    return 0;
}

const Request *pc_pending_request(const Requests *r, unsigned index)
{
    unsigned size=(r->end+PC_REQUEST_COUNT-r->start)%PC_REQUEST_COUNT;
    return index<size ? &r->entries[(r->start+index)%PC_REQUEST_COUNT] : 0;
}
