/* Overlay 10 and 15 share DataRoom/parts. Read the NCER records
 * independently of pc_cell_parts and the sequence player. */
static unsigned list_word(const unsigned char *p){
    unsigned v;
    memcpy(&v,p,4);
    return v;
}

static int list_cells(void){
    int before=duel_live_bytes(0);
    AnimationBank *bank;
    CellBank *cells;
    CellAnimation *views[6]={0};
    void *files[2];
    pc_load_list_parts(&bank,&cells,views,files);
    const unsigned char *raw=files[0],*anim=files[1];
    CHECK(duel_block_length(files[0])>=472 && !memcmp(raw,"RECN",4));
    CHECK(list_word(raw+24)==53 && list_word(raw+28)==24);
    CHECK(duel_block_length(files[1])>=504 && !memcmp(anim,"RNAN",4));
    CHECK(list_word(anim+28)==24 && list_word(anim+32)==120 && list_word(anim+36)==440);
    CHECK(list_word(anim+48)==10 && list_word(anim+56)==2 && !list_word(anim+60));
    PcCellParts parts[53];
    for(int i=0;i<53;i++){
        const unsigned char *record=raw+48+8*i;
        unsigned n=list_word(record)&65535;
        unsigned pos=472+list_word(record+4);
        CHECK(pos+6*n<=duel_block_length(files[0]));
        parts[i]=(PcCellParts){raw+pos,n};
    }
    for(int start=0;start<53;start++){
        TouchButton button={0};
        RangeScrollBar bar={0};
        u16 indices[6];
        for(int i=0;i<6;i++) indices[i]=(start+17*i)%53;
        Ov015_SetButtonCells(&button,bank,indices);
        Ov015_SetScrollBarCells(&bar,bank,indices);
        for(int j=0;j<8;j++){
            PcCellParts cell=j<2 ? button.cells[j] : bar.cells[j-2];
            PcCellParts ref=parts[indices[j<2?j:j-2]];
            CHECK(cell.data==ref.data && cell.count==ref.count);
        }
    }
    Cursor cur={0};
    Ov015_InitCursor(&cur,bank,views[0]);
    CHECK(cur.animation==views[0] && cur.bank==bank && views[0]->control.active);
    CHECK(views[0]->control.speed==4096 && cur.rowHeight==16 && !cur.row);
    CHECK(!cur.min && cur.max==11 && cur.state==CURSOR_STILL && !cur.area.left &&
          !cur.area.top && cur.area.right==256 && cur.area.bottom==192);
    int frame=0,age=0;
    for(int room=1;room<=128;room++){
        SpriteManager manager;
        NNS_G2dInitOamManagerModule();
        CHECK(G2d_ReserveSpriteSlots(&manager,0,room,1));
        for(int t=0;t<70;t++){
            Sprite actual[130],expected[130],*out=actual+1;
            memset(actual,0xb6,sizeof actual);
            memcpy(expected,actual,sizeof actual);
            int direction=t%3-1;
            cur.row=5;
            cur.disabled=1;
            cur.state=direction<0?CURSOR_GOES_UP:direction?CURSOR_GOES_DOWN:CURSOR_STILL;
            cur.timer=direction?(2+t%4)*4096:0;
            /* After this tick, 1..4 frames remain of the five-frame move. */
            int elapsed=5-(1+t%4);
            int y=80+direction*((elapsed*16+2)/5);
            if(++age==anim[144+8*frame+4]){
                frame=(frame+1)%10;
                age=0;
            }
            int idx=anim[464+list_word(anim+144+8*frame)];
            CHECK(idx>=8 && idx<=13);
            PcCellParts ref=parts[idx];
            int n=(int)ref.count<room?(int)ref.count:room;
            for(int j=0;j<n;j++){
                unsigned char *dst=(unsigned char *)&expected[j+1];
                memcpy(dst,ref.data+j*6,6);
                dst[0]+=y;
            }
            CHECK(Ov015_UpdateCursor(&cur,4096,&manager,&out)==n);
            CHECK(views[0]->cell==idx && out==actual+1+n && !memcmp(actual,expected,sizeof actual));
        }
    }
    SpriteSet_Free(bank,views,files);
    CHECK(duel_live_bytes(0)==before);
    puts("424 list bindings, 8960 cursor updates across 128 capacities");
    return 0;
}
