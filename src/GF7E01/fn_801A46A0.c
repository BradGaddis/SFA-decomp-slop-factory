#include "types.h"

__declspec(section ".data") extern M2C_UNK lbl_80217AB4;

typedef struct {
    u8 pad0[2];
    u8 state;
    u8 pad1;
    void *p4;
    u8 pad2[0xC];
    void *p14;
    u8 pad3[0x34];
    s32 f4c;
    s32 f50;
    u8 pad4[0x18];
    s8 f6c;
    u8 pad5[0x23];
    s32 f90;
} Obj;

void fn_801A46A0(Obj *arg0) {
    s32 buf[2];
    void *a;
    void *v;
    void *vt;
    s32 n;
    s32 m;
    s32 k;

    a = arg0->p4;
    v = arg0->p14;
    n = fn_801980A8(a);
    m = fn_80198074(a);
    k = fn_80198050(a);
    if ((s8) arg0->state == 2 || (s8) arg0->state == 3) {
        if ((s8) arg0->f6c == 0) {
            fn_801981D8(arg0->p4, -1);
            return;
        }
    }
    vt = *(void **) v;
    M2C_FIELD(vt, void (**)(void *, s32, s32, void *), 0x18)(v, 1, arg0->f50, buf);
    if (buf[1] < arg0->f50) {
        fn_8019EA08((u32) &lbl_80217AB4);
    }
    vt = *(void **) v;
    M2C_FIELD(vt, void (**)(void *, s32, void *, void *), 0x20)(v, 0, buf, vt);
    fn_801981D0(a, 0);
    arg0->f90 = k - n;
    fn_801981D8(a, k - n);
    fn_801981C8(a, m);
    fn_801981F4(a, n);
    if ((s32) M2C_FIELD(arg0, u8 *, 2) == 2) {
        vt = *(void **) v;
        M2C_FIELD(vt, void (**)(void *), 0x14)(v);
        vt = *(void **) v;
        M2C_FIELD(vt, void (**)(void *, s32, s32, void *), 0x18)(v, 1, m, buf);
        vt = *(void **) v;
        M2C_FIELD(vt, void (**)(void *, s32, void *, void *), 0x20)(v, 0, buf, vt);
    }
    fn_80197F0C(a);
    arg0->f4c = arg0->f4c + 1;
}
