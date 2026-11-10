#include "types.h"

u32 fn_801DCC9C(u8 *arg0, u32 arg1, s32 *arg2) {
    s32 f0;
    u8 *p;
    u8 a8;
    s32 i;
    u8 *q;
    u8 *res;
    s32 b1;
    s32 b3;
    s32 b2;
    u32 hi;
    s32 v;

    *arg2 = -1;
    f0 = *(s32 *) arg0;
    p = *(u8 **) (arg0 + 4);
    if (f0 >= 2) {
        goto ones;
    }
    if (f0 >= -1) {
        b1 = 0;
        goto done1;
    }
ones:
    b1 = 1;
done1:
    if (b1 == 0) {
        b2 = 0;
        goto done2;
    }
    b3 = 0;
    if ((*(s32 *) (arg0 + 0xC) == 0x6B) || (*(s32 *) (arg0 + 0xC) >= 0x6E)) {
        b3 = 1;
    }
    if (b3 == 0) {
        b2 = 0;
    } else {
        b2 = 1;
    }
done2:
    if (b2 == 0) {
        res = NULL;
        goto done3;
    }
    res = NULL;
    i = 0;
    while (i < 13) {
        q = p + 0x180;
        if (p[0x198] == (u8) arg1) {
            res = q;
            break;
        }
        q = p + 0x1C0;
        if (p[0x1D8] == (u8) arg1) {
            res = q;
            break;
        }
        p += 0x80;
        i++;
    }
done3:
    if (res == NULL) {
        return 0;
    }
    a8 = (u8) arg1;
    if ((a8 >= 0xC0U) && (a8 <= 0xDFU)) {
        hi = 0xC0U;
    } else if ((a8 >= 0xE0U) && (a8 <= 0xEFU)) {
        hi = 0xE0U;
    } else if ((a8 == 0xBD) || (a8 == 0xBF)) {
        hi = 0xBDU;
    } else {
        hi = 0U;
    }
    if (hi != 0xE0U) {
        v = 0;
    } else if (res[0x20] > 1) {
        v = 0;
    } else if (res[0x20] == 0) {
        v = 0;
    } else {
        v = 1;
    }
    if (v == 0) {
        return 0;
    }
    *arg2 = (s32) res[0x26];
    if (*arg2 > 0x3F) {
        *arg2 = -1;
    }
    return 1;
}
