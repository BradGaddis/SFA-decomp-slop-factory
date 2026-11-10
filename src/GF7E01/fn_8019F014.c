#include "types.h"

extern void memset(void *, s32);

typedef void (*Fn18)(void *, s32, s32, s32 *, void *);
typedef void (*Fn1C)(void *, s32, s32 *, void *);
typedef void (*Fn20)(void *, s32, s32 *, void *);

u32 fn_8019F014(u8 *arg0) {
    s32 buf[2];
    s32 temp;
    u32 i;
    u32 zero;
    u8 *p;
    void **obj;
    void **vt;

    zero = 0;
    i = zero;
    p = arg0;
    goto test;
body:
    temp = *(s32 *) (arg0 + 0x68) * 2;
    if (temp <= 0) {
        goto tail;
    }
    obj = *(void ***) (p + 4);
    vt = (void **) obj[0];
    ((Fn18) vt[6])(obj, 0, temp, buf, vt);
    if (buf[1] == temp) {
        goto block5;
    }
    obj = *(void ***) (arg0 + i * 4 + 4);
    vt = (void **) obj[0];
    ((Fn1C) vt[7])(obj, 0, buf, vt);
    for (;;) {
    }
block5:
    memset((void *) buf[0], zero);
    obj = *(void ***) (p + 4);
    vt = (void **) obj[0];
    ((Fn20) vt[8])(obj, 1, buf, vt);
tail:
    p += 4;
    i += 1;
test:
    if ((s32) i < *(s32 *) (arg0 + 0x58)) {
        goto body;
    }
    *(u32 *) (arg0 + 0x28) = zero;
    *(u32 *) (arg0 + 0x2c) = zero;
    *(u32 *) (arg0 + 0x30) = zero;
    arg0[3] = zero;
    arg0[1] = 1;
    return zero;
}
