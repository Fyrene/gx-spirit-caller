/* Mixed test harness only. EUR 02024630. Commands without decoded
 * providers fail explicitly until the full module is ready. */
#define EVAL(w) ScriptObject_ReadOperand(o,((w)>>16)&255,(unsigned short)(w))
#define FIRST(w) ScriptObject_ReadOperand(o,((w)>>20)&15,(unsigned short)(w))
#define SECOND() ScriptObject_ReadOperand(o,(*o->pc>>16)&15,(unsigned short)o->pc[1])
int Script_UpdateModel(Obj *o) {

    int stop=0;
    u32 *start=o->pc;
    u32 word;
    while (!stop && !ScriptObject_RunCommand(o)) {
        word=*o->pc;
        switch (word>>24) {
        case 0x40: {
            int n=EVAL(word);
            const Config *src=config(o->pc+1,n); Config c=*src; Script_ResetModel(o,&c,src);
            o->pc+=2; break;
        }
        case 0x41: {
            int n=EVAL(word);
            int y=o->pc[3],x=o->pc[2];
            const Config *src=config(o->pc+1,n); Config c=*src;
            if(x!=(int)0x80000000) c.w[5]+=x;
            if(y!=(int)0x80000000) c.w[6]+=y;
            Script_ResetModel(o,&c,src);
            o->pc+=4; break;
        }
        case 0x42: {
            int n=EVAL(word);
            Input c=command_input(o->pc+1,n);
            Script_LoadModel(o,&c,-1,-1);
            o->pc+=2; break;
        }
        case 0x43: {
            int n=EVAL(word);
            Input c=command_input(o->pc+1,n);
            u32 v=o->pc[2];
            Script_LoadModel(o,&c,(short)v,(short)(v>>16));
            o->pc+=3; break;
        }
        case 0x44:
            if(o->flags.b2) {
                if(o->flags.b10) { Query q; q.type=0; q.id=o; q.mode=3; LoadQueue_CancelParts(&q); }
                Script_FreeModelMotions(o); o->pc++;
            } else {
                if(o->target && o->target->active) stop=1;
                else {Script_FreeModelResources(o);o->pc++;}
            }
            break;
        case 0x45: o->flags.b1=(unsigned short)EVAL(word); o->pc++; break;
        case 0x46: {
            Vec *pos = &o->pos;
            pos->x=(short)ScriptObject_ReadOperand(o,(word>>16)&255,(unsigned short)o->pc[1])*16;
            pos->y=(short)ScriptObject_ReadOperand(o,(*o->pc>>16)&255,(unsigned short)(o->pc[1]>>16))*16;
            pos->z=(short)ScriptObject_ReadOperand(o,(*o->pc>>16)&255,(unsigned short)o->pc[2])*16;
            o->s0.v=*pos; o->pc+=3; break;
        }
        case 0x47: if(Script_RunMotionCommand((void *)o,&o->s0,&o->pos))stop=1;break;
        case 0x48: if(Script_RunMotionCommand((void *)o,&o->s1,&o->rot))stop=1;break;
        case 0x49: if(Script_RunMotionCommand((void *)o,&o->s2,&o->scale))stop=1;break;
        case 0x4a: if(Script_RunMotionCommand((void *)o,&o->s3,&o->v3))stop=1;break;
        case 0x4b: o->s4.mode=1; if(Script_RunMotionCommand((void *)o,&o->s4,&o->v4))stop=1;break;
        case 0x4c: if(Script_RunMotionCommand((void *)o,&o->s5,&o->v5))stop=1;break;
        case 0x4d: {
            int n=(short)FIRST(word);
            if(!o->flags.b2) {
                if(n>=0) { int v=(short)SECOND(); Object3d_AdjustPaletteBrightness(o->target,n,v); }
                else Object3d_DiscardPaletteBackup(o->target);
            }
            o->pc+=2;break;
        }
        case 0x4e:
            switch((word>>16)&15) {
            case 0: o->w74=required(o->pc+1);o->pc+=2;break;
            case 1: {int n=FIRST(word);o->w74=required((const unsigned *)required(o->pc+1)+n);o->pc+=2;break;}
            case 2: o->w74=Script_GetSharedHandle(FIRST(word));o->pc++;break;
            }
            Script_QueueModelLoad(o);break;
        case 0x4f: {int n=EVAL(word);o->w6c=config_ref(config(o->pc+1,n),1);o->pc+=2;break;}
        case 0x50: {int n=EVAL(word);o->w70=config_ref(config(o->pc+1,n),2);o->pc+=2;break;}
        case 0x51: o->flags.b3=(unsigned short)EVAL(word);o->pc++;break;
        case 0x52: o->flags.b4=(unsigned short)EVAL(word);o->pc++;break;
        case 0x53: o->flags.b5=(unsigned short)EVAL(word);o->pc++;break;
        case 0x54: o->flags.b6=(unsigned short)EVAL(word);o->pc++;break;
        case 0x55: o->flags.b7=(unsigned short)EVAL(word);o->pc++;break;
        case 0x56: o->flags.b8=(unsigned short)EVAL(word);o->h166=o->pc[1];o->pc+=2;break;
        case 0x57: {
            int n=(short)FIRST(word);
            int v=SECOND();
            if (n<0) o->bits=(o->bits&0xfff) | (v ? 0xf000 : 0);
            else if (n<4) {
                if (v) o->bits |= 1u << (12+n);
                else o->bits &= ~(1u << (12+n));
            }
            o->pc+=2;
            break;
        }
        case 0x58: o->flags.b9=(unsigned short)EVAL(word);o->pc++;break;
        case 0x59: {int n=(short)FIRST(word);int v=SECOND();Object3d_SetNodeVisibilityMask(o->target,n,v);o->pc+=2;break;}
        case 0x5a: {int n=(short)FIRST(word);int v=SECOND();Object3d_SetMaterialEnableMask(o->target,n,v);o->pc+=2;break;}
        case 0x5b: {int n=(short)FIRST(word);int v=SECOND();Object3d_SetAlphaScaleMask(o->target,n,v);o->pc+=2;break;}
        case 0x5c: {int n=(short)FIRST(word);int v=SECOND();Object3d_SetZeroAlphaMask(o->target,n,v);o->pc+=2;break;}
        case 0x5f: {int n=ScriptObject_ReadOperand(o,(word>>16)&15,(unsigned short)o->pc[1]);Script_SetAnimationModes(o,(unsigned short)*o->pc,(unsigned short)(o->pc[1]>>16),n);o->pc+=2;break;}
        case 0x63: {
            int n=EVAL(word);
            if (!o->flags.b2) {
                const Work0219a8f4 *work=&gScriptModelPool.work;
                Src_0200b250 record;
                _Static_assert(sizeof *work == sizeof record,"packed texture settings");
                memcpy(&record,work,sizeof record);
                if (record.w8 || record.w10) {
                    fprintf(stderr,"Unresolved texture settings pointers\n");
                    abort();
                }
                Dst_0200b250 texture={.a=work->byte0, .h4=work->half4, .h6=work->half6,
                    .wc=record.wc, .w14=record.w14, .w1c=record.w1c};
                pc_override_texture(o->target,n,o->pc[1],&texture);
            }
            o->pc+=2;
            break;
        }
        case 0x64: {
            int n=EVAL(word);
            if (!o->flags.b2) pc_override_palette(o->target,n,o->pc[1]);
            o->pc+=2;
            break;
        }
        case 0x65: {int n=(short)FIRST(word);int v=SECOND();Script_SetModelTextureSkipMask(o,n,v);o->pc+=2;break;}
        case 0x66: {int n=(short)FIRST(word);int v=SECOND();Script_SetModelPaletteSkipMask(o,n,v);o->pc+=2;break;}
        case 0x67: {int n=ScriptObject_ReadOperand(o,(word>>16)&255,(unsigned short)(o->pc[1]>>16));if(!o->flags.b2)Object3d_RequestTextureMove(o->target,n,o->pc[2],(unsigned short)o->pc[1]);o->pc+=3;break;}
        case 0x68: {int n=ScriptObject_ReadOperand(o,(word>>16)&255,(unsigned short)(o->pc[1]>>16));if(!o->flags.b2)Object3d_RequestPaletteMove(o->target,n,o->pc[2],(unsigned short)o->pc[1]);o->pc+=3;break;}
        case 0x69: {
            int v[3];
            v[0]=ScriptObject_ReadOperand(o,(word>>16)&255,(unsigned short)o->pc[1]);
            v[1]=ScriptObject_ReadOperand(o,(*o->pc>>16)&255,(unsigned short)(o->pc[1]>>16));
            v[2]=ScriptObject_ReadOperand(o,(*o->pc>>16)&255,(unsigned short)o->pc[2]);
            Script_SetModelRanges(v);o->pc+=3;break;
        }
        case 0x6a:
            o->h162=ScriptObject_ReadOperand(o,(word>>16)&255,(unsigned short)o->pc[1]);
            o->h164=ScriptObject_ReadOperand(o,(*o->pc>>16)&255,(unsigned short)(o->pc[1]>>16));
            o->pc+=2;break;
        default: fprintf(stderr,"Unbound card command %08x\n",word); abort();
        }
        if(o->pc!=start)o->timer=0;
    }
    if(o->flags.b0) {
        if(o->s0.flag)Script_UpdateMotion((char *)o,&o->s0,&o->pos);
        if(o->s1.flag)Script_UpdateMotion((char *)o,&o->s1,&o->rot);
        if(o->s2.flag)Script_UpdateMotion((char *)o,&o->s2,&o->scale);
        if(o->s3.flag)Script_UpdateMotion((char *)o,&o->s3,&o->v3);
        if(o->s4.flag)Script_UpdateMotion((char *)o,&o->s4,&o->v4);
        if(o->s5.flag)Script_UpdateMotion((char *)o,&o->s5,&o->v5);
    }
    o->timer++;return 1;
}
#undef EVAL
#undef FIRST
#undef SECOND
