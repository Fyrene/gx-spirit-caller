/* The first 0xac bytes are scalar data. The two callbacks that follow
 * use native pointer width. Test writes at EUR byte offsets independently. */
extern Camera data_0218fd10[2];
extern int func_02010eb8(Camera *);
static Camera *observed_camera;
static int camera_marker(Camera *c){return c!=NULL;}
static void camera_hook(Camera *c){
    observed_camera=c;
    c->view.m[0]=0x12345678;
    c->f90=77;
}
static void put_camera_word(Camera *c,int offset,unsigned value){
    memcpy((unsigned char *)c+offset,&value,4);
}
static int check_camera_slots(void){
    Camera backup[2], expected[2];
    memcpy(backup,data_0218fd10,sizeof backup);
    for(int i=-1;i<=2;i++){
        for(int mode=-1;mode<=2;mode++){
            for(int j=0;j<2;j++){
                Camera *c=data_0218fd10+j;
                memset(c,0x21+j,sizeof *c);
                c->fac=camera_hook;
                c->fb0=camera_marker;
            }
            memcpy(expected,data_0218fd10,sizeof expected);
            Camera *actual=i<0||i>1?NULL:data_0218fd10+i;
            CHECK(func_02011098(i)==actual && func_02010f84(mode,i)==actual);
            if(actual){
                Camera *c=expected+i;
                for(int at=0;at<0x60;at+=4)
                    put_camera_word(c,at,(at%48)%16==0?4096:0);
                for(int at=0x60;at<0x84;at+=4)
                    put_camera_word(c,at,at==0x68?0xa000:at==0x7c?4096:0);
                put_camera_word(c,0x90,0);
                put_camera_word(c,0xa8,1);
                if(mode==0){
                    put_camera_word(c,0x68,0x8fb2);
                    for(int at=0x84;at<=0x94;at+=4) put_camera_word(c,at,0);
                    put_camera_word(c,0x98,0x80000000u);
                    put_camera_word(c,0x9c,0x7500);
                    put_camera_word(c,0xa0,0x41c80000);
                }
                if(mode==0 || mode==1){
                    c->fac=NULL;
                    c->fb0=mode?func_02010eb8:NULL;
                    c->fb4=mode;
                }
            }
            CHECK(!memcmp(data_0218fd10,expected,sizeof expected));
            if(actual && mode==1){
                observed_camera=NULL;
                actual->fac=camera_hook;
                CHECK(actual->fb0(actual)==1 && observed_camera==actual && actual->f90==77);
                for(int j=0;j<12;j++){
                    int v=camera_projection()[j/3*4+j%3];
                    CHECK(actual->view.m[j]==v && actual->normal.m[j]==v);
                }
                CHECK(!memcmp(&expected[1-i],&data_0218fd10[1-i],sizeof(Camera)));
            }
        }
    }
    memcpy(data_0218fd10,backup,sizeof backup);
    puts("16 camera index/mode pairs and two pre-projection callbacks");
    return 0;
}
