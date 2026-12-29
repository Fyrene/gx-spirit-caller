/* EUR 02025880, 020258c4, 02025f00, 020265e4. Check packed destination
 * words as integers so the test cannot inherit a misplaced C bit field. */
extern int Script_InitShared(int);
extern int Script_CountFrame(void);

static int check_shape_reset(void) {
    const char *names[] = {NULL, "", "/duel3d/field_3d.5tx"};
    const int addresses[] = {-2, 0, 196608}, palettes[] = {-3, 0, 10752};
    Context stale={0};
    PcCardObject pair[2] = {0};
    unsigned script[2] = {0};
    for (int name=0; name<3; name++)
    for (int t=0; t<3; t++)
    for (int p=0; p<3; p++)
    for (unsigned opts=0; opts<4; opts++) {
        CHECK(Script_InitShared(1));
        PcCardObject *o=&pair[1];
        pair[0].flags=0xbeef;
        *o=(PcCardObject){.flags=0xffff, .attributes={5,4,3,2,1}, .target=&stale,
                          .state={.pc=script, .timer=28, .values={[31]=-7}, .stack={[3]=script+1}}};
        for(int i=0;i<6;i++) o->axes[i]=(PcCardAxis){.id=8,.active=1,.mode=3,.vector={{2,3,4}}};
        PcCardShape s={.position={{25,-43,91}},.texture=names[name],.options=opts,
                       .texture_address=addresses[t],.palette=palettes[p],.count=11,.mode=2};
        CHECK(Script_ResetModel(o,&s)==1 && pair[0].flags==0xbeef);
        CHECK(o->state.pc==script && o->state.timer==28 && o->state.values[31]==-7 &&
              o->state.stack[3]==script+1 && !o->target && o->shape.texture==names[name] &&
              o->shape.options==opts && o->shape.count==11 && o->shape.mode==2);
        for(int i=0;i<6;i++){
            CHECK(o->axes[i].id==-1 && !o->axes[i].active && !o->axes[i].mode);
            for(int j=0;j<3;j++) CHECK(!o->axes[i].vector.components[j]);
        }
        for(int j=0;j<3;j++){
            CHECK(o->position.components[j]==s.position.components[j] &&
                  !o->rotation.components[j] && o->scale.components[j]==4096);
            for(int k=0;k<3;k++) CHECK(o->delta[k].components[j]==(!k&&!j?496:0));
        }
        for(int j=0;j<5;j++) CHECK(o->attributes[j]==(j==1?2:0));
        int a=t && !(opts&1)?addresses[t]:-1, b=p && !(opts&2)?palettes[p]:-1;
        int upload=name && (a!=-1 || b!=-1);
        CHECK(o->flags==(upload?0xf407:0xf007) && Script_IsModelBusy(o)==upload);
        const Request *r=duel_pending(0);
        CHECK(!!r==(upload && name==2) && !duel_pending(1));
        if(r){
            CHECK(!r->type && r->a==a && r->b==b && r->arg==o && r->callback &&
                  !r->sub && !r->data && !strcmp((const char *)r->name,names[name]));
            r->callback(r->arg);
            CHECK(o->flags==0xf007 && !Script_IsModelBusy(o));
        }
    }
    return 0;
}

static int check_card_words(void) {
    CHECK(Script_InitShared(1) && Script_CountFrame() && Script_CountFrame());
    const int counts[3]={4,2,3};
    CHECK(Script_SetModelRanges(counts) && Script_ResetModelDrawCounter());
    PcScriptSlot *slot=Script_GetCurrent();
    PcScriptSlot saved=*slot;
    PcCardObject related[2]={0};
    *slot=(PcScriptSlot){.count=3,.entries={{3,related,NULL},{1,NULL,NULL},{3,related+1,NULL}}};
    CHECK(Script_FindObject(slot,3,1)==related+1);
    related[0].flags=4;
    related[1].flags=1028;
    for(unsigned flags=0;flags<=65535;flags++){
        PcCardObject card={.flags=flags};
        CHECK(Script_IsModelBusy(&card)==((flags&1028)==1028));
        for(unsigned variant=0;variant<4;variant++)
        for(unsigned stimulus=0;stimulus<4;stimulus++){
            Context out={.flags=0x5aa5abfd|(stimulus&1)*2,.flags2=0xb5b58a57,
                         .colors={16,17,18,19}};
            card.target=&out;
            unsigned busy=flags&4?(flags>>10)&1:stimulus&1;
            CHECK((unsigned)Script_IsModelBusy(&card)==busy);
            card.attributes[1]=variant;
            card.attributes[2]=3;
            card.attributes[3]=variant<2?65535:variant-2;
            card.delta[0].x=stimulus&2?496:208;
            card.parameters[2]=-1;
            unsigned alpha=flags&2?(stimulus&2?31:13):0;
            if((flags&256) && (variant<2?busy:variant-2)) alpha=0;
            unsigned id=variant==1?4+(stimulus&1):variant==2?9:0;
            unsigned f60=(out.flags&~0x1e21d0u)|128|((flags&512)>>5)|((alpha!=31)<<6)|
                         (!!(flags&144)<<8)|((flags&32)<<8)|((flags&61440)<<5);
            unsigned f7c=(out.flags2&~0x63e007ffu)|(alpha==31?23:alpha)|(id<<5)|
                         ((flags&16)<<17)|((flags&8)<<22)|((!variant)<<29)|((flags&64)<<24);
            CHECK(Script_ApplyModelTransform(&card)==1);
            CHECK(out.flags==f60 && out.flags2==f7c && card.parameters[2]==2);
            CHECK(out.colors[0]==(flags&32?32767:16) && out.colors[1]==17 && out.colors[3]==19);
        }
    }
    *slot=saved;
    puts("EUR card models: 108 shape resets and 1048576 packed word comparisons");
    return 0;
}

static int check_card_dispatch(void) {
    extern unsigned char host_io[8192];
    unsigned char io[12];
    memcpy(io,host_io+0x43c,sizeof io);
    PcScriptSlot *slot=Script_GetCurrent();
    PcScriptSlot saved=*slot;
    PcCardObject related[2]={{.flags=4},{.flags=1028}};
    *slot=(PcScriptSlot){.count=2,.entries={{3,related,NULL},{3,related+1,NULL}}};
    pc_bind_geometry(shape_sink);
    int packets=0, models=0;
    for(unsigned low=0;low<8;low++)
    for(unsigned high=0;high<16;high++)
    for(int idx=-1;idx<2;idx++){
        unsigned flags=low|((high&1)<<4)|((high&2)<<7)|((high&4)<<8);
        Context out={.x=123};
        PcCardVertex vertices[3]={{1,2,3},{4,5,6},{7,8,9}};
        PcCardObject o={.flags=flags,.target=&out,.shape={.vertices=vertices,.count=1},
                        .position={{-21,6,9}},.scale={{8,16,24}}};
        o.attributes[3]=idx;
        o.delta[1]=(PcCardVector){{2,3,-4}};
        o.delta[0].x=(high&8)?32:0;
        memset(host_io+0x43c,0xa5,sizeof io);
        shape_n=0;
        CHECK(Script_DrawModel(&o)==1);
        CHECK(read32(host_io+0x440)==(low&1?2:0xa5a5a5a5u));
        CHECK(read32(host_io+0x43c)==0xa5a5a5a5u && read32(host_io+0x444)==0xa5a5a5a5u);
        CHECK(o.position.x==-21 && o.position.y==6 && o.position.z==9);
        CHECK(o.delta[1].x==2 && o.delta[1].y==3 && o.delta[1].z==-4);
        CHECK(o.scale.x==8 && o.scale.y==16 && o.scale.z==24);
        int factor=flags&16?1:16;
        int hidden=(flags&256) && (idx<0?(flags&1024)!=0:idx);
        int draw=low==7 && (high&8) && !hidden;
        CHECK(!!shape_n==draw);
        if(draw){
            packets++;
            CHECK(shape_n>=9 && shape_words[0]==0x11 && shape_words[1]==0x1c);
            CHECK(shape_words[2]==(unsigned)(-19*factor) && shape_words[3]==(unsigned)(9*factor) &&
                  shape_words[4]==(unsigned)(5*factor) && shape_words[5]==0x1b);
            for(unsigned k=1;k<=3;k++) CHECK(shape_words[5+k]==k*8*factor);
        }
        if((low&5)==1){
            models++;
            CHECK(out.x==-19*factor && out.y==9*factor && out.z==5*factor);
            CHECK(out.sx==8*factor && out.sy==16*factor && out.sz==24*factor);
        }else CHECK(out.x==123);
    }
    pc_bind_geometry(NULL);
    *slot=saved;
    memcpy(host_io+0x43c,io,sizeof io);
    printf("384 card dispatches: %d packets, %d model updates\n",packets,models);
    return 0;
}
