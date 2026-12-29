#pragma once
static void put(uint8_t *p,unsigned n){memcpy(p,&n,4);}
enum { LENGTH=19*512+7 };
/* Private fixture contains silence and isolated impulses at row edges.
 * No external sound data, output files, device or sequencer. */
static uint8_t bank[148+104+2*LENGTH];
static void attach_impulses(unsigned rate){
    memcpy(bank,"SDAT",4);put(bank+8,sizeof bank);
    put(bank+24,64);put(bank+28,56);put(bank+32,120);put(bank+36,28);
    uint8_t *info=bank+64,*fat=bank+120,*s=bank+148;
    memcpy(info,"INFO",4);put(info+36,40);put(info+40,1);put(info+44,48);info[52]=127;
    memcpy(fat,"FAT ",4);put(fat+8,1);put(fat+12,148);put(fat+16,sizeof bank-148);
    memcpy(s,"STRM",4);put(s+8,sizeof bank-148);memcpy(s+16,"HEAD",4);put(s+20,80);
    s[26]=2;put(s+28,rate);put(s+36,LENGTH);put(s+40,104);put(s+44,1);
    put(s+48,LENGTH);put(s+52,LENGTH);put(s+56,LENGTH);put(s+60,LENGTH);
    memcpy(s+96,"DATA",4);put(s+100,8+2*LENGTH);
    for(int i=0;i<LENGTH;i++){
        if(!(i%512))s[104+i]=i/512+1;
        if(i%512==511 || i==LENGTH-1)s[104+LENGTH+i]=0x80;
    }
    assert(pc_effect_attach(bank,sizeof bank));
    assert(Sound_SetCaptureEffect(0));
}
