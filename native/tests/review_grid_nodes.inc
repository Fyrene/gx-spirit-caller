#include "game/ov000_story.h"
#include "review_sort_eur.inc"
_Static_assert(sizeof(RouteNode)==12 && sizeof(PathPoint)==28,"EUR route words");
static int nodes(void){
    RouteNode data[1024]={0};
    RouteNodes list={data,1024,1024};
    int padded[1026];
    int *ref=padded+1; /* EUR forms low-1 and high+1 before advancing. */
    unsigned steps=0;
    for(int pass=0;pass<72;pass++){
        int n=pass<4?1024:96;
        for(int i=0;i<n;i++)
            data[i].state.total=pass==0?0:pass==1?i:pass==2?n-i:
                (int)(((i*139+pass*37)^(i*pass*5))%(pass+1))-pass/2;
        RouteOpenList open={Memory_AllocForGroup(8,4,0),0,2};
        for(int i=0;i<n;i++){
            int id=(i*17+pass)%n;
            RouteNode *node=&data[id];
            ref[i]=((uintptr_t)node-(uintptr_t)data)/12;
            reference_sort(data,ref,ref+i+1,(SortOrder){0});
            Ov000_PushOpenNode(&list,&open,node);
            CHECK(open.count==i+1 && open.capacity>i && !memcmp(ref,open.nodes,4*(i+1)));
            steps++;
        }
        for(int i=n;i>0;i--){
            CHECK(!Ov000_IsOpenListEmpty(&open));
            CHECK(Ov000_PopOpenNode(NULL,&open)==ref[i-1] && open.count==i-1);
        }
        CHECK(Ov000_IsOpenListEmpty(&open));
        Memory_FreeBlock(open.nodes);
    }
    int live=duel_live_bytes(0);
    CurvePath *path=NULL;
    int count[]={32,32,3,1024,4,4,127,128,127};
    for(int i=0;i<90;i++){
        int n=count[i%9];
        Ov000_InitPath(&path,n);
        CHECK(path && path->capacity==n && !path->count && !path->hasTangents);
        CHECK(duel_block_length(path->points)==n*sizeof(PathPoint));
        CHECK(duel_live_bytes(0)-live==(int)(sizeof *path+n*sizeof(PathPoint)));
        path->points[n-1].duration=i;
        path->count=n;
        path->hasTangents=1;
    }
    Ov000_FreePath(path);
    CHECK(duel_live_bytes(0)==live);
    printf("%u sorted insertions and removals, 90 curve resizes\n",steps);
    return 0;
}
