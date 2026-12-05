#include "types.h"

extern u8 lbl_802FA0F0[];
extern void fn_8015EE30(void);

asm void fn_80180D0C(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x70
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    stfd f28, -0x40(r12)
    psq_st f28, -0x38(r12), 0, 0
    stfd f27, -0x50(r12)
    psq_st f27, -0x48(r12), 0, 0
    lfs f4, 0x2c(r3)
    fneg f3, f1
    lfs f0, 0(r0)
    fneg f2, f2
    lfs f5, 0x20(r3)
    fmuls f31, f0, f4
    lfs f30, 0x24(r3)
    fsubs f1, f5, f4
    lfs f6, 0x0(r3)
    fsubs f4, f30, f4
    lfs f29, 0x14(r3)
    fsubs f5, f5, f31
    lfs f0, 0(r0)
    fdivs f7, f1, f6
    lfs f1, 0(r0)
    addi r3, r1, 0x10
    stfs f3, 0(r0)
    stfs f2, 0(r0)
    mr r4, r3
    fdivs f28, f5, f6
    stfs f1, 0x10(r1)
    stfs f0, 0x14(r1)
    stfs f7, 0x18(r1)
    stfs f0, 0x1c(r1)
    fdivs f27, f4, f29
    bl fn_8015EE30
    lfs f3, 0x18(r1)
    lis r3, lbl_802FA0F0@ha
    addi r5, r3, lbl_802FA0F0@l
    lfs f5, 0x10(r1)
    lfs f4, 0x14(r1)
    addi r3, r1, 0x10
    lfs f2, 0x1c(r1)
    mr r4, r3
    lfs f1, 0(r0)
    lfs f0, 0(r0)
    stfs f5, 0x0(r5)
    stfs f4, 0x10(r5)
    stfs f3, 0x20(r5)
    stfs f2, 0x30(r5)
    stfs f1, 0x10(r1)
    stfs f0, 0x14(r1)
    stfs f27, 0x18(r1)
    stfs f1, 0x1c(r1)
    bl fn_8015EE30
    fneg f0, f28
    lfs f4, 0x18(r1)
    lis r3, lbl_802FA0F0@ha
    lfs f6, 0x10(r1)
    addi r5, r3, lbl_802FA0F0@l
    lfs f5, 0x14(r1)
    lfs f3, 0x1c(r1)
    addi r3, r1, 0x10
    lfs f1, 0(r0)
    mr r4, r3
    lfs f2, 0(r0)
    stfs f6, 0x4(r5)
    stfs f5, 0x14(r5)
    stfs f4, 0x24(r5)
    stfs f3, 0x34(r5)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f1, 0x1c(r1)
    bl fn_8015EE30
    fsubs f0, f30, f31
    lis r4, lbl_802FA0F0@ha
    addi r3, r1, 0x10
    lfs f6, 0x10(r1)
    lfs f2, 0(r0)
    addi r5, r4, lbl_802FA0F0@l
    fdivs f0, f0, f29
    lfs f3, 0x1c(r1)
    lfs f5, 0x14(r1)
    mr r4, r3
    lfs f4, 0x18(r1)
    lfs f1, 0(r0)
    fneg f0, f0
    stfs f6, 0x8(r5)
    stfs f5, 0x18(r5)
    stfs f4, 0x28(r5)
    stfs f3, 0x38(r5)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    stfs f2, 0x1c(r1)
    bl fn_8015EE30
    lis r3, lbl_802FA0F0@ha
    lfs f3, 0x10(r1)
    addi r3, r3, lbl_802FA0F0@l
    lfs f2, 0x14(r1)
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    stfs f3, 0xc(r3)
    stfs f2, 0x1c(r3)
    stfs f1, 0x2c(r3)
    stfs f0, 0x3c(r3)
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    psq_l f28, -0x38(r10), 0, 0
    lfd f28, -0x40(r10)
    psq_l f27, -0x48(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f27, -0x50(r10)
    mtlr r0
    mr r1, r10
    blr
}

asm void fn_80180F0C(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x70
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stfd f29, -0x30(r12)
    psq_st f29, -0x28(r12), 0, 0
    stfd f28, -0x40(r12)
    psq_st f28, -0x38(r12), 0, 0
    stfd f27, -0x50(r12)
    psq_st f27, -0x48(r12), 0, 0
    lfs f5, 0(r0)
    fneg f3, f1
    lfs f30, 0x30(r3)
    fneg f0, f2
    lfs f28, 0x34(r3)
    fsubs f4, f5, f30
    lfs f31, 0x0(r3)
    lfs f29, 0x14(r3)
    fsubs f2, f5, f28
    lfs f1, 0(r0)
    addi r3, r1, 0x10
    fdivs f4, f4, f31
    stfs f3, 0(r0)
    mr r4, r3
    stfs f0, 0(r0)
    stfs f5, 0x10(r1)
    stfs f1, 0x14(r1)
    fneg f0, f4
    stfs f1, 0x18(r1)
    fdivs f27, f2, f29
    stfs f0, 0x1c(r1)
    bl fn_8015EE30
    fneg f0, f27
    lfs f3, 0x1c(r1)
    lis r3, lbl_802FA0F0@ha
    lfs f6, 0x10(r1)
    addi r5, r3, lbl_802FA0F0@l
    lfs f5, 0x14(r1)
    lfs f4, 0x18(r1)
    addi r3, r1, 0x10
    lfs f2, 0(r0)
    mr r4, r3
    lfs f1, 0(r0)
    stfs f6, 0x0(r5)
    stfs f5, 0x10(r5)
    stfs f4, 0x20(r5)
    stfs f3, 0x30(r5)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_8015EE30
    lfs f2, 0(r0)
    lis r3, lbl_802FA0F0@ha
    lfs f6, 0x10(r1)
    addi r5, r3, lbl_802FA0F0@l
    fsubs f0, f2, f30
    lfs f5, 0x14(r1)
    lfs f4, 0x18(r1)
    addi r3, r1, 0x10
    lfs f1, 0(r0)
    mr r4, r3
    fdivs f0, f0, f31
    lfs f3, 0x1c(r1)
    stfs f6, 0x4(r5)
    stfs f5, 0x14(r5)
    stfs f4, 0x24(r5)
    stfs f3, 0x34(r5)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f1, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_8015EE30
    lfs f1, 0(r0)
    lis r3, lbl_802FA0F0@ha
    lfs f5, 0x14(r1)
    addi r5, r3, lbl_802FA0F0@l
    fsubs f0, f1, f28
    lfs f6, 0x10(r1)
    lfs f4, 0x18(r1)
    addi r3, r1, 0x10
    lfs f2, 0(r0)
    mr r4, r3
    fdivs f0, f0, f29
    lfs f3, 0x1c(r1)
    stfs f6, 0x8(r5)
    stfs f5, 0x18(r5)
    stfs f4, 0x28(r5)
    stfs f3, 0x38(r5)
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f0, 0x1c(r1)
    bl fn_8015EE30
    lis r3, lbl_802FA0F0@ha
    lfs f3, 0x10(r1)
    addi r3, r3, lbl_802FA0F0@l
    lfs f2, 0x14(r1)
    lfs f1, 0x18(r1)
    lfs f0, 0x1c(r1)
    stfs f3, 0xc(r3)
    stfs f2, 0x1c(r3)
    stfs f1, 0x2c(r3)
    stfs f0, 0x3c(r3)
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    psq_l f28, -0x38(r10), 0, 0
    lfd f28, -0x40(r10)
    psq_l f27, -0x48(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f27, -0x50(r10)
    mtlr r0
    mr r1, r10
    blr
}
