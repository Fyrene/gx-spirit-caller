static void static_reference_3fbc(State3fbc *self, int side) {
    int digits[7];
    struct Mtx22 matrix;
    Sprite sprite;
    int x, y, offset, scale, wave, n, i;
    if (self->phase == 0 || self->mode == 5 || self->players[side].value == 0) return;
    x = side == (gOv002_DuelInfo[1] ^ 1) ? 0xc0 : 0x40;
    y = self->mode == 4 ? 0x50 : 0x30;
    scale = 0;
    wave = 0;
    if (self->phase > 0x80) {
        offset = (self->phase - 0x80) / 8;
        switch (self->mode) {
        case 0: y += offset / 2; break;
        case 1: scale = 1; break;
        case 2: case 4:
            x += rand() % 3 - 1;
            offset = 0;
            wave = 1;
            break;
        case 3: y -= offset / 2; break;
        }
        G2x_SetBlendAlpha_((int *)(host_io+0x50), 0, 0x3f, 16-offset, offset);
    } else if (self->phase == 0x80) {
        G2x_SetBlendAlpha_((int *)(host_io+0x50), 0, 0x3f, 16, 0);
    } else {
        offset = (0x80-self->phase) / 8;
        switch(self->mode) {
        case 0: y -= offset / 2; break;
        case 1: case 2: case 3: case 4: y += offset / 2; break;
        }
        G2x_SetBlendAlpha_((int *)(host_io+0x50), 0, 0x3f, 16-offset, offset);
    }
    n = 0;
    offset = self->players[side].value >= 0 ? self->players[side].value : -self->players[side].value;
    do {
        digits[n++] = offset % 10;
        offset /= 10;
    } while(offset != 0);
    digits[n++] = 10 + (self->players[side].value > 0);
    digits[n] = -1;
    sprite.tile = 0;
    sprite.attr = 0x8000a400;
    x += n * 16 / 2;
    for (i = 0; i < n; i++) {
        int t = self->phase - 0xc0 + i * 12;
        x -= 16;
        if(t <= 0) t = 0;
        sprite.tile = (sprite.tile & ~0x3ff) | ((0x4780 + (digits[i] << 9)) / 32);
        sprite.attr &= 0xc1fffcff;
        if(scale) {
            int s;
            if(t > 64) continue;
            s = 0x1000 - (t * 0x1000 / 128);
            MTX_SetScale22_(&matrix,s,s);
            sprite.attr = (sprite.attr & 0xfe00ff00) | ((y-16)&255) | (((x-8)&0x1ff)<<16);
            sprite.attr = (sprite.attr & 0xc1fffcff) | 0x300 | (NNS_G2dEntryOamManagerAffine(gOv002_DuelSpriteOamManager,&matrix)<<25);
        } else if(wave) {
            if(t > 64) continue;
            sprite.attr = (sprite.attr & 0xfe00ff00) | ((y - ((gSinCosTable[((t*0x8000/64)>>4)*2] << 4) >> 12))&255) | ((x&0x1ff)<<16);
        } else {
            sprite.attr = (sprite.attr & 0xfe00ff00) | (y&255) | ((x&0x1ff)<<16);
        }
        NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager,&sprite,1);
    }
}

static void static_reference_4588(State4588 *p) {
    Sprite s, extra;
    int i, x, tile, pos, cursor, n;
    void *queue;
    s.attr = 0xc0002000;
    s.tile = 0x400;
    for (i=0;i<2;i++) {
        if (i == (gOv002_DuelInfo[1]^1)) {
            x=(4-p->phase)*16+0xcf;
            tile=0xa0;
        } else {
            int enabled;
            x=1-((4-p->phase)<<4);
            tile=0x20;
            enabled=1;
            if (*(int *)((char *)&gSharedState+0xb88)!=1 && *(int *)((char *)&gSharedState+0xb88)!=2) enabled=0;
            if (enabled) {
                extra.attr=0x40002001 | ((x&511)<<16);
                extra.tile=0x19c;
                NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager,&extra,1);
            }
        }
        if (p->timer>128 && p->players[i].value!=0 && (p->mode==1 || (unsigned int)p->mode==2)) x+=rand()%5-2;
        s.attr=((x&511)<<16)|((s.attr&0xfe00ff00)|1);
        s.tile=(s.tile&~0x3ff)|tile;
        NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager,&s,1);
    }
    if (p->side<0) return;
    if ((p->progress>128)^(p->side==(gOv002_DuelInfo[1]^1))) {
        int a=p->progress-128;
        if (a<0) a=-a;
        { int b=(4-p->phase)*16+0xce; pos=b+(64-a/2); }
    } else {
        int a=p->progress-128;
        if (a<0) a=-a;
        pos=-(((4-p->phase)<<4)+(64-a/2));
    }
    cursor=pos;
    n=*(unsigned int *)((char *)&gOv002_Duel+0x1000+0xcf0)+1;
    if ((unsigned int)n>=99) n=99;
    s.attr=0x2000;
    s.tile=0x400;
    cursor-=15;
    if (n!=0) {
    queue=gOv002_DuelSpriteOamManager;
    do {
        int t=0x2400+(n%10)*64;
        s.attr=(((cursor+40)&511)<<16)|((s.attr&0xfe00ff00)|0x2a);
        s.tile=(s.tile&~0x3ff)|(t/32);
        NNS_G2dEntryOamManagerOam(queue,&s,1);
        cursor-=7;
        n/=10;
    } while(n!=0);
    }
    s.attr=(s.attr&0x3fff3fff)|0xc0004000;
    s.tile=(s.tile&~0xf000)|0xf000;
    s.attr &= ~0xc00;
    s.attr &= ~0x2000;
    s.tile &= ~0x3ff;
    s.attr=(s.attr&0xfe00ff00)|0x12|((pos&511)<<16);
    NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager,&s,1);
    s.attr=(s.attr&0xfe00ff00)|((pos&511)<<16);
    NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager,&s,1);
    if ((p->progress>128)^(p->side==gOv002_DuelInfo[1])) {
        *(u16 *)(host_palette+0x3fe)=0x7a6e;
        *(u16 *)(host_palette+0x3fc)=0x69c9;
    } else {
        *(u16 *)(host_palette+0x3fe)=0x459e;
        *(u16 *)(host_palette+0x3fc)=0x3519;
    }
}

static void static_reference_4df0(int *p) {
    Sprite s;
    int offset, row, col, tile, x;
    if (p[0] == 0 || p[26] == 0) return;
    s.attr = 0x8000a000;
    offset = 0;
    s.tile = 0;
    if (p[26] < 32) {
        offset = (32-p[26])*124/32;
        *(volatile u16 *)(host_io+0x40) = 511;
        *(volatile u16 *)(host_io+0x44) = 0x447c;
    } else if (p[1] != 0) {
        if (p[26] < 48) {
            int amount = (48-p[26])*2;
            *(volatile u16 *)(host_io+0x48) = (*(volatile u16 *)(host_io+0x48) & ~63) | 63;
            *(volatile u16 *)(host_io+0x4a) = (*(volatile u16 *)(host_io+0x4a) & ~63) | 31;
            *(volatile u32 *)(host_io+0x00) = (*(volatile u32 *)(host_io+0x00) & ~0xe000) | 0x2000;
            *(volatile u16 *)(host_io+0x40) = 511;
            *(volatile u16 *)(host_io+0x44) = 0x447c;
            G2x_SetPlaneBrightness((volatile u16 *)(host_io+0x50),16,amount%16);
        } else if (p[26] < 64) {
            int a = ((p[26]-48)*64/16)/2;
            *(volatile u16 *)(host_io+0x40) = 511;
            *(volatile u16 *)(host_io+0x44) = (((96-a)<<8)&0xff00) | ((96+a)&255);
            G2x_SetPlaneBrightness((volatile u16 *)(host_io+0x50),1,-12);
            *(volatile u32 *)(host_io+0x00) = (*(volatile u32 *)(host_io+0x00) & ~0xe000) | 0x2000;
        } else {
            *(volatile u16 *)(host_io+0x40) = 511;
            *(volatile u16 *)(host_io+0x44) = 0x4080;
            G2x_SetPlaneBrightness((volatile u16 *)(host_io+0x50),1,-12);
            *(volatile u32 *)(host_io+0x00) = (*(volatile u32 *)(host_io+0x00) & ~0xe000) | 0x2000;
        }
    }
    for (row=0, tile=0x4780, x=32; row<12; row++, tile+=0x380, x+=16) {

        for (col=0; col<2; col++) {
            s.tile = (s.tile & ~0x3ff) | ((tile+col*0x180)/32);
            s.attr = (s.attr & 0xfe00ff00) | ((68+col*24 + ((row&1) ? offset : -offset)) & 255) | ((x&511)<<16);
            NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager,&s,1);
        }
    }
    p[26] += 2;
}

static void static_reference_303c(char *o, int enabled) {
    unsigned int planes;
    *(int *)(o + 4) = enabled;
    *(int *)(o + 0x64) = *(unsigned short *)((char *)&gKeys + 0x52) == 0;
    if (*(int *)o == 0) return;
    if (enabled) {
        planes = (DISP & 0x1f00) >> 8;
        DISP = (DISP & ~0x1f00) | ((planes & ~0x1e) << 8);
        Vram_ResetBgBanks();
        Vram_ResetObjBanks();
        GX_SetBankForOBJ(0x60);
        DISP = (DISP & 0xffcfffef) | 0x10;
        Layer_SetSpriteMapping(4, 0);
        Ov002_LoadDuelStatusSprites((PcLifeHud *)o);
        Ov002_LoadDuelistPortrait((PcLifeHud *)o, 0, *(int *)(o + 0x34));
        Ov002_LoadDuelistPortrait((PcLifeHud *)o, 1, *(int *)(o + 0x38));
        Ov002_UpdateTurnPlayerStub((PcLifeHud *)o, *(int *)(o + 0xc));
        Ov002_LoadStatusPhase((PcLifeHud *)o, *(int *)(o + 0x10));
        if (*(int *)(o + 0x68)) {
            Ov002_LoadResultBanner((PcLifeHud *)o, *(int *)((char *)&gSharedState + 0xb9c), 1);
        }
        planes = (DISP & 0x1f00) >> 8;
        DISP = (DISP & ~0x1f00) | ((planes | 0x10) << 8);
    } else {
        Vram_ResetBgBanks();
        Vram_ResetObjBanks();
        planes = (DISP & 0x1f00) >> 8;
        DISP = (DISP & ~0x1f00) | ((planes & ~0x1e) << 8);
        DISP &= ~0xe000;
        *(volatile unsigned short *)(host_io+0x50) = 0;
    }
}

static void static_reference_394c(char *self) {
    int i;
    if (F(0) == 0) return;
    if (F(4) != 0 && F(8) < 4) F(8)++;
    else if (F(4) == 0 && F(8) > 0) F(8)--;
    F(0x18)++;
    if (F(4) != 0) {
        for (i=0; i<2; i++) {
            if (((State394c *)self)->timer[i]>0) {
                if (--((State394c *)self)->timer[i]==0) Ov002_LoadDuelistPortrait((PcLifeHud *)self,i,0);
            }
        }
    }
    if (Ov002_IsWaitingForPlayer(gOv002_DuelInfo[1]) == 0) F(0x64)=0;
    else if (Touch_IsHeld()!=0 || ((u16 *)&gKeys)[0x29]!=0) F(0x64)=1;
    if (F(0x5c)!=0) { F(0x5c)--; return; }
    if (F(0x54)>128) {
        F(0x54)-=8;
        if (F(0x54)==128) F(0x5c)=32;
    } else if (F(0x54)==128 && (F(0x44)!=0 || F(0x48)!=0)) {
        for (i=0;i<2;i++) {
            int delta=((State394c *)self)->delta[i];
            if (delta!=0) {
                int amount=delta>=0 ? delta : -delta;
                if (amount>=100) amount=100;
                if (delta>0) {
                    if (F(0x58)!=0 || ((State394c *)self)->value[i]!=0) ((State394c *)self)->value[i]+=amount;
                    ((State394c *)self)->delta[i]-=amount;
                } else {
                    int value=((State394c *)self)->value[i]-amount;
                    if (value<=0) {
                        ((State394c *)self)->value[i]=0;
                        ((State394c *)self)->delta[i]=0;
                    } else {
                        ((State394c *)self)->value[i]= value<0 ? 0 : value;
                        ((State394c *)self)->delta[i]+=amount;
                    }
                }
            }
        }
    } else if (F(0x54)!=0) {
        if (F(0x58)==5) F(0x54)=0;
        else F(0x54)-=16;
        if (F(0x54)==0) { F(0x50)=0; F(0x4c)=0; }
    }
    if (F(0x54)!=0) {
        switch(F(0x58)) {
        case 0:
            for(i=0;i<2;i++) if(((State394c *)self)->delta[i]!=0) Ov002_SetDuelistExpression((PcLifeHud *)self,i,1);
            break;
        case 1: case 2:
            for(i=0;i<2;i++) if(((State394c *)self)->delta[i]!=0) Ov002_SetDuelistExpression((PcLifeHud *)self,i,2);
            break;
        }
    }
    if (F(0x1c)!=0) {
        if (F(0x1c)==128) Ov002_UpdateTurnPlayerStub((PcLifeHud *)self,F(0xc));
        F(0x1c)-=4;
    }
    if (F(0x20)!=0) {
        if (F(0x20)==128) Ov002_LoadStatusPhase((PcLifeHud *)self,F(0x10));
        F(0x20)-=8;
    }
}

static void static_reference_36f0(struct FuncOv002022b36f0Self *self, int idx, int arg2) {
    if (arg2 != self->tbl_a[idx]) {
        Ov002_LoadDuelistPortrait((PcLifeHud *)self, idx, arg2);
    }
    *(int *)((char *)self + idx * 4 + 60) = 60;
}
