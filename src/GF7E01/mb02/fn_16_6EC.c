#include "types.h"

extern void fn_16_640();
extern void fn_8001F194();
extern void fn_80020318();
extern void fn_800319F0();
extern void fn_8003CFD0();
extern void fn_8003D1D4();
extern void fn_800D12C0();
extern void fn_8015D1C4();
extern void fn_8015D25C();
extern void fn_8015D2A4();
extern void fn_8015D484();
extern void fn_8015E8A8();
extern void fn_8015E8DC();
extern void fn_8015E904();
extern u8 lbl_16_rodata_23C[];
extern u8 lbl_16_rodata_250[];
extern u8 lbl_16_rodata_270[];
extern u8 lbl_16_rodata_274[];
extern u8 lbl_16_rodata_278[];
extern u8 lbl_802B2900[];
extern u8 lbl_80385B08[];

asm void fn_16_6EC(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x60
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stw r31, -0x14(r12)
    stw r30, -0x18(r12)
    stw r29, -0x1c(r12)
    mr r29, r3
    lwz r5, 0xc8(r3)
    cmplwi r5, 0x0
    beq L_0000073C
    lwz r3, 0x0(r5)
    lwz r0, 0xcc(r29)
    cmplw r3, r0
    bne L_0000073C
    b L_00000740
    L_0000073C:
    li r5, 0x0
    L_00000740:
    cmplwi r5, 0x0
    beq L_00000768
    lbz r0, 0x5(r5)
    clrlwi. r0, r0, 31
    beq L_00000768
    lfs f2, 0xc0(r29)
    lfs f0, 0xc4(r29)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    bne L_0000077C
    L_00000768:
    lis r3, lbl_802B2900@ha
    mr r4, r29
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_0000096C
    L_0000077C:
    lis r4, lbl_80385B08@ha
    lfsu f1, lbl_80385B08@l(r4)
    lis r3, lbl_16_rodata_23C@ha
    fsubs f1, f2, f1
    lfs f0, lbl_16_rodata_23C@l(r3)
    stfs f1, 0xc0(r29)
    lfs f2, 0xc4(r29)
    lfs f1, 0x0(r4)
    fsubs f1, f2, f1
    stfs f1, 0xc4(r29)
    lfs f1, 0xc4(r29)
    fcmpo cr0, f1, f0
    cror eq, lt, eq
    bne L_0000096C
    addi r3, r1, 0x10
    addi r4, r5, 0x80
    addi r5, r29, 0x70
    bl fn_8015E8A8
    addi r3, r1, 0x10
    mr r4, r3
    bl fn_8015E904
    li r3, 0x66
    bl fn_8001F194
    lha r5, 0x20(r3)
    lis r0, 0x4330
    mr r31, r3
    lis r3, lbl_16_rodata_250@ha
    xoris r5, r5, 0x8000
    lis r4, lbl_16_rodata_270@ha
    stw r5, 0x24(r1)
    addi r6, r3, lbl_16_rodata_250@l
    lfd f2, 0x0(r6)
    lis r3, lbl_802B2900@ha
    stw r0, 0x20(r1)
    addi r3, r3, lbl_802B2900@l
    lfs f0, lbl_16_rodata_270@l(r4)
    mr r4, r29
    lfd f1, 0x20(r1)
    li r5, -0x1
    li r6, 0x400
    fsubs f1, f1, f2
    fdivs f31, f1, f0
    bl fn_8003D1D4
    cmplwi r3, 0x0
    beq L_00000968
    lis r4, fn_16_640@ha
    mr r30, r3
    addi r4, r4, fn_16_640@l
    lis r0, 0x4330
    stw r4, 0x20(r3)
    lis r3, lbl_16_rodata_250@ha
    addi r5, r3, lbl_16_rodata_250@l
    lis r3, lbl_16_rodata_274@ha
    lfs f0, 0x70(r29)
    addi r4, r3, lbl_16_rodata_274@l
    lis r3, lbl_80385B08@ha
    stw r0, 0x20(r1)
    lfd f3, 0x0(r5)
    addi r5, r3, lbl_80385B08@l
    stfs f0, 0x80(r30)
    addi r3, r30, 0xc0
    lfs f1, 0x0(r4)
    addi r4, r1, 0x10
    lfs f0, 0x74(r29)
    stfs f0, 0x84(r30)
    lfs f0, 0x78(r29)
    stfs f0, 0x88(r30)
    lha r0, 0x0(r31)
    lfs f0, 0x0(r5)
    xoris r0, r0, 0x8000
    stw r0, 0x24(r1)
    lfd f2, 0x20(r1)
    fsubs f2, f2, f3
    fdivs f1, f2, f1
    fmuls f1, f1, f0
    bl fn_8015E8DC
    lha r0, 0x0(r31)
    lis r7, 0x4330
    lis r4, lbl_16_rodata_250@ha
    lis r3, lbl_16_rodata_274@ha
    xoris r0, r0, 0x8000
    lfd f2, lbl_16_rodata_250@l(r4)
    stw r0, 0x34(r1)
    addi r6, r3, lbl_16_rodata_274@l
    lha r5, 0x2(r31)
    addi r3, r30, 0x90
    stw r7, 0x30(r1)
    addi r4, r30, 0x94
    xoris r0, r5, 0x8000
    lfs f0, 0x0(r6)
    lfd f1, 0x30(r1)
    addi r5, r30, 0xc0
    stw r0, 0x2c(r1)
    fsubs f1, f1, f2
    stw r7, 0x28(r1)
    fdivs f0, f1, f0
    lfd f1, 0x28(r1)
    fsubs f1, f1, f2
    fdivs f0, f1, f0
    stfs f0, 0xcc(r30)
    bl fn_800319F0
    addi r31, r30, 0x40
    bl fn_8015D1C4
    addi r3, r31, 0x40
    bl fn_80020318
    lwz r3, 0x54(r31)
    bl fn_8015D484
    lwz r3, 0x50(r31)
    bl fn_8015D2A4
    mr r3, r31
    bl fn_8015D25C
    mr r3, r30
    mr r5, r31
    addi r6, r30, 0x80
    li r4, 0x66
    li r7, 0x1
    bl fn_800D12C0
    lis r4, lbl_16_rodata_278@ha
    lis r3, lbl_80385B08@ha
    lfs f1, lbl_16_rodata_278@l(r4)
    lfs f0, lbl_80385B08@l(r3)
    fmuls f0, f1, f0
    stfs f0, 0xd0(r30)
    L_00000968:
    stfs f31, 0xc4(r29)
    L_0000096C:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f31, -0x10(r10)
    lwz r31, -0x14(r10)
    lwz r30, -0x18(r10)
    lwz r29, -0x1c(r10)
    mtlr r0
    mr r1, r10
    blr
}
