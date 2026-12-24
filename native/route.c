#include "story.h"

// Guided route inferred from the French result dialogues. It does not
// implement the clock, encounter conditions or event flags of the DS map.
typedef struct {
    int chapter,part,battle,win,loss,follow;
} Match;
static const Match matches[]={
    {3,3,0,1,2,0}, {4,7,0,1,2,3}, {5,2,0,1,2,4}, {6,2,0,1,2,4},
    {8,3,0,1,2,4}, {9,1,0,1,2,3}, {10,6,0,1,2,4}, {11,1,0,1,2,0},
    {13,5,0,1,2,3}, {14,5,0,1,2,4}, {14,6,0,1,2,3}, {15,1,0,1,2,3},
    {16,1,0,1,2,4}, {17,3,0,1,2,3}, {18,1,0,1,2,4}, {19,3,1,2,3,5},
    {20,1,1,5,2,4}, {21,2,0,1,2,4}, {21,3,0,1,2,4}, {22,1,0,1,2,4},
    {23,5,0,1,2,4}, {25,1,0,1,2,3}, {26,4,0,1,2,3}, {27,4,0,1,2,3},
    {28,8,0,1,2,3}, {29,5,0,1,2,3}, {30,4,0,1,2,3}, {31,6,0,1,2,3},
    {31,6,3,4,5,6}, {32,2,0,1,2,4}, {32,3,0,1,2,4}, {33,2,0,1,2,3},
    {33,3,0,1,2,3}, {33,4,0,1,2,3}, {34,3,0,1,2,4}, {35,3,1,2,3,4},
    {37,1,0,1,2,3}, {38,1,0,1,2,4}, {41,7,0,1,2,3}, {43,3,0,1,2,3},
    {44,1,1,2,3,5}, {44,3,0,1,2,4}
};

int script_id(u32 chapter,u32 part,u32 variant) {
    for (int i=0;i<SCRIPT_COUNT;i++) {
        Script s=story.scripts[i];
        if (s.chapter==chapter && s.part==part && s.variant==variant) return i;
    }
    return -1;
}

int route_next(int id,int outcome) {
    Script s=story.scripts[id];
    int ch=s.chapter,part=s.part,v=s.variant;
    if (ch==2 && part==4) return ROUTE_ROOM;
    for (unsigned i=0;i<sizeof matches/sizeof *matches;i++) {
        Match m=matches[i];
        if (m.chapter!=ch || m.part!=part) continue;
        if (v==m.battle) {
            // Reaching the end of the invitation without a duel means a refusal.
            if (!outcome) return ROUTE_RETRY;
            return script_id(ch,part,outcome==1?m.win:m.loss);
        }
        if (v==m.loss) {
            if (ch==3 || ch==9 || ch==11 || ch==15 || ch==35 || ch==37 || ch==41) {
                if (m.follow) return script_id(ch,part,m.follow);
                break;
            }
            return ROUTE_RETRY;
        }
        if (v==m.win && m.follow) return script_id(ch,part,m.follow);
    }
    if (!v && script_id(ch,part,1)>=0) return script_id(ch,part,1);
    if ((ch==6 && v==4) || (ch==33 && part==2 && v==3))
        return script_id(ch,part,5);
    int next=script_id(ch,part+1,0);
    if (next<0 && ch==1) return script_id(2,1,0);
    return next<0?ROUTE_ROOM:next;
}

int checkpoint(u32 chapter,u32 part) {
    return (chapter==2 && part==4) || (chapter>=2 && chapter<=44 &&
           script_id(chapter,part,0)>=0 && script_id(chapter,part+1,0)<0);
}
