#include "types.h"

__declspec(section ".data") extern s32 lbl_803636B0;
__declspec(section ".data") extern s32 lbl_803636B4[];

void fn_801ABF80(u8 * __restrict arg0) {
    u8 *self = arg0;
    s32 sp8;
    s32 val;
    s32 t9;
    s32 r31;
    u8 *p;
    void *obj;
    s32 i;
    void ***o;
    void **vt;

    t9 = *(s32 *) (self + 4);
    p = self + ((s8) self[3] * 4);
    obj = *(void **) (p + 4);
    if (obj == NULL) {
        return;
    }

    val = *(s32 *) ((u8 *) obj + 0x1B2) - *(s32 *) (p + 0x14);
    lbl_803636B4[lbl_803636B0++] = val;
    if (lbl_803636B0 == 0x20) {
        lbl_803636B0 = 0;
    }

    if (val < 0 || val > *(s32 *) (self + 0x20)) {
        for (;;) {
        }
    }

    if (t9 == -1) {
        if (val == 0) {
            r31 = 0;
        } else {
            *(s32 *) (self + 4) = 0;
            t9 = 0;
        }
    }
    if (t9 != -1) {
        if (val > t9) {
            r31 = val - t9;
        } else {
            r31 = 0x1000 - (t9 - val);
        }
    }

    r31 = (r31 / 0x800) * 0x800;
    if (r31 > 0) {
        i = 0;
        p = self;
        while (i < (s8) self[3]) {
            o = *(void ****) (p + 0x38);
            vt = *o;
            ((void (*)(void *, s32, s32, s32 *)) vt[6])(o, 1, r31 * 2, &sp8);
            o = *(void ****) (p + 0x38);
            vt = *o;
            ((void (*)(void *, s32, s32 *)) vt[8])(o, 0, &sp8);
            p += 4;
            i += 1;
        }
        *(s32 *) (self + 4) = *(s32 *) (self + 4) + r31;
        if (*(s32 *) (self + 4) >= 0x1000) {
            *(s32 *) (self + 4) = *(s32 *) (self + 4) - 0x1000;
        }
    }
}
