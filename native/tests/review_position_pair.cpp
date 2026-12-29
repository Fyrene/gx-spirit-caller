// Keep the EUR small-structure calling convention inside this translation unit.
#define Ov002_SetDuelEffectLocations eur_pair
#define Ov002_GetDuelEffectPosition eur_locate
#include "../../src/overlay002/Ov002_SetDuelEffectLocations.cpp"
#include <stddef.h>

static_assert(sizeof(Card)==2 && offsetof(Message,first)==0xc6a &&
              offsetof(Message,firstPosition)==0xc8c, "EUR position layout");

extern "C" int reference_location(char *,int,int,int,void *);
extern "C" int eur_locate(Message *m,int side,int slot,int index,int *out) {
    return reference_location(reinterpret_cast<char *>(m),side,slot,index,out);
}
extern "C" int reference_pair(char *out,unsigned short a,unsigned short b) {
    struct Frame {
        Message msg;
        char tail[0xd0c-sizeof(Message)];
    } frame;
    static_assert(sizeof(frame)==0xd0c, "EUR offsets end");
    __builtin_memcpy(&frame,out,sizeof frame);
    Card first,second;
    __builtin_memcpy(&first,&a,2);
    __builtin_memcpy(&second,&b,2);
    int status=eur_pair(&frame.msg,first,second);
    __builtin_memcpy(out,&frame,sizeof frame);
    return status;
}
