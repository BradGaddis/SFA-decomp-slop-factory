#include "types.h"

s32 fn_801DCB00(void *arg0, u8 arg1, s32 *arg2) {
    u8 *p;
    u8 *q;
    u8 *r;
    u8 *found;
    s32 v;
    s32 i;
    s32 x;
    s32 t;
    u8 a;
    u8 b;

    *arg2 = -1;
    t = *(s32 *) arg0;
    p = *(u8 **) ((u8 *) arg0 + 4);
    if (t >= 2) {
        goto L1;
    }
    if (t >= -1) {
        goto L0;
    }
    goto L1;
L0:
    v = 0;
    goto L2;
L1:
    v = 1;
L2:
    if (v != 0) {
        goto L3;
    }
    v = 0;
    goto L70;
L3:
    x = *(s32 *) ((u8 *) arg0 + 0xC);
    v = 0;
    if (x == 0x6B) {
        goto L58;
    }
    if (x >= 0x6E) {
        goto L58;
    }
    goto L5C;
L58:
    v = 1;
L5C:
    if (v != 0) {
        goto L6C;
    }
    v = 0;
    goto L70;
L6C:
    v = 1;
L70:
    if (v != 0) {
        goto LLOOP;
    }
    found = NULL;
    goto L10;
LLOOP:
    found = NULL;
    a = arg1;
    q = p;
    for (i = 0; i < 0xD; i++) {
        r = q + 0x180;
        if (q[0x198] == a) {
            found = r;
            break;
        }
        r = q + 0x1C0;
        if (q[0x1D8] == a) {
            found = r;
            break;
        }
        q += 0x80;
    }
L10:
    if (found == NULL) {
        return 0;
    }
    a = (u8) arg1;
    if ((a >= 0xC0U) && (a <= 0xDFU)) {
        v = 0xC0;
    } else if ((a >= 0xE0U) && (a <= 0xEFU)) {
        v = 0xE0;
    } else if ((a == 0xBDU) || (a == 0xBFU)) {
        v = 0xBD;
    } else {
        v = 0;
    }
    if ((u32) v == 0xE0U) {
        goto L11;
    }
    v = 0;
    goto L14;
L11:
    b = found[0x20];
    if (b > 1) {
        v = 0;
        goto L14;
    }
    if (b == 0) {
        v = 0;
        goto L14;
    }
    v = 1;
L14:
    if (v == 0) {
        return 0;
    }
    if (*(s32 *) ((u8 *) arg0 + 0xC) < 0xD2) {
        return 0;
    }
    *arg2 = found[0x27];
    return 1;
}
