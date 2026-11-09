#include "types.h"
extern "C" {
extern void (*lbl_8021D268[])(u32, s16*);
void fn_80012900(register u32 a, register s16* v, register u32 i) {
    s16 buf[3];
    s16 t0 = -v[0];
    s16 t1 = v[1];
    s16 t2 = -v[2];
    s16 t3 = -t1;
    buf[0] = t0;
    buf[1] = t3;
    buf[2] = t2;
    lbl_8021D268[i & 7](a, buf);
}
}
