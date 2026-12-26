#include "../pc/script_request.h"
static void *released_request;
static void release_request(void *data) { released_request=data; }
static void check_requests(void)
{
    Requests r={.start=143,.end=143};
    Request entry={.arg=&r,.callback=release_request,.data=&entry};
    CHECK(!pc_submit_request(&r,&entry,release_request));
    entry.name[0]='A';
    CHECK(pc_submit_request(&r,&entry,release_request) && r.end==0);
    entry.data=NULL;
    for (int i=1;i<=142;i++) {
        entry.a=i;
        CHECK(pc_submit_request(&r,&entry,release_request));
    }
    entry.a=143;
    CHECK(!pc_submit_request(&r,&entry,release_request));
    CHECK(!released_request && !pc_pending_request(&r,143));
    entry.a=0;
    entry.name[0]='B';
    CHECK(pc_submit_request(&r,&entry,release_request));
    const Request *first=pc_pending_request(&r,0);
    CHECK(released_request==&entry && first->name[0]=='B' && first->arg==&r);
    CHECK(first->callback==release_request && !first->data);
    Query q={.id=&r,.mode=0};
    CHECK(pc_cancel_request(&r,&q));
    CHECK(!first->callback && !first->arg && first->a==-1 && first->b==-1);
    CHECK(pc_pending_request(&r,142)->a==142);
    for (int type=1;type<=2;type++) {
        PcRequestTarget target={.mode=1,.a=4,.b=7};
        r=(Requests){0};
        entry.type=type;
        entry.sub=&target;
        CHECK(pc_submit_request(&r,&entry,release_request));
        q.mode=2;
        CHECK(pc_cancel_request(&r,&q) && target.a==4 && target.b==-1);
        q.mode=3;
        CHECK(pc_cancel_request(&r,&q) && !r.entries[0].arg);
    }
}
