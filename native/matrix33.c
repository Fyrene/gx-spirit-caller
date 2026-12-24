/* Host forms of the two Thumb rotation stores. Input angles use FX12. */
typedef struct { int f0,f4,f8,fc,f10,f14,f18,f1c,f20; } S0208b190;
void MTX_RotY33_(S0208b190 *p,int sine,int cosine) {
    *p=(S0208b190){cosine,0,(int)(0u-sine), 0,4096,0, sine,0,cosine};
}
void MTX_RotZ33_(S0208b190 *p,int sine,int cosine) {
    *p=(S0208b190){cosine,sine,0, (int)(0u-sine),cosine,0, 0,0,4096};
}
