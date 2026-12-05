#include "types.h"

asm void fn_80013408(register f32 *dst, register f32 *src) {
    nofralloc
    lfs f0, 0x0(r4)
    lfs f1, 0x4(r4)
    stfs f0, 0x0(r3)
    lfs f0, 0x8(r4)
    stfs f1, 0x4(r3)
    lfs f1, 0xc(r4)
    stfs f0, 0x8(r3)
    lfs f0, 0x10(r4)
    stfs f1, 0xc(r3)
    lfs f1, 0x14(r4)
    stfs f0, 0x10(r3)
    lfs f0, 0x18(r4)
    stfs f1, 0x14(r3)
    lfs f1, 0x1c(r4)
    stfs f0, 0x18(r3)
    lfs f0, 0x20(r4)
    stfs f1, 0x1c(r3)
    stfs f0, 0x20(r3)
    blr
}

asm void fn_80013454(register f32 *dst, register f32 *src, register f32 *m) {
    nofralloc
    li r0, 0x0
    mtspr GQR0, r0
    psq_l f0, 0x0(r5), 0, 0
    lfs f1, 0x8(r5)
    psq_l f2, 0xc(r5), 0, 0
    lfs f3, 0x14(r5)
    psq_l f4, 0x18(r5), 0, 0
    lfs f5, 0x20(r5)
    psq_l f6, 0x24(r5), 0, 0
    lfs f7, 0x2c(r5)
    lfs f8, 0x0(r4)
    lfs f9, 0x4(r4)
    lfs f10, 0x8(r4)
    ps_mul f11, f8, f0
    fmuls f12, f8, f1
    ps_madd f11, f9, f2, f11
    fmadds f12, f9, f3, f12
    ps_madd f11, f10, f4, f11
    fmadds f12, f10, f5, f12
    ps_add f11, f6, f11
    fadds f12, f7, f12
    psq_st f11, 0x0(r3), 0, 0
    stfs f12, 0x8(r3)
    blr
}

asm void fn_800134B4(register f32 *dst, register f32 *a, register f32 *b) {
    nofralloc
    li r0, 0x0
    mtspr GQR0, r0
    psq_l f0, 0x0(r4), 0, 0
    lfs f1, 0x8(r4)
    psq_l f2, 0xc(r4), 0, 0
    lfs f3, 0x14(r4)
    psq_l f4, 0x18(r4), 0, 0
    lfs f5, 0x20(r4)
    psq_l f6, 0x24(r4), 0, 0
    psq_l f7, 0x2c(r4), 1, 0
    lfs f10, 0x0(r5)
    lfs f11, 0xc(r5)
    lfs f12, 0x18(r5)
    lfs f13, 0x24(r5)
    ps_merge00 f8, f10, f11
    ps_merge00 f9, f12, f13
    ps_mul f10, f0, f8
    fmadds f11, f1, f9, f10
    ps_sum0 f11, f11, f11, f10
    ps_mul f12, f2, f8
    stfs f11, 0x0(r3)
    fmadds f13, f3, f9, f12
    ps_sum0 f13, f13, f13, f12
    ps_mul f10, f4, f8
    stfs f13, 0xc(r3)
    fmadds f11, f5, f9, f10
    ps_sum0 f11, f11, f11, f10
    ps_mul f12, f6, f8
    stfs f11, 0x18(r3)
    ps_madd f13, f7, f9, f12
    ps_sum0 f13, f13, f13, f13
    lfs f10, 0x4(r5)
    lfs f11, 0x10(r5)
    stfs f13, 0x24(r3)
    lfs f12, 0x1c(r5)
    lfs f13, 0x28(r5)
    ps_merge00 f8, f10, f11
    ps_merge00 f9, f12, f13
    ps_mul f10, f0, f8
    fmadds f11, f1, f9, f10
    ps_sum0 f11, f11, f11, f10
    ps_mul f12, f2, f8
    stfs f11, 0x4(r3)
    fmadds f13, f3, f9, f12
    ps_sum0 f13, f13, f13, f12
    ps_mul f10, f4, f8
    stfs f13, 0x10(r3)
    fmadds f11, f5, f9, f10
    ps_sum0 f11, f11, f11, f10
    ps_mul f12, f6, f8
    stfs f11, 0x1c(r3)
    ps_madd f13, f7, f9, f12
    ps_sum0 f13, f13, f13, f13
    lfs f10, 0x8(r5)
    lfs f11, 0x14(r5)
    stfs f13, 0x28(r3)
    lfs f12, 0x20(r5)
    lfs f13, 0x2c(r5)
    ps_merge00 f8, f10, f11
    ps_merge00 f9, f12, f13
    ps_mul f10, f0, f8
    fmadds f11, f1, f9, f10
    ps_sum0 f11, f11, f11, f10
    ps_mul f12, f2, f8
    stfs f11, 0x8(r3)
    fmadds f13, f3, f9, f12
    ps_sum0 f13, f13, f13, f12
    ps_mul f10, f4, f8
    stfs f13, 0x14(r3)
    fmadds f11, f5, f9, f10
    ps_sum0 f11, f11, f11, f10
    ps_mul f12, f6, f8
    stfs f11, 0x20(r3)
    ps_madd f13, f7, f9, f12
    ps_sum0 f13, f13, f13, f13
    stfs f13, 0x2c(r3)
    blr
}
