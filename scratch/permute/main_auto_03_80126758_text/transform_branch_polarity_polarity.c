#include "types.h"

extern u8 *lbl_80386450;

u8 fn_80126758(s32 arg0) {
    if (!(lbl_80386450 == NULL)) {
        return 0;
    }
        return 0;
        }
        return *((u8 *) lbl_80386450 + arg0 + 0x370);
        }
        u8 fn_80126778(s32 arg0) {
        if (lbl_80386450 == NULL) {
        return 0;
        }
        return *((u8 *) lbl_80386450 + arg0 + 0x250);
        }
        u32 fn_80126798(s32 arg0) {
        u8 *base;
        u8 *p;
        s32 off;
        u32 v;
        if (arg0 >= 8) {
        return 0;
        }
        base = lbl_80386450;
        off = arg0 * 0x18;
        if (*(u32 *) (base + off) != 0xFFFFFFFFU) {
        p = off + base;
        v = *(u32 *) (p + 4);
        if (v != 0) {
        return v;
        }
}

void fn_801267D8(f32 *arg0, f32 *arg1, f32 *arg2, u32 arg3) {
    u8 *bp;
    s32 k;
    s32 i;
    s32 n;
    s32 off;
    u8 *q;
    u8 *p;

    bp = lbl_80386450;
    for (i = 0; i < 8; i++, bp += 0x18) {
        u8 *v;
        if (bp == NULL) {
            return;
        }
        q = NULL;
        if (i < 8) {
            if (*(u32 *) bp != 0xFFFFFFFFU) {
                v = *(u8 **) (bp + 4);
                q = v ? v : 0;
            }
        }
        if (q != NULL) {
            off = *(s32 *) (q + 0x14);
            if (off != 0) {
                n = *(s32 *) (q + 0x18);
                if (n != 0) {
                    p = q + off;
                    for (k = 0; k < n; k++) {
                        if (*(u32 *) p == arg3) {
                            arg0[0] = *(f32 *) (p + 0xC);
                            arg0[1] = *(f32 *) (p + 0x10);
                            arg0[2] = *(f32 *) (p + 0x14);
                            if (arg1 != NULL) {
                                arg1[0] = *(f32 *) (p + 0x18);
                            }
                            if (arg2 != NULL) {
                                arg2[0] = *(f32 *) (p + 0x1C);
                            }
                            return;
                        }
                        p += 0x20;
                    }
                }
            }
        }
    }
}
