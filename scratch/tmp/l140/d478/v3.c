#include "types.h"

__declspec(section ".data") extern f32 lbl_11_rodata_15D4;
__declspec(section ".data") extern f32 lbl_11_rodata_15D8;
__declspec(section ".data") extern f32 lbl_11_rodata_1640;
extern f32 lbl_80385B08;

s32 fn_11_3D478(s32 arg0, void *arg1, s32 arg2, f32 farg0) {
    f32 t;
    f32 *p;

    if (arg0 != 0x21) {
        goto fail;
    }
    if ((lbl_11_rodata_15D8 == farg0) && (arg2 == 0)) {
        return -1;
    }
    p = (f32 *) arg1;
    if (lbl_11_rodata_15D8 != farg0) {
        t = farg0 * lbl_11_rodata_15D4;
        if (t > lbl_11_rodata_15D8) {
            *(s32 *) arg1 = 3;
            p[1] = lbl_80385B08 * t + p[1];
            p[3] = lbl_80385B08 * t + p[3];
        } else if (t < lbl_11_rodata_15D8) {
            *(s32 *) arg1 = 3;
            p[1] = p[1] - lbl_80385B08 * t;
            p[3] = p[3] - lbl_80385B08 * t;
        }
    }
    if (arg2 != 0) {
        if (arg2 > 0) {
            *(s32 *) arg1 = 3;
            t = (f32) arg2 * lbl_11_rodata_1640;
            p[1] = lbl_80385B08 * t + p[1];
            p[3] = p[3] - lbl_80385B08 * t;
        } else if (arg2 < 0) {
            *(s32 *) arg1 = 3;
            t = -((f32) arg2 * lbl_11_rodata_1640);
            p[1] = p[1] - lbl_80385B08 * t;
            p[3] = lbl_80385B08 * t + p[3];
        }
    }
    return 0;
fail:
    return -1;
}
