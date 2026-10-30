#include "types.h"

extern void fn_80025494();
extern void fn_800317AC();
extern void fn_80066520();
extern void fn_8015E8A8();
extern void fn_801FFB30();
extern u8 lbl_16_rodata_340[];
extern u8 lbl_16_rodata_348[];
extern u8 lbl_16_rodata_34C[];
extern u8 lbl_16_rodata_350[];
extern u8 lbl_16_rodata_360[];
extern u8 lbl_16_rodata_364[];
extern u8 lbl_80385B08[];

asm void fn_16_55B8(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0xb0
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stfd f30, -0x20(r12)
    psq_st f30, -0x18(r12), 0, 0
    stw r31, -0x24(r12)
    lis r5, lbl_16_rodata_340@ha
    lfs f2, 0x34(r3)
    lfs f0, lbl_16_rodata_340@l(r5)
    fmr f30, f1
    mr r31, r3
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_0000560C
    fmr f1, f0
    b L_000057DC
    L_0000560C:
    lfs f2, 0x0(r4)
    addi r3, r1, 0x10
    lfs f1, 0x4(r4)
    li r6, 0x1
    lfs f0, 0x8(r4)
    addi r4, r1, 0x4c
    stfs f2, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x18(r1)
    lwz r5, 0x0(r31)
    bl fn_80066520
    lis r4, lbl_16_rodata_350@ha
    lis r3, lbl_16_rodata_348@ha
    lfs f2, lbl_16_rodata_350@l(r4)
    lfs f3, lbl_16_rodata_348@l(r3)
    li r3, 0x2f8
    fadds f1, f2, f1
    lfs f0, 0x10(r1)
    stfs f1, 0x14(r1)
    stfs f0, 0x50(r31)
    lfs f1, 0x54(r31)
    lfs f2, 0x14(r1)
    bl fn_800317AC
    stfs f1, 0x54(r31)
    lis r3, lbl_16_rodata_340@ha
    lis r4, lbl_80385B08@ha
    lfs f1, lbl_16_rodata_340@l(r3)
    lfs f0, 0x18(r1)
    stfs f0, 0x58(r31)
    lha r0, 0x52(r1)
    stw r0, 0x6c(r31)
    lfs f2, lbl_80385B08@l(r4)
    lfs f0, 0x34(r31)
    fmadds f0, f30, f2, f0
    stfs f0, 0x34(r31)
    lfs f2, 0x34(r31)
    fcmpo cr0, f2, f1
    cror eq, gt, eq
    bne L_000056C8
    stfs f1, 0x34(r31)
    lfs f0, 0x50(r31)
    stfs f0, 0x20(r31)
    lfs f0, 0x54(r31)
    stfs f0, 0x24(r31)
    lfs f0, 0x58(r31)
    stfs f0, 0x28(r31)
    b L_000057DC
    L_000056C8:
    lis r4, lbl_16_rodata_360@ha
    lis r3, lbl_16_rodata_34C@ha
    lfs f1, lbl_16_rodata_360@l(r4)
    lfs f0, lbl_16_rodata_34C@l(r3)
    fmuls f1, f1, f2
    fmuls f1, f1, f0
    bl fn_801FFB30
    lis r3, lbl_16_rodata_360@ha
    frsp f31, f1
    lfs f0, 0x34(r31)
    lfs f1, lbl_16_rodata_360@l(r3)
    fmuls f1, f1, f0
    bl fn_801FFB30
    frsp f30, f1
    addi r3, r1, 0x10
    addi r4, r31, 0x50
    addi r5, r31, 0x40
    bl fn_8015E8A8
    lfs f2, 0x10(r1)
    lis r3, lbl_16_rodata_350@ha
    lfs f1, 0x14(r1)
    addi r4, r3, lbl_16_rodata_350@l
    lfs f0, 0x18(r1)
    fmuls f3, f2, f31
    fmuls f5, f1, f31
    lfs f1, 0x0(r4)
    fmuls f4, f0, f31
    lis r3, lbl_16_rodata_364@ha
    stfs f3, 0x10(r1)
    lfs f0, lbl_16_rodata_364@l(r3)
    stfs f5, 0x14(r1)
    li r7, 0x0
    li r6, 0x50
    li r5, 0x63
    stfs f4, 0x18(r1)
    li r4, 0x5
    li r0, 0x1
    addi r3, r1, 0x20
    lfs f2, 0x40(r31)
    fadds f3, f3, f2
    stfs f3, 0x10(r1)
    lfs f2, 0x44(r31)
    fadds f2, f5, f2
    stfs f2, 0x14(r1)
    fmadds f1, f1, f30, f2
    lfs f2, 0x48(r31)
    fadds f2, f4, f2
    stfs f1, 0x14(r1)
    stfs f2, 0x18(r1)
    stfs f3, 0x20(r31)
    lfs f1, 0x14(r1)
    stfs f1, 0x24(r31)
    lfs f1, 0x18(r1)
    stfs f1, 0x28(r31)
    lfs f3, 0x10(r1)
    lfs f2, 0x14(r1)
    lfs f1, 0x18(r1)
    stw r7, 0x20(r1)
    stw r6, 0x44(r1)
    sth r5, 0x48(r1)
    stb r4, 0x4a(r1)
    stb r0, 0x40(r1)
    stfs f3, 0x24(r1)
    stfs f2, 0x28(r1)
    stfs f1, 0x2c(r1)
    stfs f0, 0x30(r1)
    bl fn_80025494
    lis r3, lbl_16_rodata_348@ha
    lfs f1, lbl_16_rodata_348@l(r3)
    L_000057DC:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    lwz r0, 0x4(r10)
    lwz r31, -0x24(r10)
    mtlr r0
    mr r1, r10
    blr
}
