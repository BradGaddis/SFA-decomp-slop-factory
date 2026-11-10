#include "types.h"

extern s32 DBQueryData();
extern s32 DBRead(void *, s32);
extern void CircleBufferWriteBytes(void *, void *, s32);
extern void CircleBufferReadBytes(void *, void *, s32);
extern s32 fn_801EEBA4(void *);
extern void MWTRACE(u32, ...);
extern s32 lbl_80386BB8;
extern u8 lbl_8021C7EC[];
extern u8 lbl_8021C814[];
extern u8 lbl_80384CA0[];

s32 gdev_cc_read(s32 buf, s32 len) {
    u8 sp8[0x4F4];
    s32 avail;
    u32 total;
    s32 n;
    u32 r;

    r = 0;
    total = len;
    if (lbl_80386BB8 == 0) {
        return -0x2711;
    }
    MWTRACE(1U, lbl_8021C7EC, len, len);
    while ((avail = fn_801EEBA4(lbl_80384CA0)) < total) {
        r = 0;
        n = DBQueryData();
        if (n != 0) {
            r = DBRead(sp8, total);
            if (r == 0) {
                CircleBufferWriteBytes(lbl_80384CA0, sp8, n);
            }
        }
    }
    if (r == 0) {
        CircleBufferReadBytes(lbl_80384CA0, (void *)buf, len);
    } else {
        MWTRACE(8U, lbl_8021C814, r);
    }
    return r;
}
