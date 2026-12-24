#include <stdint.h>
#include <string.h>
#include <stdio.h>
extern void *data_02103d6c[2];
extern unsigned char host_oam[2048];
extern void SpriteList_Create(int),SpriteList_Free(int),SpriteList_Send(int),SpriteList_Clear(int);
typedef struct { int lo,hi; short next,pad; } Node;
extern Node *SpriteList_Add(int,int);
extern int duel_live_bytes(unsigned);
extern void *Task_PostLocked(int,int,int);
extern void Task_InvokeLocked(void *);
#define EXPECT(x) do { if (!(x)) {fprintf(stderr,"pool line %d\n",__LINE__);return 0;} } while (0)
int check_pools(void) {
    for (int cycle=0;cycle<8;cycle++) {
        void *temp=Task_PostLocked(37,32,0);
        EXPECT(!((uintptr_t)temp%32));
        SpriteList_Create(3);
        EXPECT(duel_live_bytes(1)==2*0xa50 && duel_live_bytes(0)==37);
        Task_InvokeLocked(temp);
        for (int engine=1;engine<=2;engine++) {
            unsigned char *dest=host_oam+(engine-1)*1024;
            EXPECT(data_02103d6c[engine-1]);
            for (int i=0;i<128;i++) {
                Node *n=SpriteList_Add(engine,i%32);
                EXPECT(n);
                n->lo=engine*10000+i;
                n->hi=0x12340000+i;
            }
            EXPECT(!SpriteList_Add(engine,0));
            SpriteList_Send(engine);
            for (int j=0;j<128;j++) {
                unsigned i=j/4+32*(3-j%4);
                unsigned words[2];
                memcpy(words,dest+j*8,8);
                EXPECT(words[0]==engine*10000+i && words[1]==i);
            }
            SpriteList_Clear(engine);
            SpriteList_Send(engine);
            for (int j=0;j<256;j++) {
                unsigned v;
                memcpy(&v,dest+j*4,4);
                EXPECT(v==0xc0);
            }
            SpriteList_Free(engine);
            EXPECT(duel_live_bytes(1)==(2-engine)*0xa50);
        }
        EXPECT(!duel_live_bytes(0));
    }
    puts("16 original sprite pools, 2048 linked entries, full and cleared OAM uploads OK");
    return 1;
}

typedef struct { char pad[24]; int count,offset; } Header;
typedef struct { int count; void **children; } List;
extern List *func_0200ba00(Header *),*func_0200bb5c(Header *),*func_0200b614(Header *);
extern void *func_0200bca8(int),*func_0200bce4(int),*func_0200bd20(int),*func_0200bd58(int);
int check_lists(void) {
    void *(*alloc[])(int)={func_0200bca8,func_0200bce4,func_0200bd20,func_0200bd58};
    int stride[]={56,24,8,8};
    for (int i=0;i<4;i++) {
        unsigned char *data=alloc[i](17);
        EXPECT(duel_live_bytes(0)==17*stride[i]);
        for (int j=0;j<17*stride[i];j++) EXPECT(data[j]==0);
        Task_InvokeLocked(data);
    }
    for (int n=2;n<=3;n++) {
        struct { Header h; int words[18]; } src={.h={.count=3,.offset=32}};
        for (int i=0;i<3;i++) {
            int *p=src.words+i*(n==2?4:6);
            p[0]=i;
            p[1]=0x23451234;
            for (int j=0;j<n;j++) p[j+2]=36+4*i+j;
        }
        List *list=(n==2?func_0200bb5c:func_0200ba00)(&src.h);
        EXPECT(list->count==3);
        for (int i=0;i<3;i++) {
            char *row=list->children[i];
            int fields[2]; memcpy(fields,row,8);
            EXPECT(fields[0]==i && fields[1]==(i?0x23451234:0));
            for (int j=0;j<n;j++) {
                char *ptr;
                memcpy(&ptr,row+8+j*sizeof ptr,sizeof ptr);
                EXPECT(ptr==(i?(char *)&src+36+4*i+j:NULL));
            }
            Task_InvokeLocked(row);
        }
        Task_InvokeLocked(list->children);
        Task_InvokeLocked(list);
        EXPECT(!duel_live_bytes(0));
    }
    struct { Header h; int entries[2][3]; int items[10][4]; } nested={
        .h={.count=2,.offset=32},.entries={{7,1,56},{8,2,136}}};
    for (int i=0;i<10;i++) {
        nested.items[i][0]=i+10;
        nested.items[i][2]=56+i;
        nested.items[i][3]=80+i;
    }
    List *list=func_0200b614(&nested.h);
    EXPECT(list->count==2);
    for (int i=0;i<2;i++) {
        char *entry=list->children[i];
        void **items;
        memcpy(&items,entry+8,sizeof items);
        for (int j=0;j<5;j++) {
            int k=5*i+j,v;
            char *item=items[j],*a,*b;
            memcpy(&v,item,4);
            memcpy(&a,item+8,sizeof a);
            memcpy(&b,item+8+sizeof a,sizeof b);
            EXPECT(v==k+10 && a==(char *)&nested+56+k && b==(char *)&nested+80+k);
            Task_InvokeLocked(item);
        }
        Task_InvokeLocked(items);
        Task_InvokeLocked(entry);
    }
    Task_InvokeLocked(list->children);
    Task_InvokeLocked(list);
    EXPECT(!duel_live_bytes(0));
    puts("Four allocation callers, two offset tables and nested 2 x 5 records OK");
    return 1;
}
