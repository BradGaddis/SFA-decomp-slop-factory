#include "types.h"

void fn_800131C4(void);
void fn_80013454(void);
void fn_8005FE44(void);
extern u8 lbl_802B86A8[];
extern u8 lbl_80385DA4[];
extern u8 lbl_80387DA4[];
extern u8 lbl_80387DA8[];
extern u8 lbl_80387DC0[];
extern u8 lbl_80387DC8[];
extern u8 lbl_80387DD0[];
extern u8 lbl_80387DD4[];
asm void fn_8005FE44(void) {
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
    stfd f25, 0x150(r1)
    psq_st f25, 0x158(r1), 0, 0
    stfd f24, 0x140(r1)
    psq_st f24, 0x148(r1), 0, 0
    stfd f23, 0x130(r1)
    psq_st f23, 0x138(r1), 0, 0
    stfd f22, 0x120(r1)
    psq_st f22, 0x128(r1), 0, 0
    stfd f21, 0x110(r1)
    psq_st f21, 0x118(r1), 0, 0
    stfd f20, 0x100(r1)
    psq_st f20, 0x108(r1), 0, 0
    stfd f19, 0xf0(r1)
    psq_st f19, 0xf8(r1), 0, 0
    stfd f18, 0xe0(r1)
    psq_st f18, 0xe8(r1), 0, 0
    stfd f17, 0xd0(r1)
    psq_st f17, 0xd8(r1), 0, 0
    stfd f16, 0xc0(r1)
    psq_st f16, 0xc8(r1), 0, 0
    stfd f15, 0xb0(r1)
    psq_st f15, 0xb8(r1), 0, 0
    stfd f14, 0xa0(r1)
    psq_st f14, 0xa8(r1), 0, 0
    stmw r14, 0x58(r1)
    mr r22, r3
    li r0, -0x1
    lfs f5, 0x3c(r3)
    lis r3, lbl_802B86A8@ha
    stw r0, 0x0(r5)
    fmr f16, f1
    lfs f4, 0x40(r22)
    mr r24, r5
    lfs f3, 0x44(r22)
    addi r5, r3, lbl_802B86A8@l
    stfs f5, 0x38(r1)
    addi r3, r1, 0x38
    mr r23, r4
    lwz r31, 0x4c(r22)
    mr r4, r3
    stfs f4, 0x3c(r1)
    addi r15, r1, 0x3c
    lwz r30, 0x58(r22)
    addi r17, r1, 0x40
    stfs f3, 0x40(r1)
    lfs f14, 0x48(r22)
    bl fn_80013454
    lfs f5, 0x0(r23)
    fmuls f1, f14, f14
    lfs f3, 0x38(r1)
    addi r16, r1, 0x34
    lfs f4, 0x8(r23)
    fsubs f6, f5, f3
    lfs f3, 0x40(r1)
    fsubs f5, f4, f3
    fmuls f4, f6, f6
    stfs f6, 0x2c(r1)
    fmuls f3, f5, f5
    stfs f5, 0x34(r1)
    fadds f3, f4, f3
    fcmpo cr0, f3, f1
    bgt L_8005FFA0
    lfs f4, 0x3c(r1)
    lfs f3, 0x4(r23)
    fsubs f1, f4, f14
    fcmpo cr0, f3, f1
    cror eq, lt, eq
    beq L_8005FFA0
    fadds f1, f4, f14
    fcmpo cr0, f16, f1
    cror eq, gt, eq
    bne L_8005FFA8
L_8005FFA0:
    fmr f1, f16
    b L_800604D4
L_8005FFA8:
    lfs f3, 0x0(r22)
    lfs f1, 0x4(r22)
    fmuls f4, f3, f3
    lfs f5, 0x8(r22)
    fmuls f3, f1, f1
    lfs f6, lbl_80387DD0@l(r0)
    fmuls f5, f5, f5
    lfs f1, lbl_80387DA4@l(r0)
    fadds f3, f4, f3
    fadds f3, f5, f3
    fmuls f17, f6, f3
    fcmpu cr0, f1, f17
    bne L_8005FFE4
    lfd f1, lbl_80387DA8@l(r0)
    b L_8005FFEC
L_8005FFE4:
    frsqrte f1, f17
    fmul f1, f17, f1
L_8005FFEC:
    lha r0, 0x18(r22)
    lis r3, lbl_802B86A8@ha
    lha r4, 0x1c(r22)
    frsp f18, f1
    stw r0, 0x54(r1)
    addi r19, r3, lbl_802B86A8@l
    lha r0, 0x1a(r22)
    subi r29, r4, 0x1
    lfs f19, 0x0(r22)
    lfs f20, lbl_80387DD4@l(r0)
    lis r14, 0x4330
    lfd f21, lbl_80387DC0@l(r0)
    lfs f22, 0x24(r22)
    lfs f23, 0x4(r22)
    lfs f24, 0x28(r22)
    lfs f15, 0x8(r22)
    lfs f14, 0x2c(r22)
    lfs f27, 0x0(r23)
    lfs f28, 0x8(r23)
    stw r0, 0x50(r1)
    b L_800604C8
L_80060040:
    xoris r0, r29, 0x8000
    lwz r3, 0x50(r1)
    stw r14, 0x48(r1)
    subi r28, r3, 0x1
    stw r0, 0x4c(r1)
    lfd f1, 0x48(r1)
    fsubs f1, f1, f21
    fadds f1, f20, f1
    fmadds f26, f15, f1, f14
    b L_800604BC
L_80060068:
    xoris r0, r28, 0x8000
    lwz r3, 0x54(r1)
    stw r14, 0x48(r1)
    subi r27, r3, 0x1
    stw r0, 0x4c(r1)
    lfd f1, 0x48(r1)
    fsubs f1, f1, f21
    fadds f1, f20, f1
    fmadds f25, f23, f1, f24
    b L_800604B0
L_80060090:
    xoris r0, r27, 0x8000
    addi r3, r1, 0x38
    stw r0, 0x4c(r1)
    mr r4, r3
    mr r5, r19
    stw r14, 0x48(r1)
    lfd f1, 0x48(r1)
    stfs f25, 0x0(r15)
    fsubs f1, f1, f21
    stfs f26, 0x0(r17)
    fadds f1, f20, f1
    fmadds f1, f19, f1, f22
    stfs f1, 0x38(r1)
    bl fn_80013454
    lfs f3, 0x38(r1)
    lfs f1, 0x0(r17)
    fsubs f5, f27, f3
    fsubs f4, f28, f1
    fmuls f3, f5, f5
    stfs f5, 0x2c(r1)
    fmuls f1, f4, f4
    stfs f4, 0x0(r16)
    fadds f1, f3, f1
    fcmpo cr0, f1, f17
    cror eq, lt, eq
    bne L_800604AC
    lfs f4, 0x0(r15)
    lfs f3, 0x4(r23)
    fsubs f1, f4, f18
    fcmpo cr0, f3, f1
    cror eq, gt, eq
    bne L_800604AC
    fadds f1, f4, f18
    fcmpo cr0, f16, f1
    cror eq, lt, eq
    bne L_800604AC
    lha r0, 0x1c(r22)
    lis r3, lbl_802B86A8@ha
    lha r4, 0x18(r22)
    addi r21, r3, lbl_802B86A8@l
    mullw r0, r28, r0
    lwz r3, 0x54(r22)
    lwz r20, 0x50(r22)
    lfs f29, 0x0(r23)
    lfs f30, 0x8(r23)
    lfs f31, lbl_80387DA4@l(r0)
    add r0, r29, r0
    mullw r0, r4, r0
    add r0, r27, r0
    slwi r0, r0, 2
    add r3, r3, r0
    lwz r26, 0x0(r3)
    lwz r25, 0x4(r3)
    b L_800604A4
L_80060168:
    lha r0, 0x0(r26)
    addi r3, r1, 0x38
    mr r4, r3
    mr r5, r21
    slwi r0, r0, 4
    add r18, r20, r0
    lha r0, 0xa(r18)
    mulli r7, r0, 0xc
    lfsx f1, r31, r7
    addi r6, r7, 0x4
    addi r0, r7, 0x8
    stfs f1, 0x38(r1)
    lfsx f1, r31, r6
    stfs f1, 0x0(r15)
    lfsx f1, r31, r0
    stfs f1, 0x0(r17)
    bl fn_80013454
    lfs f3, 0x38(r1)
    lfs f1, 0x0(r17)
    fsubs f3, f3, f29
    fsubs f1, f1, f30
    stfs f3, 0x2c(r1)
    stfs f1, 0x0(r16)
    psq_l f5, 0x9(r18), 0, 2
    fcmpo cr0, f5, f31
    cror eq, lt, eq
    beq L_800601F0
    fmuls f4, f3, f3
    fmuls f3, f1, f1
    fmuls f1, f5, f5
    fadds f3, f4, f3
    fcmpo cr0, f3, f1
    cror eq, lt, eq
    bne L_800604A0
L_800601F0:
    lfs f4, 0x0(r15)
    lfs f3, 0x4(r23)
    fsubs f1, f4, f5
    fcmpo cr0, f3, f1
    cror eq, gt, eq
    bne L_800604A0
    fadds f1, f4, f5
    fcmpo cr0, f16, f1
    cror eq, lt, eq
    bne L_800604A0
    lha r0, 0xc(r18)
    lis r4, lbl_802B86A8@ha
    addi r3, r1, 0x2c
    mulli r7, r0, 0xc
    addi r5, r4, lbl_802B86A8@l
    mr r4, r3
    lfsx f1, r31, r7
    addi r6, r7, 0x4
    addi r0, r7, 0x8
    stfs f1, 0x2c(r1)
    lfsx f1, r31, r6
    stfs f1, 0x30(r1)
    lfsx f1, r31, r0
    stfs f1, 0x0(r16)
    bl fn_80013454
    lfs f7, 0x38(r1)
    lfs f3, 0x2c(r1)
    lfs f8, 0x0(r17)
    lfs f1, 0x8(r23)
    fsubs f4, f3, f7
    lfs f6, 0x0(r16)
    fsubs f3, f1, f8
    lfs f5, 0x0(r23)
    fsubs f6, f6, f8
    lfs f1, lbl_80387DA4@l(r0)
    fsubs f5, f5, f7
    fmuls f3, f4, f3
    fmsubs f3, f6, f5, f3
    fcmpo cr0, f3, f1
    cror eq, gt, eq
    bne L_800604A0
    lha r0, 0xe(r18)
    lis r4, lbl_802B86A8@ha
    addi r3, r1, 0x20
    mulli r7, r0, 0xc
    addi r5, r4, lbl_802B86A8@l
    mr r4, r3
    lfsx f1, r31, r7
    addi r6, r7, 0x4
    addi r0, r7, 0x8
    stfs f1, 0x20(r1)
    lfsx f1, r31, r6
    stfs f1, 0x24(r1)
    lfsx f1, r31, r0
    stfs f1, 0x28(r1)
    bl fn_80013454
    lfs f9, 0x2c(r1)
    lfs f5, 0x20(r1)
    lfs f1, 0x0(r16)
    lfs f4, 0x8(r23)
    fsubs f8, f5, f9
    lfs f3, 0x28(r1)
    fsubs f7, f4, f1
    lfs f6, 0x0(r23)
    fsubs f10, f3, f1
    lfs f1, lbl_80387DA4@l(r0)
    fsubs f9, f6, f9
    fmuls f7, f8, f7
    fmsubs f7, f10, f9, f7
    fcmpo cr0, f7, f1
    cror eq, gt, eq
    bne L_800604A0
    lfs f7, 0x38(r1)
    fsubs f4, f4, f3
    lfs f8, 0x0(r17)
    fsubs f6, f6, f5
    fsubs f5, f7, f5
    fsubs f7, f8, f3
    fmuls f3, f5, f4
    fmsubs f3, f7, f6, f3
    fcmpo cr0, f3, f1
    cror eq, gt, eq
    bne L_800604A0
    lha r0, 0xa(r18)
    lha r3, 0x0(r18)
    mulli r0, r0, 0xc
    cmpwi r3, 0x0
    add r18, r31, r0
    ble L_80060374
    subi r0, r3, 0x1
    mulli r0, r0, 0x6
    add r3, r30, r0
    psq_l f0, 0x0(r3), 0, 6
    psq_l f2, 0x4(r3), 0, 6
    psq_st f0, 0x14(r1), 0, 0
    stfs f2, 0x1c(r1)
    b L_80060398
L_80060374:
    addi r0, r3, 0x1
    mulli r0, r0, 0x6
    subf r3, r0, r30
    psq_l f0, 0x0(r3), 0, 6
    psq_l f2, 0x4(r3), 0, 6
    ps_neg f0, f0
    fneg f2, f2
    psq_st f0, 0x14(r1), 0, 0
    stfs f2, 0x1c(r1)
L_80060398:
    lha r0, lbl_80385DA4@l(r0)
    cmpwi r0, 0x0
    beq L_800603B8
    lis r4, lbl_802B86A8@ha
    addi r3, r1, 0x14
    addi r5, r4, lbl_802B86A8@l
    mr r4, r3
    bl fn_800131C4
L_800603B8:
    lfs f3, 0x18(r1)
    lfd f1, lbl_80387DC8@l(r0)
    fabs f3, f3
    fcmpo cr0, f3, f1
    bge L_8006040C
    lfs f1, 0x0(r18)
    lha r0, lbl_80385DA4@l(r0)
    stfs f1, 0x8(r1)
    cmpwi r0, 0x0
    lfs f1, 0x4(r18)
    stfs f1, 0xc(r1)
    lfs f1, 0x8(r18)
    stfs f1, 0x10(r1)
    beq L_80060404
    lis r4, lbl_802B86A8@ha
    addi r3, r1, 0x8
    addi r5, r4, lbl_802B86A8@l
    mr r4, r3
    bl fn_80013454
L_80060404:
    lfs f3, 0xc(r1)
    b L_80060480
L_8006040C:
    lfs f1, 0x0(r18)
    lha r0, lbl_80385DA4@l(r0)
    stfs f1, 0x8(r1)
    cmpwi r0, 0x0
    lfs f1, 0x4(r18)
    stfs f1, 0xc(r1)
    lfs f1, 0x8(r18)
    stfs f1, 0x10(r1)
    beq L_80060444
    lis r4, lbl_802B86A8@ha
    addi r3, r1, 0x8
    addi r5, r4, lbl_802B86A8@l
    mr r4, r3
    bl fn_80013454
L_80060444:
    lfs f3, 0x18(r1)
    lfs f1, 0x14(r1)
    fres f9, f3
    lfs f8, 0x1c(r1)
    lfs f4, 0x8(r1)
    lfs f3, 0x0(r23)
    lfs f7, 0x10(r1)
    lfs f6, 0x8(r23)
    fmuls f5, f1, f9
    lfs f1, 0xc(r1)
    fsubs f3, f4, f3
    fmuls f8, f8, f9
    fsubs f4, f7, f6
    fmadds f1, f5, f3, f1
    fmadds f3, f8, f4, f1
L_80060480:
    fcmpo cr0, f3, f16
    ble L_800604A0
    lfs f1, 0x4(r23)
    fcmpo cr0, f3, f1
    bge L_800604A0
    lha r0, 0x0(r26)
    fmr f16, f3
    stw r0, 0x0(r24)
L_800604A0:
    addi r26, r26, 0x2
L_800604A4:
    cmplw r26, r25
    bne L_80060168
L_800604AC:
    subi r27, r27, 0x1
L_800604B0:
    cmpwi r27, 0x0
    bge L_80060090
    subi r28, r28, 0x1
L_800604BC:
    cmpwi r28, 0x0
    bge L_80060068
    subi r29, r29, 0x1
L_800604C8:
    cmpwi r29, 0x0
    bge L_80060040
    fmr f1, f16
L_800604D4:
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
    psq_l f25, 0x158(r1), 0, 0
    lfd f25, 0x150(r1)
    psq_l f24, 0x148(r1), 0, 0
    lfd f24, 0x140(r1)
    psq_l f23, 0x138(r1), 0, 0
    lfd f23, 0x130(r1)
    psq_l f22, 0x128(r1), 0, 0
    lfd f22, 0x120(r1)
    psq_l f21, 0x118(r1), 0, 0
    lfd f21, 0x110(r1)
    psq_l f20, 0x108(r1), 0, 0
    lfd f20, 0x100(r1)
    psq_l f19, 0xf8(r1), 0, 0
    lfd f19, 0xf0(r1)
    psq_l f18, 0xe8(r1), 0, 0
    lfd f18, 0xe0(r1)
    psq_l f17, 0xd8(r1), 0, 0
    lfd f17, 0xd0(r1)
    psq_l f16, 0xc8(r1), 0, 0
    lfd f16, 0xc0(r1)
    psq_l f15, 0xb8(r1), 0, 0
    lfd f15, 0xb0(r1)
    psq_l f14, 0xa8(r1), 0, 0
    lfd f14, 0xa0(r1)
    lmw r14, 0x58(r1)
    lwz r0, 0x1c4(r1)
    mtlr r0
    addi r1, r1, 0x1c0
    blr
}
