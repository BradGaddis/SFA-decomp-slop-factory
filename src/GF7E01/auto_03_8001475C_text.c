#include "types.h"

extern f32 lbl_8021D1B0[12];

void fn_8001475C(f32 *dst, const f32 *src) {
    s32 i;

    for (i = 0; i < 12; i++) {
        dst[i] = src[i];
    }
}

void fn_800147C0(f32 *dst, const f32 *src) {
    f32 y = -src[10];
    f32 x = -src[9];
    f32 z = -src[11];

    dst[0] = src[0];
    dst[1] = src[3];
    dst[2] = src[6];
    dst[3] = src[1];
    dst[4] = src[4];
    dst[5] = src[7];
    dst[6] = src[2];
    dst[7] = src[5];
    dst[8] = src[8];
    dst[9] = (x * src[0] + y * src[1]) + z * src[2];
    dst[10] = (x * src[3] + y * src[4]) + z * src[5];
    dst[11] = (x * src[6] + y * src[7]) + z * src[8];
}

void fn_80014854(f32 *dst) {
    s32 i;

    for (i = 0; i < 12; i++) {
        dst[i] = lbl_8021D1B0[i];
    }
}

asm void fn_800148BC(register f32 *dst, register f32 *a, register f32 *b) {
    nofralloc
    li r0, 0
    mtspr GQR0, r0
    psq_l f0, 0(r4), 0, 0
    lfs f1, 8(r4)
    psq_l f2, 0x10(r4), 0, 0
    lfs f3, 0x18(r4)
    psq_l f4, 0x20(r4), 0, 0
    lfs f5, 0x28(r4)
    psq_l f6, 0x30(r4), 0, 0
    psq_l f7, 0x38(r4), 1, 0
    lfs f10, 0(r5)
    lfs f11, 0x10(r5)
    lfs f12, 0x20(r5)
    lfs f13, 0x30(r5)
    ps_merge00 f8, f10, f11
    ps_merge00 f9, f12, f13
    ps_mul f10, f0, f8
    fmadds f11, f1, f9, f10
    ps_sum0 f11, f11, f11, f10
    ps_mul f12, f2, f8
    stfs f11, 0(r3)
    fmadds f13, f3, f9, f12
    ps_sum0 f13, f13, f13, f12
    ps_mul f10, f4, f8
    stfs f13, 0x10(r3)
    fmadds f11, f5, f9, f10
    ps_sum0 f11, f11, f11, f10
    ps_mul f12, f6, f8
    stfs f11, 0x20(r3)
    ps_madd f13, f7, f9, f12
    ps_sum0 f13, f13, f13, f13
    lfs f10, 4(r5)
    lfs f11, 0x14(r5)
    stfs f13, 0x30(r3)
    lfs f12, 0x24(r5)
    lfs f13, 0x34(r5)
    ps_merge00 f8, f10, f11
    ps_merge00 f9, f12, f13
    ps_mul f10, f0, f8
    fmadds f11, f1, f9, f10
    ps_sum0 f11, f11, f11, f10
    ps_mul f12, f2, f8
    stfs f11, 4(r3)
    fmadds f13, f3, f9, f12
    ps_sum0 f13, f13, f13, f12
    ps_mul f10, f4, f8
    stfs f13, 0x14(r3)
    fmadds f11, f5, f9, f10
    ps_sum0 f11, f11, f11, f10
    ps_mul f12, f6, f8
    stfs f11, 0x24(r3)
    ps_madd f13, f7, f9, f12
    ps_sum0 f13, f13, f13, f13
    lfs f10, 8(r5)
    lfs f11, 0x18(r5)
    stfs f13, 0x34(r3)
    lfs f12, 0x28(r5)
    lfs f13, 0x38(r5)
    ps_merge00 f8, f10, f11
    ps_merge00 f9, f12, f13
    ps_mul f10, f0, f8
    fmadds f11, f1, f9, f10
    ps_sum0 f11, f11, f11, f10
    ps_mul f12, f2, f8
    stfs f11, 8(r3)
    fmadds f13, f3, f9, f12
    ps_sum0 f13, f13, f13, f12
    ps_mul f10, f4, f8
    stfs f13, 0x18(r3)
    fmadds f11, f5, f9, f10
    ps_sum0 f11, f11, f11, f10
    ps_mul f12, f6, f8
    stfs f11, 0x28(r3)
    ps_madd f13, f7, f9, f12
    ps_sum0 f13, f13, f13, f13
    ps_merge10 f7, f7, f7
    stw r0, 0xc(r3)
    stfs f13, 0x38(r3)
    stw r0, 0x1c(r3)
    stw r0, 0x2c(r3)
    stfs f7, 0x3c(r3)
    blr
}
