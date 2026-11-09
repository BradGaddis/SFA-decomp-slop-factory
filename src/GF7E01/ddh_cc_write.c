#include "types.h"

extern void MWTRACE(u32, ...);
extern s32 fn_80200028(void *, s32);
__declspec(section ".rodata") extern u8 lbl_8021C6B0[];
extern s32 lbl_80386BB0;

s32 ddh_cc_write(void *buf, s32 len) {
    u8 *msg;
    s32 n;
    u8 *p;
    s32 r;
    msg = lbl_8021C6B0;
    n = len;
    p = buf;
    if (lbl_80386BB0 == 0) {
        MWTRACE(8, msg);
        return -0x2711;
    }
    MWTRACE(8, msg + 0x14, buf, len);
    while (n > 0) {
        MWTRACE(1, msg + 0x40, n);
        r = fn_80200028(p, n);
        if (r == 0) {
            break;
        }
        p += r;
        n -= r;
    }
    return 0;
}
