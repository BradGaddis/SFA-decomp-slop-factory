#include "types.h"

typedef struct {
    u32 p0;
    u32 p4;
    s16 h8;
    s16 hA;
    s16 hC;
} G;

__declspec(section ".data") extern u8 lbl_80223CE8[];
__declspec(section ".data") extern G lbl_802A65A0;

u32 fn_80024BB0(u32 arg0, s32 arg1) {
    s32 v = arg1;

    if (!(v >= 0)) {
        return 0;
    }
        goto keep;
        }
        if (v < 0xD8) {
        goto keep;
        }
        v = 0;
        keep:
        *(s32 *)(arg0 + 4) = 0;
        *(s16 *)(arg0 + 8) = 0;
        *(u8 *)(arg0 + 0xC) = 0x1E;
        *(u32 *)arg0 = (u32)(lbl_80223CE8 + (v << 5));
        return (u32)v;
        }
        s32 fn_80024BF4(s32 *arg0) {
        u8 *e;
        s32 n;
        s32 i;
        i = *arg0;
        if (i < 0) {
        goto fail;
        }
        n = lbl_802A65A0.h8;
        if (i < n) {
        goto pre;
        }
        fail:
        return 0;
        hdr:
        for (; i < n; i++) {
        u32 *q = *(u32 **)e;
        if (q != 0 && *(u32 *)(e + 4) == *q) {
        *arg0 = i + 1;
        return lbl_802A65A0.p0 + i * 0xA0;
        }
        e += 0xA0;
pre:
    e = (u8 *)lbl_802A65A0.p0 + i * 0xA0;
    goto hdr;
}

void fn_80024C88(void) {
}
