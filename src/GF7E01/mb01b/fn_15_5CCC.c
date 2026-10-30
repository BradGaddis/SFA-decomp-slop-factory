#include "types.h"

extern void fn_800D1600();
extern void fn_800D335C();
extern u8 lbl_15_rodata_1C8[];
extern u8 lbl_15_rodata_210[];
extern u8 lbl_15_rodata_C0[];
extern u8 lbl_15_rodata_F4[];

asm void fn_15_5CCC(void) {
    nofralloc
    stwu r1, -0x50(r1)
    mflr r0
    stw r0, 0x54(r1)
    stfd f31, 0x40(r1)
    psq_st f31, 0x48(r1), 0, 0
    stw r31, 0x3c(r1)
    mr r31, r3
    lwz r3, 0xc(r3)
    li r7, 0x0
    cmplwi r3, 0x0
    beq L_00005D0C
    lwz r3, 0x0(r3)
    lwz r0, 0x10(r31)
    cmplw r3, r0
    bne L_00005D0C
    li r7, 0x1
    L_00005D0C:
    clrlwi. r0, r7, 24
    bne L_00005E7C
    lis r3, lbl_15_rodata_C0@ha
    lfs f3, lbl_15_rodata_C0@l(r3)
    stfs f3, 0x0(r31)
    lfs f2, 0x8(r6)
    lfs f1, 0x4(r6)
    lfs f0, 0x0(r6)
    stfs f0, 0x80(r31)
    stfs f1, 0x84(r31)
    stfs f2, 0x88(r31)
    lfs f1, 0x80(r31)
    lfs f0, 0x84(r31)
    lfs f2, 0x88(r31)
    fmuls f1, f1, f1
    fmuls f0, f0, f0
    lfs f12, 0x0(r5)
    fmuls f2, f2, f2
    lfs f13, 0x4(r5)
    lfs f31, 0x8(r5)
    fadds f0, f1, f0
    fadds f0, f2, f0
    fcmpu cr0, f0, f3
    beq L_00005D74
    frsqrte f3, f0
    frsp f3, f3
    L_00005D74:
    lfs f0, 0x80(r31)
    lis r3, lbl_15_rodata_210@ha
    addi r5, r3, lbl_15_rodata_210@l
    lfs f1, 0x84(r31)
    fmuls f9, f0, f3
    lfs f0, 0x88(r31)
    fmuls f10, f1, f3
    lis r3, lbl_15_rodata_C0@ha
    fmuls f11, f0, f3
    addi r7, r3, lbl_15_rodata_C0@l
    frsp f3, f9
    lfs f2, 0x0(r5)
    frsp f1, f10
    lfs f4, 0x0(r7)
    frsp f0, f11
    lis r3, lbl_15_rodata_1C8@ha
    fmuls f7, f1, f2
    addi r5, r3, lbl_15_rodata_1C8@l
    fmuls f8, f3, f2
    lfs f3, 0x0(r5)
    fmuls f6, f0, f2
    lis r3, lbl_15_rodata_F4@ha
    frsp f0, f8
    lfs f1, lbl_15_rodata_F4@l(r3)
    frsp f5, f7
    mr r5, r4
    frsp f2, f6
    stfs f9, 0x18(r1)
    fadds f0, f0, f12
    stfs f10, 0x1c(r1)
    fadds f5, f5, f13
    addi r3, r1, 0x10
    fadds f2, f2, f31
    stfs f11, 0x20(r1)
    stfs f0, 0x80(r31)
    addi r4, r31, 0xc
    li r7, 0x0
    li r8, 0x0
    stfs f5, 0x84(r31)
    li r9, 0x0
    li r10, 0x1
    stfs f2, 0x88(r31)
    stfs f4, 0x98(r31)
    stfs f4, 0x9c(r31)
    stfs f4, 0xa0(r31)
    lfs f0, 0x0(r6)
    lfs f2, 0x4(r6)
    li r6, 0xc7
    fmuls f0, f3, f0
    stfs f8, 0x24(r1)
    fmuls f2, f3, f2
    stfs f7, 0x28(r1)
    stfs f0, 0xa4(r31)
    stfs f2, 0xa8(r31)
    stfs f6, 0x2c(r1)
    stfs f4, 0xac(r31)
    bl fn_800D335C
    lwz r7, 0xc(r31)
    addi r3, r1, 0x8
    lwz r0, 0x10(r31)
    addi r5, r31, 0x14
    li r4, 0xb
    li r6, -0x1
    stw r7, 0x8(r1)
    stw r0, 0xc(r1)
    bl fn_800D1600
    L_00005E7C:
    psq_l f31, 0x48(r1), 0, 0
    lwz r0, 0x54(r1)
    lfd f31, 0x40(r1)
    lwz r31, 0x3c(r1)
    mtlr r0
    addi r1, r1, 0x50
    blr
}
