#include "types.h"

extern void fn_8001FDE0(void);
extern void fn_80020510(void);
extern void fn_8002731C(void);
extern void fn_800317AC(void);
extern void fn_800319F0(void);
extern void fn_8003CFD0(void);
extern void fn_800D335C(void);
extern void fn_800FE83C(void);
extern void fn_8015E8A8(void);
extern void fn_8015E904(void);
extern void fn_8015ECBC(void);
extern void fn_8015ECE4(void);
extern M2C_UNK lbl_11_rodata_350;
extern M2C_UNK lbl_11_rodata_354;
extern M2C_UNK lbl_11_rodata_358;
extern M2C_UNK lbl_11_rodata_35C;
extern M2C_UNK lbl_11_rodata_360;
extern M2C_UNK lbl_11_rodata_364;
extern M2C_UNK lbl_11_rodata_368;
extern M2C_UNK lbl_11_rodata_36C;
extern M2C_UNK lbl_802B2900;
extern M2C_UNK lbl_80385AF8;
extern M2C_UNK lbl_80385B08;

asm void fn_11_10F0(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x70
    stwux r1, r1, r11
    mflr r0
    stw r0, 0x4(r12)
    stfd f31, -0x10(r12)
    psq_st f31, -0x8(r12), 0, 0
    stw r31, -0x14(r12)
    stw r30, -0x18(r12)
    lwz r30, 0x100(r3)
    mr r31, r3
    cmplwi r30, 0x0
    beq L_0000113C
    lwz r3, 0x0(r30)
    lwz r0, 0x104(r31)
    cmplw r3, r0
    bne L_0000113C
    b L_00001140
    L_0000113C:
    li r30, 0x0
    L_00001140:
    cmplwi r30, 0x0
    beq L_000013B8
    lbz r0, 0x5(r30)
    rlwinm. r0, r0, 0, 30, 30
    beq L_000013B8
    addi r3, r31, 0x120
    addi r4, r30, 0x70
    addi r5, r31, 0x110
    bl fn_8015E8A8
    lfs f0, 0x70(r30)
    lis r3, lbl_80385AF8@ha
    addi r4, r3, lbl_80385AF8@l
    addi r3, r31, 0x120
    stfs f0, 0x110(r31)
    lfs f0, 0x74(r30)
    stfs f0, 0x114(r31)
    lfs f0, 0x78(r30)
    stfs f0, 0x118(r31)
    lfs f1, 0x120(r31)
    lfs f0, 0x0(r4)
    fmuls f0, f1, f0
    stfs f0, 0x120(r31)
    lfs f1, 0x124(r31)
    lfs f0, 0x0(r4)
    fmuls f0, f1, f0
    stfs f0, 0x124(r31)
    lfs f1, 0x128(r31)
    lfs f0, 0x0(r4)
    fmuls f0, f1, f0
    stfs f0, 0x128(r31)
    bl fn_8015ECE4
    addi r3, r1, 0x30
    addi r4, r30, 0x70
    addi r5, r31, 0x140
    bl fn_8015E8A8
    lfs f1, 0x30(r1)
    addi r3, r1, 0x30
    lfs f0, 0x1d0(r31)
    mr r4, r3
    lfs f2, 0x34(r1)
    fadds f0, f1, f0
    lfs f1, 0x38(r1)
    stfs f0, 0x30(r1)
    lfs f0, 0x1d4(r31)
    fadds f0, f2, f0
    stfs f0, 0x34(r1)
    lfs f0, 0x1d8(r31)
    fadds f0, f1, f0
    stfs f0, 0x38(r1)
    bl fn_80020510
    lis r3, lbl_11_rodata_350@ha
    fmr f31, f1
    lfs f0, lbl_11_rodata_350@l(r3)
    fcmpo cr0, f31, f0
    cror eq, gt, eq
    bne L_000013B8
    lis r3, lbl_11_rodata_354@ha
    lfs f1, 0x34(r1)
    lfs f0, lbl_11_rodata_354@l(r3)
    fcmpo cr0, f1, f0
    ble L_00001238
    stfs f0, 0x34(r1)
    L_00001238:
    addi r3, r1, 0x20
    addi r4, r1, 0x30
    addi r5, r31, 0x150
    bl fn_8015E8A8
    addi r3, r1, 0x20
    bl fn_8015ECE4
    lis r3, lbl_11_rodata_358@ha
    lfs f0, lbl_11_rodata_358@l(r3)
    fcmpo cr0, f1, f0
    bge L_0000127C
    lfs f0, 0x30(r1)
    stfs f0, 0x150(r31)
    lfs f0, 0x34(r1)
    stfs f0, 0x154(r31)
    lfs f0, 0x38(r1)
    stfs f0, 0x158(r31)
    b L_000012E0
    L_0000127C:
    lfs f0, 0x130(r31)
    addi r3, r31, 0x150
    lfs f2, 0x20(r1)
    mr r4, r3
    fdivs f3, f0, f1
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    fmuls f2, f2, f3
    fmuls f1, f1, f3
    fmuls f0, f0, f3
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    lfs f0, 0x150(r31)
    fadds f0, f0, f2
    stfs f0, 0x150(r31)
    lfs f1, 0x154(r31)
    lfs f0, 0x24(r1)
    fadds f0, f1, f0
    stfs f0, 0x154(r31)
    lfs f1, 0x158(r31)
    lfs f0, 0x28(r1)
    fadds f0, f1, f0
    stfs f0, 0x158(r31)
    bl fn_8015E904
    L_000012E0:
    addi r3, r31, 0x150
    addi r4, r31, 0x120
    bl fn_8015ECBC
    lis r3, lbl_11_rodata_35C@ha
    lfs f2, 0x12c(r31)
    lfs f0, lbl_11_rodata_35C@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00001358
    lis r3, lbl_11_rodata_360@ha
    lfs f1, 0x1c0(r31)
    lfs f0, lbl_11_rodata_360@l(r3)
    fcmpo cr0, f1, f0
    ble L_0000136C
    lis r3, lbl_11_rodata_364@ha
    lfs f0, lbl_11_rodata_364@l(r3)
    fcmpo cr0, f31, f0
    bge L_00001348
    lis r3, lbl_80385B08@ha
    li r0, 0x1
    lfs f0, lbl_80385B08@l(r3)
    fsubs f0, f1, f0
    stfs f0, 0x1c0(r31)
    lfs f2, 0x1c4(r31)
    sth r0, 0x1dc(r31)
    b L_0000136C
    L_00001348:
    lis r3, lbl_11_rodata_368@ha
    lfs f0, lbl_11_rodata_368@l(r3)
    stfs f0, 0x1c0(r31)
    b L_0000136C
    L_00001358:
    lis r4, lbl_11_rodata_368@ha
    lis r3, lbl_11_rodata_36C@ha
    lfs f0, lbl_11_rodata_368@l(r4)
    lfs f2, lbl_11_rodata_36C@l(r3)
    stfs f0, 0x1c0(r31)
    L_0000136C:
    lha r0, 0x1dc(r31)
    cmpwi r0, 0x0
    beq L_00001394
    lis r3, lbl_11_rodata_36C@ha
    lfs f0, lbl_11_rodata_36C@l(r3)
    fcmpo cr0, f31, f0
    ble L_00001394
    lis r3, lbl_11_rodata_360@ha
    lfs f0, lbl_11_rodata_360@l(r3)
    stfs f0, 0x160(r31)
    L_00001394:
    lfs f0, 0x1c8(r31)
    lis r3, lbl_11_rodata_360@ha
    lfs f1, 0x15c(r31)
    fctiwz f0, f0
    lfs f3, lbl_11_rodata_360@l(r3)
    stfd f0, 0x40(r1)
    lwz r3, 0x44(r1)
    bl fn_800317AC
    stfs f1, 0x15c(r31)
    L_000013B8:
    addi r3, r31, 0x140
    li r4, 0x0
    bl fn_8002731C
    cmpwi r3, 0x1
    beq L_000013DC
    blt L_00001418
    cmpwi r3, 0x4
    bge L_00001418
    b L_00001408
    L_000013DC:
    lis r4, lbl_11_rodata_350@ha
    addi r3, r1, 0x10
    lfs f1, lbl_11_rodata_350@l(r4)
    addi r7, r31, 0x80
    li r4, 0x0
    li r5, 0x0
    li r6, 0x18
    li r8, 0x0
    li r9, 0x0
    li r10, 0x1
    bl fn_800D335C
    L_00001408:
    li r3, 0x1
    li r0, 0x0
    sth r3, 0xe2(r31)
    sth r0, 0xde(r31)
    L_00001418:
    lhz r0, 0xe2(r31)
    cmplwi r0, 0x0
    beq L_0000144C
    lha r0, 0xde(r31)
    cmpwi r0, 0x0
    bgt L_00001444
    lis r3, lbl_802B2900@ha
    mr r4, r31
    addi r3, r3, lbl_802B2900@l
    bl fn_8003CFD0
    b L_00001494
    L_00001444:
    li r0, 0x0
    sth r0, 0xe2(r31)
    L_0000144C:
    mr r3, r31
    bl fn_8001FDE0
    lfs f1, 0x80(r31)
    li r3, 0x0
    lfs f2, 0x84(r31)
    li r4, 0x2
    lfs f3, 0x88(r31)
    bl fn_800FE83C
    lfs f0, 0x140(r31)
    addi r3, r31, 0x90
    addi r4, r31, 0x94
    addi r5, r31, 0x150
    stfs f0, 0x80(r31)
    lfs f0, 0x144(r31)
    stfs f0, 0x84(r31)
    lfs f0, 0x148(r31)
    stfs f0, 0x88(r31)
    bl fn_800319F0
    L_00001494:
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lwz r0, 0x4(r10)
    lfd f31, -0x10(r10)
    lwz r31, -0x14(r10)
    lwz r30, -0x18(r10)
    mtlr r0
    mr r1, r10
    blr
}
