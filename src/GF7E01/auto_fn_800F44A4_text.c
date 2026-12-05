#include "types.h"

extern u8 lbl_802156DC[];
extern u8 lbl_802D2700[];
extern void fn_800C93A0(void);
extern void fn_800D1834(void);
extern void fn_800D27A8(void);
extern void fn_800D32DC(void);
extern void fn_800D335C(void);
extern void fn_800D38E4(void);
extern void fn_800D3D44(void);
extern void fn_800EF830(void);
extern void fn_800EF924(void);
extern void fn_800EFBD0(void);
extern void fn_801F9500(void);

asm void fn_800F44A4(void) {
    nofralloc
    stwu r1, -0x1c0(r1)
    mflr r0
    stw r0, 0x1c4(r1)
    stfd f31, 0x1b0(r1)
    psq_st f31, 0x1b8(r1), 0, 0
    stfd f30, 0x1a0(r1)
    psq_st f30, 0x1a8(r1), 0, 0
    stfd f29, 0x190(r1)
    psq_st f29, 0x198(r1), 0, 0
    stfd f28, 0x180(r1)
    psq_st f28, 0x188(r1), 0, 0
    stfd f27, 0x170(r1)
    psq_st f27, 0x178(r1), 0, 0
    stfd f26, 0x160(r1)
    psq_st f26, 0x168(r1), 0, 0
    stw r31, 0x15c(r1)
    stw r30, 0x158(r1)
    stw r29, 0x154(r1)
    stw r28, 0x150(r1)
    mr r31, r3
    lwz r3, 0x4(r3)
    bl fn_800D38E4
    cmplwi r3, 0x0
    beq L_800F450C
    lfs f0, 0(r0)
    stfs f0, 0x10(r31)
    L_800F450C:
    mr r3, r31
    lwz r12, 0x0(r31)
    lwz r12, 0xc(r12)
    mtctr r12
    bctrl
    cmplwi r3, 0x0
    beq L_800F4D78
    lis r3, lbl_802D2700@ha
    mr r30, r31
    addi r5, r3, lbl_802D2700@l
    mr r29, r31
    lwz r4, 0x0(r5)
    li r28, 0x0
    lwz r3, 0x4(r5)
    lwz r0, 0x8(r5)
    stw r4, 0x98(r1)
    stw r3, 0x9c(r1)
    stw r0, 0xa0(r1)
    L_800F4554:
    lwz r3, 0x2c(r30)
    addi r4, r29, 0x38
    lfs f5, 0x98(r1)
    lfs f0, 0x0(r3)
    lfs f3, 0x9c(r1)
    stfs f0, 0x38(r29)
    lfs f1, 0xa0(r1)
    lfs f0, 0x4(r3)
    stfs f0, 0x3c(r29)
    lfs f0, 0x8(r3)
    stfs f0, 0x40(r29)
    lfs f4, 0x38(r29)
    lfs f2, 0x3c(r29)
    lfs f0, 0x40(r29)
    fadds f4, f5, f4
    fadds f2, f3, f2
    lwz r3, 0x4(r31)
    fadds f0, f1, f0
    stfs f4, 0x98(r1)
    stfs f2, 0x9c(r1)
    stfs f0, 0xa0(r1)
    bl fn_800D3D44
    addi r28, r28, 0x1
    addi r29, r29, 0x18
    cmpwi r28, 0x3
    addi r30, r30, 0x4
    blt L_800F4554
    mulli r3, r28, 0x18
    lfs f0, 0x38(r31)
    li r0, 0x3
    lfs f2, 0(r0)
    mr r4, r31
    add r3, r31, r3
    stfs f0, 0x38(r3)
    li r5, 0x0
    lfs f0, 0x3c(r31)
    stfs f0, 0x3c(r3)
    lfs f0, 0x40(r31)
    stfs f0, 0x40(r3)
    mtctr r0
    L_800F45F4:
    addi r0, r5, 0x1
    lfs f1, 0x38(r4)
    mulli r0, r0, 0x18
    lfs f4, 0x3c(r4)
    lfs f5, 0x40(r4)
    addi r5, r5, 0x1
    add r3, r31, r0
    lfs f0, 0x38(r3)
    lfs f3, 0x3c(r3)
    fadds f1, f1, f0
    lfs f0, 0x40(r3)
    fadds f4, f4, f3
    fadds f5, f5, f0
    frsp f0, f1
    stfs f1, 0x80(r1)
    frsp f3, f4
    frsp f1, f5
    stfs f4, 0x84(r1)
    fmuls f0, f0, f2
    fmuls f3, f3, f2
    stfs f5, 0x88(r1)
    fmuls f1, f1, f2
    stfs f0, 0x44(r4)
    stfs f3, 0x48(r4)
    stfs f1, 0x4c(r4)
    addi r4, r4, 0x18
    bdnz L_800F45F4
    xoris r6, r5, 0x8000
    lis r0, 0x4330
    stw r6, 0xac(r1)
    addi r3, r31, 0x8c
    lfd f9, 0(r0)
    addi r4, r1, 0x74
    stw r0, 0xa8(r1)
    addi r5, r1, 0x50
    lfs f3, 0x98(r1)
    lfd f0, 0xa8(r1)
    stw r6, 0xb4(r1)
    fsub f0, f0, f9
    lfs f7, 0x9c(r1)
    stw r0, 0xb0(r1)
    lfs f2, 0xa0(r1)
    lfd f1, 0xb0(r1)
    fdiv f3, f3, f0
    stw r6, 0xbc(r1)
    lfs f6, 0x38(r31)
    stw r0, 0xb8(r1)
    lfs f5, 0x3c(r31)
    lfd f0, 0xb8(r1)
    frsp f8, f3
    lfs f4, 0x40(r31)
    fsub f3, f1, f9
    fsub f1, f0, f9
    fsubs f0, f6, f8
    stfs f8, 0x98(r1)
    fdiv f3, f7, f3
    stfs f0, 0x44(r1)
    lwz r0, 0x44(r1)
    stw r0, 0x50(r1)
    frsp f3, f3
    fdiv f0, f2, f1
    stfs f3, 0x9c(r1)
    frsp f2, f0
    fsubs f1, f5, f3
    fsubs f0, f4, f2
    stfs f2, 0xa0(r1)
    stfs f1, 0x48(r1)
    stfs f0, 0x4c(r1)
    lwz r6, 0x48(r1)
    lwz r0, 0x4c(r1)
    stw r6, 0x54(r1)
    stw r0, 0x58(r1)
    lfs f0, 0x58(r31)
    lfs f1, 0x54(r31)
    fsubs f8, f0, f4
    lfs f0, 0x50(r31)
    fsubs f7, f1, f5
    lfs f3, 0x68(r31)
    fsubs f0, f0, f6
    lfs f2, 0x6c(r31)
    lfs f1, 0x70(r31)
    fsubs f3, f3, f6
    frsp f9, f7
    stfs f0, 0x5c(r1)
    fsubs f5, f2, f5
    frsp f6, f8
    stfs f7, 0x60(r1)
    fsubs f4, f1, f4
    frsp f7, f0
    stfs f8, 0x64(r1)
    fmuls f2, f6, f5
    fmuls f0, f9, f3
    fmuls f1, f7, f4
    fmsubs f2, f9, f4, f2
    fmsubs f0, f7, f5, f0
    fmsubs f1, f6, f3, f1
    stfs f2, 0x68(r1)
    stfs f1, 0x6c(r1)
    lwz r7, 0x68(r1)
    stfs f0, 0x70(r1)
    lwz r6, 0x6c(r1)
    lwz r0, 0x70(r1)
    stw r7, 0x74(r1)
    stw r6, 0x78(r1)
    stw r0, 0x7c(r1)
    bl fn_800C93A0
    lfs f4, 0x98(r1)
    lfs f3, 0x9c(r1)
    stfs f4, 0xb0(r31)
    lfs f2, 0xa0(r1)
    stfs f3, 0xb4(r31)
    lfs f5, 0(r0)
    stfs f2, 0xb8(r31)
    lfs f1, 0x3c(r31)
    lfs f0, 0x38(r31)
    fsubs f3, f3, f1
    lfs f1, 0x40(r31)
    fsubs f0, f4, f0
    fsubs f2, f2, f1
    frsp f1, f3
    stfs f3, 0x3c(r1)
    frsp f4, f0
    frsp f3, f2
    stfs f0, 0x38(r1)
    fmuls f0, f1, f1
    fmuls f1, f4, f4
    stfs f2, 0x40(r1)
    fmuls f2, f3, f3
    fadds f0, f1, f0
    fadds f1, f2, f0
    fcmpu cr0, f1, f5
    beq L_800F4820
    fcmpu cr0, f5, f1
    bne L_800F4814
    lfd f0, 0(r0)
    b L_800F481C
    L_800F4814:
    frsqrte f0, f1
    fmul f0, f1, f0
    L_800F481C:
    frsp f5, f0
    L_800F4820:
    lfs f0, 0(r0)
    addi r3, r1, 0x28
    lwz r4, 0x24(r31)
    fdivs f30, f5, f0
    lwz r0, 0x28(r31)
    stw r4, 0x28(r1)
    stw r0, 0x2c(r1)
    fmr f1, f30
    bl fn_800D27A8
    lfs f2, 0x14(r31)
    lfs f0, 0(r0)
    lfs f1, 0(r0)
    fsubs f2, f2, f0
    lfs f0, 0(r0)
    b L_800F4860
    L_800F485C:
    fadds f2, f2, f1
    L_800F4860:
    fcmpo cr0, f2, f0
    blt L_800F485C
    lfs f0, 0(r0)
    b L_800F4874
    L_800F4870:
    fsubs f2, f2, f0
    L_800F4874:
    fcmpo cr0, f2, f0
    bgt L_800F4870
    stfs f2, 0x14(r31)
    lfs f0, 0(r0)
    lfs f2, 0x20(r31)
    lfs f1, 0(r0)
    fsubs f1, f2, f1
    stfs f1, 0x20(r31)
    lfs f1, 0x20(r31)
    fcmpo cr0, f1, f0
    bge L_800F4D78
    lfs f29, 0(r0)
    lfs f28, 0(r0)
    bl fn_801F9500
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xbc(r1)
    fsubs f2, f29, f28
    lfd f4, 0(r0)
    li r3, 0x0
    stw r0, 0xb8(r1)
    lfs f1, 0(r0)
    lfd f3, 0xb8(r1)
    lfs f0, 0x20(r31)
    fsubs f3, f3, f4
    fmuls f2, f2, f3
    fdivs f1, f2, f1
    fadds f1, f28, f1
    fadds f0, f0, f1
    stfs f0, 0x20(r31)
    stw r3, 0x30(r1)
    b L_800F48F8
    b L_800F48FC
    L_800F48F8:
    li r0, -0x1
    L_800F48FC:
    lis r3, lbl_802156DC@ha
    stw r0, 0x34(r1)
    addi r6, r3, lbl_802156DC@l
    lfs f1, 0(r0)
    lwz r7, 0x0(r6)
    addi r3, r1, 0x20
    lwz r5, 0x4(r6)
    addi r4, r1, 0x30
    lwz r0, 0x8(r6)
    li r6, 0x2a0
    stw r7, 0x8c(r1)
    li r7, 0x0
    li r8, 0x0
    li r9, 0x0
    stw r5, 0x90(r1)
    li r10, 0x1
    stw r0, 0x94(r1)
    lwz r5, 0x4(r31)
    bl fn_800D335C
    lwz r3, 0x30(r1)
    li r4, 0x0
    cmplwi r3, 0x0
    beq L_800F496C
    lwz r3, 0x0(r3)
    lwz r0, 0x34(r1)
    cmplw r3, r0
    bne L_800F496C
    li r4, 0x1
    L_800F496C:
    clrlwi. r0, r4, 24
    beq L_800F4D78
    lwz r4, 0(r0)
    lis r3, 0x4330
    lwz r5, 0(r0)
    neg r0, r4
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0xbc(r1)
    lfd f1, 0(r0)
    stw r3, 0xb8(r1)
    lfd f0, 0xb8(r1)
    stw r0, 0xb4(r1)
    fsubs f29, f0, f1
    stw r3, 0xb0(r1)
    lfd f0, 0xb0(r1)
    stw r5, 0xc(r1)
    fsubs f28, f0, f1
    bl fn_801F9500
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0xac(r1)
    fsubs f0, f29, f28
    lbz r0, 0(r0)
    stw r4, 0xa8(r1)
    lfd f2, 0(r0)
    lfd f1, 0xa8(r1)
    lfs f3, 0(r0)
    fsubs f1, f1, f2
    stw r0, 0xc4(r1)
    lfd f2, 0(r0)
    stw r4, 0xc0(r1)
    fmuls f4, f0, f1
    lfs f0, 0(r0)
    lfd f1, 0xc0(r1)
    fdivs f3, f4, f3
    fadds f3, f28, f3
    fsubs f1, f1, f2
    fadds f1, f1, f3
    fcmpo cr0, f1, f0
    bge L_800F4A14
    b L_800F4A28
    L_800F4A14:
    lfs f0, 0(r0)
    fcmpo cr0, f1, f0
    ble L_800F4A24
    b L_800F4A28
    L_800F4A24:
    fmr f0, f1
    L_800F4A28:
    lwz r4, 0(r0)
    lis r3, 0x4330
    fctiwz f0, f0
    stw r3, 0xd0(r1)
    neg r0, r4
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0xd4(r1)
    stfd f0, 0xc8(r1)
    lfd f1, 0(r0)
    lfd f0, 0xd0(r1)
    lwz r4, 0xcc(r1)
    stw r0, 0xdc(r1)
    fsubs f29, f0, f1
    stw r3, 0xd8(r1)
    lfd f0, 0xd8(r1)
    stb r4, 0xc(r1)
    fsubs f28, f0, f1
    bl fn_801F9500
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0xe4(r1)
    li r3, 0
    lbz r0, 0x1(r3)
    fsubs f0, f29, f28
    stw r4, 0xe0(r1)
    lfd f2, 0(r0)
    lfd f1, 0xe0(r1)
    lfs f3, 0(r0)
    fsubs f1, f1, f2
    stw r0, 0xec(r1)
    lfd f2, 0(r0)
    stw r4, 0xe8(r1)
    fmuls f4, f0, f1
    lfs f0, 0(r0)
    lfd f1, 0xe8(r1)
    fdivs f3, f4, f3
    fadds f3, f28, f3
    fsubs f1, f1, f2
    fadds f1, f1, f3
    fcmpo cr0, f1, f0
    bge L_800F4AD4
    b L_800F4AE8
    L_800F4AD4:
    lfs f0, 0(r0)
    fcmpo cr0, f1, f0
    ble L_800F4AE4
    b L_800F4AE8
    L_800F4AE4:
    fmr f0, f1
    L_800F4AE8:
    lwz r4, 0(r0)
    lis r3, 0x4330
    fctiwz f0, f0
    stw r3, 0xf8(r1)
    neg r0, r4
    xoris r4, r4, 0x8000
    xoris r0, r0, 0x8000
    stw r4, 0xfc(r1)
    stfd f0, 0xf0(r1)
    lfd f1, 0(r0)
    lfd f0, 0xf8(r1)
    lwz r4, 0xf4(r1)
    stw r0, 0x104(r1)
    fsubs f29, f0, f1
    stw r3, 0x100(r1)
    lfd f0, 0x100(r1)
    stb r4, 0xd(r1)
    fsubs f28, f0, f1
    bl fn_801F9500
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x10c(r1)
    li r3, 0
    lbz r0, 0x2(r3)
    fsubs f0, f29, f28
    stw r4, 0x108(r1)
    lfd f2, 0(r0)
    lfd f1, 0x108(r1)
    lfs f3, 0(r0)
    fsubs f1, f1, f2
    stw r0, 0x114(r1)
    lfd f2, 0(r0)
    stw r4, 0x110(r1)
    fmuls f4, f0, f1
    lfs f0, 0(r0)
    lfd f1, 0x110(r1)
    fdivs f3, f4, f3
    fadds f3, f28, f3
    fsubs f1, f1, f2
    fadds f1, f1, f3
    fcmpo cr0, f1, f0
    bge L_800F4B94
    b L_800F4BA8
    L_800F4B94:
    lfs f0, 0(r0)
    fcmpo cr0, f1, f0
    ble L_800F4BA4
    b L_800F4BA8
    L_800F4BA4:
    fmr f0, f1
    L_800F4BA8:
    fctiwz f0, f0
    lfs f28, 0(r0)
    lfs f31, 0(r0)
    stfd f0, 0x118(r1)
    lwz r0, 0x11c(r1)
    stb r0, 0xe(r1)
    bl fn_801F9500
    lis r4, 0x4330
    xoris r0, r3, 0x8000
    stw r0, 0x124(r1)
    fsubs f1, f28, f31
    lfd f11, 0(r0)
    stw r4, 0x120(r1)
    lfs f0, 0(r0)
    lfd f2, 0x120(r1)
    lfs f8, 0(r0)
    fsubs f2, f2, f11
    lfs f9, 0(r0)
    lfs f7, 0(r0)
    lfs f6, 0(r0)
    fmuls f1, f1, f2
    stw r4, 0x130(r1)
    lfs f5, 0(r0)
    lfs f4, 0(r0)
    fdivs f10, f1, f0
    lfs f1, 0(r0)
    lfs f2, 0(r0)
    lfs f3, 0(r0)
    lfs f0, 0(r0)
    fadds f31, f31, f10
    fsubs f8, f31, f8
    fmadds f7, f9, f8, f7
    fmadds f4, f5, f8, f4
    fmadds f1, f1, f8, f2
    fmuls f5, f7, f6
    fmuls f29, f4, f3
    fmuls f28, f1, f0
    fctiwz f0, f5
    stfd f0, 0x128(r1)
    lwz r0, 0x12c(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x134(r1)
    lfd f0, 0x130(r1)
    fsubs f0, f0, f11
    fcmpo cr0, f0, f2
    bge L_800F4C64
    b L_800F4C74
    L_800F4C64:
    stw r0, 0x13c(r1)
    stw r4, 0x138(r1)
    lfd f0, 0x138(r1)
    fsubs f2, f0, f11
    L_800F4C74:
    fctiwz f0, f2
    lwz r4, 0x30(r1)
    lwz r0, 0x34(r1)
    addi r3, r1, 0x18
    stw r4, 0x18(r1)
    li r4, 0x1
    stfd f0, 0x140(r1)
    lfs f1, 0(r0)
    stw r0, 0x1c(r1)
    lwz r29, 0x144(r1)
    lfs f2, 0(r0)
    bl fn_800D32DC
    lwz r7, 0xc(r1)
    addi r3, r1, 0x10
    lwz r6, 0x30(r1)
    addi r4, r1, 0x8
    lwz r0, 0x34(r1)
    li r5, -0x1
    stw r7, 0x8(r1)
    stw r6, 0x10(r1)
    stw r0, 0x14(r1)
    bl fn_800D1834
    lwz r5, 0x30(r1)
    li r4, 0x0
    cmplwi r5, 0x0
    beq L_800F4CF0
    lwz r3, 0x0(r5)
    lwz r0, 0x34(r1)
    cmplw r3, r0
    bne L_800F4CF0
    li r4, 0x1
    L_800F4CF0:
    clrlwi. r0, r4, 24
    beq L_800F4CFC
    b L_800F4D00
    L_800F4CFC:
    li r5, 0x0
    L_800F4D00:
    lwz r28, 0x1d8(r5)
    addi r5, r1, 0x8c
    addi r6, r31, 0xbc
    li r4, 0x3
    mr r3, r28
    bl fn_800EF924
    lfs f26, 0(r0)
    lfs f27, 0(r0)
    bl fn_801F9500
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0x14c(r1)
    fsubs f1, f26, f27
    lfd f4, 0(r0)
    fmuls f2, f31, f30
    stw r0, 0x148(r1)
    mr r3, r28
    lfs f0, 0(r0)
    lfd f3, 0x148(r1)
    lwz r4, 0(r0)
    fsubs f3, f3, f4
    fmuls f1, f1, f3
    fdivs f0, f1, f0
    fadds f1, f27, f0
    bl fn_800EFBD0
    fmr f2, f28
    mr r3, r28
    fmuls f1, f29, f30
    mr r4, r29
    bl fn_800EF830
    L_800F4D78:
    psq_l f31, 0x1b8(r1), 0, 0
    lfd f31, 0x1b0(r1)
    psq_l f30, 0x1a8(r1), 0, 0
    lfd f30, 0x1a0(r1)
    psq_l f29, 0x198(r1), 0, 0
    lfd f29, 0x190(r1)
    psq_l f28, 0x188(r1), 0, 0
    lfd f28, 0x180(r1)
    psq_l f27, 0x178(r1), 0, 0
    lfd f27, 0x170(r1)
    psq_l f26, 0x168(r1), 0, 0
    lfd f26, 0x160(r1)
    lwz r31, 0x15c(r1)
    lwz r30, 0x158(r1)
    lwz r29, 0x154(r1)
    lwz r0, 0x1c4(r1)
    lwz r28, 0x150(r1)
    mtlr r0
    addi r1, r1, 0x1c0
    blr
}
