#include <stdint.h>
#include <string.h>
#include <stdio.h>
extern int duel_live_bytes(unsigned);
extern void *Memory_AllocForGroup(int,int,int);
extern void Memory_FreeBlock(void *);
#define EXPECT(x) do { if (!(x)) {fprintf(stderr,"pool line %d\n",__LINE__);return 0;} } while (0)
typedef struct { char pad[24]; int count,offset; } Header;
typedef struct { int count; void **children; } List;
extern List *Object3d_CreateTextureTracks(Header *),*Object3d_CreateVisibilityTracks(Header *),*Object3d_CreateMatrixTracks(Header *);
extern void *Object3d_AllocColourStates(int),*Object3d_AllocMatrixStates(int),*Object3d_AllocTextureStates(int),*Object3d_AllocVisibilityStates(int);
int check_lists(void) {
    void *(*alloc[])(int)={Object3d_AllocColourStates,Object3d_AllocMatrixStates,Object3d_AllocTextureStates,Object3d_AllocVisibilityStates};
    int stride[]={56,24,8,8};
    for (int i=0;i<4;i++) {
        unsigned char *data=alloc[i](17);
        EXPECT(duel_live_bytes(0)==17*stride[i]);
        for (int j=0;j<17*stride[i];j++) EXPECT(data[j]==0);
        Memory_FreeBlock(data);
    }
    for (int n=2;n<=3;n++) {
        struct { Header h; int words[18]; } src={.h={.count=3,.offset=32}};
        for (int i=0;i<3;i++) {
            int *p=src.words+i*(n==2?4:6);
            p[0]=i;
            p[1]=0x23451234;
            for (int j=0;j<n;j++) p[j+2]=36+4*i+j;
        }
        List *list=(n==2?Object3d_CreateVisibilityTracks:Object3d_CreateTextureTracks)(&src.h);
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
            Memory_FreeBlock(row);
        }
        Memory_FreeBlock(list->children);
        Memory_FreeBlock(list);
        EXPECT(!duel_live_bytes(0));
    }
    struct { Header h; int entries[2][3]; int items[10][4]; } nested={
        .h={.count=2,.offset=32},.entries={{7,1,56},{8,2,136}}};
    for (int i=0;i<10;i++) {
        nested.items[i][0]=i+10;
        nested.items[i][2]=56+i;
        nested.items[i][3]=80+i;
    }
    List *list=Object3d_CreateMatrixTracks(&nested.h);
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
            Memory_FreeBlock(item);
        }
        Memory_FreeBlock(items);
        Memory_FreeBlock(entry);
    }
    Memory_FreeBlock(list->children);
    Memory_FreeBlock(list);
    EXPECT(!duel_live_bytes(0));
    puts("Four allocation callers, two offset tables and nested 2 x 5 records OK");
    return 1;
}
