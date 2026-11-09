#include "types.h"

extern s32 fn_80200048(s32, s32);
extern void MWTRACE(u32, ...);
extern s32 lbl_80386BB8;
extern u8 lbl_8021C790[];

s32 gdev_cc_write(s32 buf, s32 len) {
    u8* msg;
    s32 n;
    s32 p;
    s32 r;

    msg = lbl_8021C790;
    n = len;
    p = buf;
    if (lbl_80386BB8 == 0) {
        MWTRACE(8U, msg);
        return -0x2711;
    }
    MWTRACE(8U, msg + 0x14, buf, len);
    while (n > 0) {
        MWTRACE(1U, msg + 0x40, n);
        r = fn_80200048(p, n);
        if (r == 0) {
            break;
        }
        p += r;
        n -= r;
    }
    return 0;
}
