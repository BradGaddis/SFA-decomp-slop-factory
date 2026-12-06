#include "types.h"
typedef struct { double d[8]; } D8;
extern D8 lbl_8020A0B0;
extern D8 lbl_8020A0F0;
extern struct { unsigned char pad[0x13F]; unsigned char b13F; } lbl_802A2B60;
void *fn_8003E944(int);
void fn_8015D214(void *);
void fn_8015D484(void *);
void fn_8015D2A4(unsigned int);
void fn_8015D660(unsigned int);
void fn_8015D8DC(float, float, float);
void fn_8015D25C(void *);

typedef struct Obj {
    unsigned char pad[0xD0];
    double m0,m1,m2,m3,m4,m5,m6,m7;
    unsigned char pad110[0x164-0x110];
    unsigned char b164;
} Obj;
typedef struct R31 {
    unsigned char pad0[0x40];
    float f40, f44, f48;
    unsigned char pad4c[0x54-0x4c];
    void *p54;
    float f58;
    float f5c, f60, f64;
} R31;

void fn_8002248C(Obj *arg0) {
    D8 sp __attribute__((aligned(16)));
    R31 *r31 = (R31 *)((unsigned char *)arg0 + 0x40);
    unsigned char *p = (unsigned char *)fn_8003E944(0);
    if (lbl_802A2B60.b13F == 1 && p != NULL) {
        sp = lbl_8020A0B0;
        ((float*)&sp)[0] = *(float*)(p+0x90);
        ((float*)&sp)[2] = *(float*)(p+0xB0);
        ((float*)&sp)[1] = *(float*)(p+0xA0);
        ((float*)&sp)[6] = *(float*)(p+0xB4);
        ((float*)&sp)[4] = *(float*)(p+0x94);
        ((float*)&sp)[10] = *(float*)(p+0xB8);
        ((float*)&sp)[8] = *(float*)(p+0x98);
        ((float*)&sp)[9] = *(float*)(p+0xA4);
        ((float*)&sp)[12] = *(float*)(p+0xA8);
        ((float*)&sp)[13] = r31->f40;
        ((float*)&sp)[14] = r31->f44;
        ((float*)&sp)[15] = r31->f48;
        arg0->m0 = sp.d[0]; arg0->m1 = sp.d[1]; arg0->m2 = sp.d[2]; arg0->m3 = sp.d[3];
        arg0->m4 = sp.d[4]; arg0->m5 = sp.d[5]; arg0->m6 = sp.d[6]; arg0->m7 = sp.d[7];
    } else {
        D8 sp2 = lbl_8020A0F0;
        ((float*)&sp2)[13] = r31->f40;
        ((float*)&sp2)[14] = r31->f44;
        ((float*)&sp2)[15] = r31->f48;
        arg0->m0 = sp2.d[0]; arg0->m1 = sp2.d[1]; arg0->m2 = sp2.d[2]; arg0->m3 = sp2.d[3];
        arg0->m4 = sp2.d[4]; arg0->m5 = sp2.d[5]; arg0->m6 = sp2.d[6]; arg0->m7 = sp2.d[7];
    }
    fn_8015D214(&arg0->m0);
    fn_8015D484(r31->p54);
    if (arg0->b164 & 1) fn_8015D2A4(0x4000);
    if (arg0->b164 & 2) fn_8015D484((void*)0x4000);
    if (arg0->b164 & 4) fn_8015D660(0x4000);
    if (arg0->b164 & 8) fn_8015D2A4(0xC000);
    fn_8015D8DC(r31->f5c, r31->f60, r31->f64);
    fn_8015D25C(r31);
}
