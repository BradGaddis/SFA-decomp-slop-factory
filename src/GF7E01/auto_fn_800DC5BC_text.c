#include "types.h"

extern u8 fn_800DC5B8[];
extern u8 lbl_80212980[];
extern u8 lbl_802FA0B0[];
extern u8 lbl_802FA270[];
extern u8 lbl_802FA2B0[];
extern void fn_800139B8(void);
extern void fn_800D6B68(void);
extern void fn_800D6CA0(void);
extern void fn_800D9760(void);
extern void fn_800DC318(void);
extern void fn_8018898C(void);
extern void fn_801EF254(void);

asm void fn_800DC5BC(void) {
    nofralloc
    stwu r1, -0x900(r1)
    mflr r0
    stw r0, 0x904(r1)
    stfd f31, 0x8f0(r1)
    psq_st f31, -0x708(r1), 0, 0
    stfd f30, 0x8e0(r1)
    psq_st f30, -0x718(r1), 0, 0
    stfd f29, 0x8d0(r1)
    psq_st f29, -0x728(r1), 0, 0
    stfd f28, 0x8c0(r1)
    psq_st f28, -0x738(r1), 0, 0
    stfd f27, 0x8b0(r1)
    psq_st f27, -0x748(r1), 0, 0
    stfd f26, 0x8a0(r1)
    psq_st f26, -0x758(r1), 0, 0
    stfd f25, 0x890(r1)
    psq_st f25, -0x768(r1), 0, 0
    stfd f24, 0x880(r1)
    psq_st f24, -0x778(r1), 0, 0
    stfd f23, 0x870(r1)
    psq_st f23, -0x788(r1), 0, 0
    stfd f22, 0x860(r1)
    psq_st f22, -0x798(r1), 0, 0
    stfd f21, 0x850(r1)
    psq_st f21, -0x7a8(r1), 0, 0
    stfd f20, 0x840(r1)
    psq_st f20, -0x7b8(r1), 0, 0
    stfd f19, 0x830(r1)
    psq_st f19, -0x7c8(r1), 0, 0
    stmw r25, 0x814(r1)
    lwz r4, 0(r0)
    mr r31, r3
    lfs f31, 0(r0)
    lfs f0, 0x68(r4)
    fcmpo cr0, f0, f31
    mfcr r0
    extrwi. r0, r0, 1, 1
    bne L_800DC658
    b L_800DC674
    L_800DC658:
    lfs f1, 0x0(r31)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_800DC670
    lfs f31, 0(r0)
    b L_800DC674
    L_800DC670:
    fdivs f31, f1, f0
    L_800DC674:
    lbz r0, 0x70(r4)
    cmplwi r0, 0x0
    bne L_800DC688
    li r30, 0x2
    b L_800DC6C0
    L_800DC688:
    lbz r0, 0x4(r31)
    rlwinm. r0, r0, 0, 29, 29
    beq L_800DC6AC
    lwz r3, 0(r0)
    lbz r3, 0x55(r3)
    addi r0, r3, 0x9
    lbzx r3, r31, r0
    addi r30, r3, 0x2
    b L_800DC6C0
    L_800DC6AC:
    lwz r3, 0(r0)
    lbz r3, 0x55(r3)
    addi r0, r3, 0x9
    lbzx r3, r31, r0
    addi r30, r3, 0x1
    L_800DC6C0:
    cmpwi r30, 0x1
    ble L_800DD610
    lbz r7, 0x72(r4)
    li r0, 0x3
    lis r4, fn_800DC5B8@ha
    addi r3, r1, 0x55c
    subfc r0, r7, r0
    li r5, 0x0
    subfe r0, r0, r0
    addi r4, r4, fn_800DC5B8@l
    andc r29, r7, r0
    li r6, 0xc
    li r7, 0x35
    bl fn_801EF254
    cmpwi r29, 0x0
    bne L_800DC864
    addi r28, r1, 0x55c
    lis r3, lbl_802FA2B0@ha
    mr r27, r28
    li r25, 0x0
    addi r26, r3, lbl_802FA2B0@l
    b L_800DC7A8
    L_800DC718:
    mr r4, r31
    mr r5, r25
    addi r3, r1, 0xd8
    bl fn_800DC318
    lfs f3, 0xdc(r1)
    addi r25, r25, 0x1
    lfs f0, 0x10(r26)
    lfs f2, 0x14(r26)
    fmuls f0, f3, f0
    lfs f6, 0xd8(r1)
    lfs f1, 0x0(r26)
    fmuls f4, f3, f2
    lfs f2, 0x18(r26)
    lfs f5, 0x4(r26)
    fmadds f0, f6, f1, f0
    lfs f7, 0xe0(r1)
    lfs f1, 0x20(r26)
    fmuls f2, f3, f2
    lfs f3, 0x8(r26)
    fmadds f4, f6, f5, f4
    lfs f5, 0x24(r26)
    fmadds f0, f7, f1, f0
    lfs f1, 0x30(r26)
    fmadds f2, f6, f3, f2
    fmadds f4, f7, f5, f4
    lfs f3, 0x28(r26)
    fadds f0, f1, f0
    fmadds f1, f7, f3, f2
    lfs f5, 0x34(r26)
    lfs f2, 0x38(r26)
    stfs f0, 0x0(r27)
    fadds f3, f5, f4
    fadds f0, f2, f1
    stfs f3, 0x4(r27)
    stfs f0, 0x8(r27)
    addi r27, r27, 0xc
    L_800DC7A8:
    cmpw r25, r30
    blt L_800DC718
    lwz r3, 0(r0)
    lhz r0, 0xa(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq L_800DC8A8
    lis r3, lbl_802FA270@ha
    addi r4, r1, 0x20c
    addi r3, r3, lbl_802FA270@l
    lfs f5, 0(r0)
    lfs f7, 0x2c(r3)
    lfs f8, 0x24(r3)
    lfs f9, 0x14(r3)
    lfs f10, 0x28(r3)
    lfs f11, 0x38(r3)
    lfs f12, 0x20(r3)
    lfs f13, 0x0(r3)
    mtctr r30
    cmpwi r30, 0x0
    ble L_800DC8A8
    L_800DC7F8:
    lfs f3, 0x8(r28)
    lfs f0, 0x8(r28)
    fmuls f6, f7, f3
    stfs f0, 0x0(r4)
    fcmpu cr0, f6, f5
    beq L_800DC848
    fmuls f1, f12, f3
    lfs f2, 0x0(r28)
    fmadds f0, f10, f3, f11
    lfs f4, 0x4(r28)
    fmuls f3, f8, f3
    fmadds f1, f13, f2, f1
    fdivs f0, f0, f6
    fmadds f3, f9, f4, f3
    fdivs f2, f1, f6
    fdivs f1, f3, f6
    stfs f2, 0x0(r28)
    stfs f1, 0x4(r28)
    stfs f0, 0x8(r28)
    b L_800DC854
    L_800DC848:
    stfs f5, 0x0(r28)
    stfs f5, 0x4(r28)
    stfs f5, 0x8(r28)
    L_800DC854:
    addi r28, r28, 0xc
    addi r4, r4, 0x4
    bdnz L_800DC7F8
    b L_800DC8A8
    L_800DC864:
    addi r26, r1, 0x55c
    li r25, 0x0
    b L_800DC8A0
    L_800DC870:
    mr r4, r31
    mr r5, r25
    addi r3, r1, 0xcc
    bl fn_800DC318
    lfs f0, 0xcc(r1)
    addi r25, r25, 0x1
    lfs f1, 0xd0(r1)
    stfs f0, 0x0(r26)
    lfs f0, 0xd4(r1)
    stfs f1, 0x4(r26)
    stfs f0, 0x8(r26)
    addi r26, r26, 0xc
    L_800DC8A0:
    cmpw r25, r30
    blt L_800DC870
    L_800DC8A8:
    mulli r0, r30, 0xc
    addi r5, r1, 0x550
    addi r4, r1, 0x55c
    lwz r3, 0(r0)
    addi r7, r1, 0x554
    lfsx f0, r5, r0
    addi r6, r1, 0x560
    addi r5, r1, 0x558
    stfsx f0, r4, r0
    addi r4, r1, 0x564
    lfsx f0, r7, r0
    stfsx f0, r6, r0
    lfsx f0, r5, r0
    stfsx f0, r4, r0
    lwz r8, 0x64(r3)
    lbz r7, 0x34(r8)
    cmplwi r7, 0x1
    ble L_800DC9B0
    lbz r4, 0x84(r3)
    lis r5, 0x4330
    lbz r0, 0x6(r31)
    stw r4, 0x7e4(r1)
    lwz r6, 0(r0)
    stw r5, 0x7e0(r1)
    lbz r4, 0x1aa(r6)
    lfd f4, 0(r0)
    lfd f0, 0x7e0(r1)
    stw r0, 0x7ec(r1)
    fsubs f1, f0, f4
    lfs f2, 0x0(r31)
    stw r5, 0x7e8(r1)
    lfs f6, 0x24(r8)
    lfd f0, 0x7e8(r1)
    stw r4, 0x7dc(r1)
    fmr f8, f6
    fsubs f0, f0, f4
    lbz r6, 0x35(r8)
    stw r5, 0x7d8(r1)
    lfs f5, 0x20(r8)
    fmadds f0, f2, f1, f0
    lfd f3, 0x7d8(r1)
    stw r5, 0x7f8(r1)
    fsubs f1, f3, f4
    lfd f2, 0(r0)
    stw r5, 0x800(r1)
    fadds f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x7f0(r1)
    lwz r4, 0x7f4(r1)
    divw r0, r4, r7
    mullw r0, r0, r7
    subf r5, r0, r4
    divw r0, r5, r6
    mullw r4, r0, r6
    xoris r0, r0, 0x8000
    stw r0, 0x804(r1)
    lfd f0, 0x800(r1)
    subf r0, r4, r5
    xoris r0, r0, 0x8000
    fsubs f0, f0, f2
    stw r0, 0x7fc(r1)
    lfd f1, 0x7f8(r1)
    fmuls f7, f6, f0
    fsubs f0, f1, f2
    fmuls f6, f5, f0
    b L_800DCA3C
    L_800DC9B0:
    lbz r4, 0x31(r8)
    lis r5, 0x4330
    lbz r0, 0x33(r8)
    stw r4, 0x7fc(r1)
    lbz r4, 0x86(r3)
    stw r5, 0x7f8(r1)
    lfd f5, 0(r0)
    lfd f0, 0x7f8(r1)
    stw r0, 0x7ec(r1)
    fsubs f2, f0, f5
    lfs f3, 0x20(r8)
    stw r5, 0x7e8(r1)
    lfs f1, 0x24(r8)
    lfd f0, 0x7e8(r1)
    fmuls f2, f3, f2
    lfs f3, 0(r0)
    fsubs f0, f0, f5
    lbz r0, 0x87(r3)
    fdivs f2, f2, f3
    lfs f7, 0(r0)
    stw r4, 0x804(r1)
    stw r5, 0x800(r1)
    lfd f4, 0x800(r1)
    stw r0, 0x7f4(r1)
    fmuls f0, f1, f0
    stw r5, 0x7f0(r1)
    fsubs f4, f4, f5
    lfd f1, 0x7f0(r1)
    fmr f6, f7
    fdivs f0, f0, f3
    fsubs f1, f1, f5
    fmuls f2, f4, f2
    fmuls f0, f1, f0
    fdivs f5, f2, f3
    fdivs f8, f0, f3
    L_800DCA3C:
    lfs f1, 0(r0)
    frsp f30, f5
    lfs f3, 0x80(r3)
    frsp f29, f8
    lfs f0, 0(r0)
    fmadds f28, f5, f1, f6
    fmadds f27, f8, f1, f7
    fcmpu cr0, f0, f3
    bne L_800DCA68
    lfs f2, 0xac(r3)
    b L_800DCAAC
    L_800DCA68:
    fcmpo cr0, f31, f3
    cror eq, lt, eq
    bne L_800DCA8C
    fdivs f1, f31, f3
    lfs f2, 0xac(r3)
    lfs f0, 0xb0(r3)
    fsubs f0, f0, f2
    fmadds f2, f1, f0, f2
    b L_800DCAAC
    L_800DCA8C:
    lfs f0, 0(r0)
    fsubs f2, f31, f3
    lfs f4, 0xb0(r3)
    fsubs f1, f0, f3
    lfs f0, 0xb4(r3)
    fsubs f0, f0, f4
    fdivs f1, f2, f1
    fmadds f2, f1, f0, f4
    L_800DCAAC:
    lfs f1, 0(r0)
    li r0, 0x0
    lfs f0, 0(r0)
    addi r3, r1, 0x108
    fmuls f1, f1, f2
    sth r0, 0x34(r1)
    addi r4, r1, 0x34
    li r5, 0x4
    sth r0, 0x36(r1)
    li r6, 0x0
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x800(r1)
    lwz r0, 0x804(r1)
    sth r0, 0x38(r1)
    bl fn_800139B8
    lfs f7, 0(r0)
    fmr f1, f31
    lfs f0, 0x114(r1)
    addi r3, r1, 0x84
    lfs f5, 0x118(r1)
    fmuls f4, f7, f0
    lfs f19, 0x108(r1)
    lfs f3, 0(r0)
    fmuls f9, f7, f5
    lfs f10, 0x10c(r1)
    lfs f2, 0(r0)
    lfs f20, 0x11c(r1)
    fmadds f11, f7, f19, f4
    lfs f8, 0(r0)
    fmuls f23, f2, f0
    lfs f0, 0x120(r1)
    fmuls f26, f2, f5
    lfs f6, 0x124(r1)
    fmuls f0, f8, f0
    lfs f5, 0x128(r1)
    fmadds f22, f3, f19, f4
    lfs f13, 0x110(r1)
    fmuls f12, f7, f20
    lfs f4, 0x12c(r1)
    fadds f21, f0, f11
    lfs f11, 0x130(r1)
    fadds f22, f0, f22
    lfs f24, 0x134(r1)
    fmuls f25, f2, f20
    lwz r4, 0(r0)
    fadds f20, f4, f21
    lfs f2, 0x80(r4)
    fadds f31, f4, f22
    addi r4, r4, 0x88
    fmadds f23, f8, f19, f23
    frsp f21, f20
    frsp f22, f31
    stfs f20, 0xb4(r1)
    fadds f0, f0, f23
    fmuls f23, f21, f30
    stfs f31, 0x9c(r1)
    fmuls f22, f22, f30
    fadds f31, f4, f0
    frsp f4, f23
    stfs f23, 0xc0(r1)
    frsp f0, f22
    frsp f23, f31
    stfs f22, 0xa8(r1)
    fmuls f19, f8, f6
    fmadds f21, f7, f10, f9
    stfs f31, 0x90(r1)
    fmadds f9, f3, f10, f9
    fmadds f6, f8, f10, f26
    fadds f10, f19, f21
    fadds f9, f19, f9
    fadds f6, f19, f6
    fadds f10, f11, f10
    fadds f22, f11, f9
    fadds f9, f11, f6
    frsp f11, f10
    stfs f10, 0xb8(r1)
    frsp f10, f22
    frsp f6, f9
    stfs f22, 0xa0(r1)
    fmuls f11, f11, f29
    fmuls f10, f10, f29
    stfs f9, 0x94(r1)
    fmuls f9, f8, f5
    fmadds f7, f7, f13, f12
    stfs f11, 0xc4(r1)
    fmadds f5, f3, f13, f12
    fmadds f3, f8, f13, f25
    stfs f10, 0xac(r1)
    fadds f7, f9, f7
    fadds f5, f9, f5
    fadds f3, f9, f3
    fadds f9, f24, f7
    fadds f7, f24, f5
    fadds f5, f24, f3
    frsp f12, f9
    stfs f9, 0xbc(r1)
    frsp f9, f7
    frsp f11, f11
    stfs f7, 0xa4(r1)
    frsp f7, f10
    frsp f3, f5
    stfs f5, 0x98(r1)
    fmuls f10, f12, f8
    fmuls f5, f9, f8
    fadds f31, f4, f28
    fadds f26, f11, f27
    stfs f10, 0xc8(r1)
    fadds f25, f0, f28
    fadds f24, f7, f27
    stfs f5, 0xb0(r1)
    fmuls f27, f23, f30
    fmuls f28, f6, f29
    fmuls f29, f3, f8
    bl fn_800D9760
    lwz r3, 0(r0)
    lwz r4, 0x84(r1)
    lbz r5, 0x53(r3)
    lwz r3, 0x88(r1)
    lwz r0, 0x8c(r1)
    cmplwi r5, 0x0
    stw r4, 0xfc(r1)
    stw r3, 0x100(r1)
    stw r0, 0x104(r1)
    beq L_800DCCA8
    lfsx f2, r31, r5
    b L_800DCCB0
    L_800DCCA8:
    lwz r3, 0(r0)
    lfs f2, 0xe8(r3)
    L_800DCCB0:
    lfs f1, 0xfc(r1)
    lis r3, fn_800DC5B8@ha
    lfs f0, 0(r0)
    addi r4, r3, fn_800DC5B8@l
    addi r3, r1, 0x2e0
    li r5, 0x0
    fmuls f0, f1, f0
    li r6, 0xc
    li r7, 0x35
    fmuls f30, f0, f2
    bl fn_801EF254
    lfs f1, 0x568(r1)
    addi r27, r1, 0x55c
    lfs f0, 0x55c(r1)
    addi r28, r1, 0x138
    lfs f3, 0x56c(r1)
    addi r26, r1, 0x2e0
    lfs f2, 0x560(r1)
    fsubs f4, f1, f0
    lfs f1, 0x570(r1)
    lis r3, lbl_802FA270@ha
    lfs f0, 0x564(r1)
    fsubs f2, f3, f2
    stfs f4, 0x78(r1)
    fsubs f0, f1, f0
    mr r7, r27
    stfs f2, 0x7c(r1)
    mr r8, r28
    lwz r6, 0x78(r1)
    mr r9, r26
    stfs f0, 0x80(r1)
    addi r10, r1, 0x20c
    lwz r5, 0x7c(r1)
    addi r4, r3, lbl_802FA270@l
    lwz r0, 0x80(r1)
    li r11, 0x0
    stw r6, 0xf0(r1)
    lfs f23, 0(r0)
    stw r5, 0xf4(r1)
    stw r0, 0xf8(r1)
    mtctr r30
    cmpwi r30, 0x0
    ble L_800DD168
    L_800DCD5C:
    lfs f2, 0xc(r7)
    cmpwi r29, 0x2
    lfs f0, 0x0(r7)
    lfs f3, 0x10(r7)
    lfs f1, 0x4(r7)
    fsubs f4, f2, f0
    lfs f0, 0xf0(r1)
    lfs f2, 0x14(r7)
    fsubs f3, f3, f1
    lfs f1, 0x8(r7)
    lfs f5, 0xf4(r1)
    fsubs f1, f2, f1
    lfs f6, 0xf8(r1)
    stfs f4, 0xf0(r1)
    stfs f3, 0xf4(r1)
    stfs f1, 0xf8(r1)
    beq L_800DCF5C
    bge L_800DCDB0
    cmpwi r29, 0x0
    bge L_800DCDBC
    b L_800DD150
    L_800DCDB0:
    cmpwi r29, 0x4
    bge L_800DD150
    b L_800DD058
    L_800DCDBC:
    cmpwi r11, 0x0
    beq L_800DCDF0
    fmuls f1, f5, f5
    lfs f2, 0(r0)
    fmadds f3, f0, f0, f1
    fcmpu cr0, f2, f3
    bne L_800DCDE0
    lfd f1, 0(r0)
    b L_800DCDE8
    L_800DCDE0:
    frsqrte f1, f3
    fmul f1, f3, f1
    L_800DCDE8:
    fadd f23, f23, f1
    frsp f23, f23
    L_800DCDF0:
    lfs f2, 0xf4(r1)
    lfs f1, 0xf0(r1)
    fadds f2, f2, f5
    lfs f3, 0(r0)
    fadds f0, f1, f0
    lfs f1, 0(r0)
    stfs f23, 0x0(r8)
    fmuls f2, f2, f3
    fmuls f0, f0, f3
    fneg f2, f2
    frsp f2, f2
    stfs f2, 0x0(r9)
    stfs f0, 0x4(r9)
    stfs f1, 0x8(r9)
    lfs f5, 0x0(r9)
    fcmpu cr0, f5, f1
    bne L_800DCE40
    lfs f0, 0x4(r9)
    fcmpu cr0, f0, f1
    beq L_800DD150
    L_800DCE40:
    lwz r3, 0(r0)
    lhz r0, 0xa(r3)
    rlwinm. r0, r0, 0, 27, 27
    beq L_800DCEE4
    lis r3, lbl_802FA270@ha
    lfs f0, 0x4(r9)
    lfs f4, lbl_802FA270@l(r3)
    lfs f3, 0x2c(r4)
    fmuls f0, f0, f0
    lfs f2, 0x0(r10)
    fmuls f4, f4, f30
    lfs f1, 0x8(r9)
    fmuls f2, f3, f2
    lfs f3, 0(r0)
    fmuls f1, f1, f1
    fmadds f0, f5, f5, f0
    fdivs f6, f4, f2
    fadds f0, f1, f0
    fcmpu cr0, f0, f3
    beq L_800DCE98
    frsqrte f3, f0
    frsp f3, f3
    L_800DCE98:
    lfs f0, 0x0(r9)
    lfs f1, 0x4(r9)
    fmuls f5, f0, f3
    lfs f0, 0x8(r9)
    fmuls f4, f1, f3
    fmuls f3, f0, f3
    frsp f2, f5
    stfs f5, 0x6c(r1)
    frsp f1, f4
    frsp f0, f3
    stfs f4, 0x70(r1)
    fmuls f2, f2, f6
    fmuls f1, f1, f6
    stfs f3, 0x74(r1)
    fmuls f0, f0, f6
    stfs f2, 0x0(r9)
    stfs f1, 0x4(r9)
    stfs f0, 0x8(r9)
    b L_800DD150
    L_800DCEE4:
    lfs f0, 0x4(r9)
    lfs f1, 0x8(r9)
    fmuls f0, f0, f0
    lfs f2, 0(r0)
    fmuls f1, f1, f1
    fmadds f0, f5, f5, f0
    fadds f0, f1, f0
    fcmpu cr0, f0, f2
    beq L_800DCF10
    frsqrte f2, f0
    frsp f2, f2
    L_800DCF10:
    lfs f0, 0x0(r9)
    lfs f1, 0x4(r9)
    fmuls f5, f0, f2
    lfs f0, 0x8(r9)
    fmuls f4, f1, f2
    fmuls f3, f0, f2
    frsp f2, f5
    stfs f5, 0x60(r1)
    frsp f1, f4
    frsp f0, f3
    stfs f4, 0x64(r1)
    fmuls f2, f2, f30
    fmuls f1, f1, f30
    stfs f3, 0x68(r1)
    fmuls f0, f0, f30
    stfs f2, 0x0(r9)
    stfs f1, 0x4(r9)
    stfs f0, 0x8(r9)
    b L_800DD150
    L_800DCF5C:
    cmpwi r11, 0x0
    beq L_800DCF90
    fmuls f0, f6, f6
    lfs f1, 0(r0)
    fmadds f2, f5, f5, f0
    fcmpu cr0, f1, f2
    bne L_800DCF80
    lfd f0, 0(r0)
    b L_800DCF88
    L_800DCF80:
    frsqrte f0, f2
    fmul f0, f2, f0
    L_800DCF88:
    fadd f23, f23, f0
    frsp f23, f23
    L_800DCF90:
    lfs f1, 0xf8(r1)
    lfs f0, 0xf4(r1)
    fadds f1, f1, f6
    lfs f2, 0(r0)
    fadds f0, f0, f5
    lfs f3, 0(r0)
    stfs f23, 0x0(r8)
    fmuls f1, f1, f2
    stfs f3, 0x0(r9)
    fmuls f0, f0, f2
    fneg f1, f1
    frsp f1, f1
    stfs f1, 0x4(r9)
    stfs f0, 0x8(r9)
    lfs f4, 0x4(r9)
    fcmpu cr0, f4, f3
    bne L_800DCFE0
    lfs f0, 0x8(r9)
    fcmpu cr0, f0, f3
    beq L_800DD150
    L_800DCFE0:
    lfs f0, 0x0(r9)
    lfs f1, 0x8(r9)
    fmuls f0, f0, f0
    lfs f2, 0(r0)
    fmuls f1, f1, f1
    fmadds f0, f4, f4, f0
    fadds f0, f1, f0
    fcmpu cr0, f0, f2
    beq L_800DD00C
    frsqrte f2, f0
    frsp f2, f2
    L_800DD00C:
    lfs f0, 0x0(r9)
    lfs f1, 0x4(r9)
    fmuls f5, f0, f2
    lfs f0, 0x8(r9)
    fmuls f4, f1, f2
    fmuls f3, f0, f2
    frsp f2, f5
    stfs f5, 0x54(r1)
    frsp f1, f4
    frsp f0, f3
    stfs f4, 0x58(r1)
    fmuls f2, f2, f30
    fmuls f1, f1, f30
    stfs f3, 0x5c(r1)
    fmuls f0, f0, f30
    stfs f2, 0x0(r9)
    stfs f1, 0x4(r9)
    stfs f0, 0x8(r9)
    b L_800DD150
    L_800DD058:
    cmpwi r11, 0x0
    beq L_800DD08C
    fmuls f1, f6, f6
    lfs f2, 0(r0)
    fmadds f3, f0, f0, f1
    fcmpu cr0, f2, f3
    bne L_800DD07C
    lfd f1, 0(r0)
    b L_800DD084
    L_800DD07C:
    frsqrte f1, f3
    fmul f1, f3, f1
    L_800DD084:
    fadd f23, f23, f1
    frsp f23, f23
    L_800DD08C:
    lfs f2, 0xf8(r1)
    lfs f1, 0xf0(r1)
    fadds f2, f2, f6
    lfs f3, 0(r0)
    fadds f0, f1, f0
    lfs f1, 0(r0)
    stfs f23, 0x0(r8)
    fmuls f2, f2, f3
    fmuls f0, f0, f3
    fneg f2, f2
    frsp f2, f2
    stfs f2, 0x0(r9)
    stfs f1, 0x4(r9)
    stfs f0, 0x8(r9)
    lfs f3, 0x0(r9)
    fcmpu cr0, f3, f1
    bne L_800DD0DC
    lfs f0, 0x8(r9)
    fcmpu cr0, f0, f1
    beq L_800DD150
    L_800DD0DC:
    lfs f0, 0x4(r9)
    lfs f1, 0x8(r9)
    fmuls f0, f0, f0
    lfs f2, 0(r0)
    fmuls f1, f1, f1
    fmadds f0, f3, f3, f0
    fadds f0, f1, f0
    fcmpu cr0, f0, f2
    beq L_800DD108
    frsqrte f2, f0
    frsp f2, f2
    L_800DD108:
    lfs f0, 0x0(r9)
    lfs f1, 0x4(r9)
    fmuls f5, f0, f2
    lfs f0, 0x8(r9)
    fmuls f4, f1, f2
    fmuls f3, f0, f2
    frsp f2, f5
    stfs f5, 0x48(r1)
    frsp f1, f4
    frsp f0, f3
    stfs f4, 0x4c(r1)
    fmuls f2, f2, f30
    fmuls f1, f1, f30
    stfs f3, 0x50(r1)
    fmuls f0, f0, f30
    stfs f2, 0x0(r9)
    stfs f1, 0x4(r9)
    stfs f0, 0x8(r9)
    L_800DD150:
    addi r7, r7, 0xc
    addi r8, r8, 0x4
    addi r9, r9, 0xc
    addi r10, r10, 0x4
    addi r11, r11, 0x1
    bdnz L_800DCD5C
    L_800DD168:
    lfs f0, 0(r0)
    fcmpu cr0, f0, f23
    beq L_800DD610
    lwz r3, 0(r0)
    lhz r0, 0xa(r3)
    rlwinm. r0, r0, 0, 26, 26
    beq L_800DD19C
    fdiv f27, f27, f23
    fdiv f28, f28, f23
    fdiv f29, f29, f23
    frsp f27, f27
    frsp f28, f28
    frsp f29, f29
    L_800DD19C:
    lwz r3, 0(r0)
    lhz r0, 0x44(r3)
    rlwinm. r0, r0, 0, 28, 28
    beq L_800DD1B4
    lwz r3, 0(r0)
    bl fn_800D6CA0
    L_800DD1B4:
    cmpwi r29, 0x0
    bne L_800DD1D0
    lis r3, lbl_80212980@ha
    li r4, 0x0
    addi r3, r3, lbl_80212980@l
    bl fn_8018898C
    b L_800DD1E0
    L_800DD1D0:
    lis r3, lbl_802FA2B0@ha
    li r4, 0x0
    addi r3, r3, lbl_802FA2B0@l
    bl fn_8018898C
    L_800DD1E0:
    lwz r3, 0(r0)
    li r7, 0x98
    clrlslwi r8, r30, 17, 1
    lfd f0, 0(r0)
    lwz r5, 0x8(r3)
    li r6, 0x0
    li r4, 0
    addi r0, r5, 0x1
    stw r0, 0x8(r3)
    lis r3, 0x4330
    stb r7, 0x0(r5)
    lwz r7, 0(r0)
    lwz r5, 0x8(r7)
    addi r0, r5, 0x2
    stw r0, 0x8(r7)
    sth r8, 0x0(r5)
    b L_800DD5B4
    L_800DD224:
    lwz r5, 0(r0)
    li r0, 0x0
    lbz r7, 0x70(r5)
    cmplwi r7, 0x0
    beq L_800DD24C
    lfs f2, 0x6c(r5)
    lfs f1, 0(r0)
    fcmpu cr0, f2, f1
    beq L_800DD24C
    li r0, 0x1
    L_800DD24C:
    clrlwi. r0, r0, 24
    beq L_800DD304
    lwz r9, 0(r0)
    addi r8, r7, 0x1
    cmpwi r8, 0x2
    lbz r7, 0x55(r9)
    addi r0, r7, 0x8
    lbzx r0, r31, r0
    add r7, r6, r0
    divw r0, r7, r8
    mullw r0, r0, r8
    subf r10, r0, r7
    bgt L_800DD294
    lbz r7, 0x57(r9)
    slwi r0, r10, 2
    add r7, r7, r0
    add r7, r31, r7
    b L_800DD310
    L_800DD294:
    li r0, 0xb
    cmpwi r10, 0xb
    divwu r8, r10, r0
    lwz r9, 0(r0)
    blt L_800DD2F4
    srwi. r7, r8, 3
    mulli r0, r8, -0xb
    mtctr r7
    beq L_800DD2E4
    L_800DD2B8:
    lwz r9, 0x0(r9)
    lwz r9, 0x0(r9)
    lwz r9, 0x0(r9)
    lwz r9, 0x0(r9)
    lwz r9, 0x0(r9)
    lwz r9, 0x0(r9)
    lwz r9, 0x0(r9)
    lwz r9, 0x0(r9)
    bdnz L_800DD2B8
    andi. r8, r8, 0x7
    beq L_800DD2F0
    L_800DD2E4:
    mtctr r8
    L_800DD2E8:
    lwz r9, 0x0(r9)
    bdnz L_800DD2E8
    L_800DD2F0:
    add r10, r10, r0
    L_800DD2F4:
    slwi r7, r10, 2
    addi r7, r7, 0x9e
    add r7, r9, r7
    b L_800DD310
    L_800DD304:
    lwz r7, 0(r0)
    lbz r0, 0x57(r7)
    add r7, r31, r0
    L_800DD310:
    lhz r0, 0xa(r5)
    lwz r5, 0x0(r7)
    rlwinm. r0, r0, 0, 22, 22
    stw r5, 0x30(r1)
    beq L_800DD340
    lfs f1, 0x0(r28)
    lfs f2, 0(r0)
    fdivs f1, f1, f23
    lfs f3, 0(r0)
    fsubs f1, f2, f1
    fmuls f2, f3, f1
    b L_800DD344
    L_800DD340:
    lfs f2, 0(r0)
    L_800DD344:
    lbz r0, 0x33(r1)
    lwz r5, 0(r0)
    stw r0, 0x804(r1)
    addis r0, r5, 0x1
    stw r3, 0x800(r1)
    cmplwi r0, 0xffff
    lfd f1, 0x800(r1)
    fsubs f1, f1, f0
    fmuls f1, f1, f2
    fctiwz f1, f1
    stfd f1, 0x7f8(r1)
    lwz r0, 0x7fc(r1)
    stb r0, 0x33(r1)
    beq L_800DD3CC
    clrlwi r5, r0, 24
    lbz r7, 0x30(r1)
    lbz r0, 0(r0)
    lbz r10, 0x31(r1)
    mullw r11, r7, r0
    lbz r9, 0x1(r4)
    lbz r0, 0x3(r4)
    lbz r8, 0x32(r1)
    lbz r7, 0x2(r4)
    srawi r11, r11, 8
    mullw r9, r10, r9
    stb r11, 0x30(r1)
    srawi r9, r9, 8
    mullw r7, r8, r7
    stb r9, 0x31(r1)
    srawi r7, r7, 8
    mullw r0, r5, r0
    stb r7, 0x32(r1)
    srawi r0, r0, 8
    stb r0, 0x33(r1)
    L_800DD3CC:
    lfs f2, 0x0(r27)
    lfs f1, 0x0(r26)
    lwz r7, 0(r0)
    fadds f1, f2, f1
    lfs f7, 0x0(r28)
    lwz r5, 0x8(r7)
    lfs f4, 0x8(r27)
    fmuls f6, f27, f7
    stfs f1, 0x2c(r1)
    lfs f3, 0x8(r26)
    addi r0, r5, 0x4
    lfs f2, 0x4(r27)
    fmuls f5, f28, f7
    lfs f1, 0x4(r26)
    fadds f4, f4, f3
    lwz r8, 0x2c(r1)
    fmuls f3, f29, f7
    stw r0, 0x8(r7)
    fadds f1, f2, f1
    lwz r0, 0x30(r1)
    stw r8, 0x0(r5)
    lwz r8, 0(r0)
    stfs f1, 0x28(r1)
    lwz r7, 0x8(r8)
    lwz r10, 0x28(r1)
    addi r5, r7, 0x4
    stfs f4, 0x24(r1)
    stw r5, 0x8(r8)
    lwz r9, 0x24(r1)
    stw r10, 0x0(r7)
    lwz r8, 0(r0)
    stfs f6, 0x3c(r1)
    lwz r7, 0x8(r8)
    lwz r11, 0x3c(r1)
    addi r5, r7, 0x4
    stfs f5, 0x40(r1)
    stw r5, 0x8(r8)
    lwz r10, 0x40(r1)
    stw r9, 0x0(r7)
    lwz r8, 0(r0)
    stw r11, 0xe4(r1)
    lwz r7, 0x8(r8)
    lfs f7, 0xe4(r1)
    addi r5, r7, 0x4
    stw r10, 0xe8(r1)
    fadds f2, f31, f7
    stw r5, 0x8(r8)
    lfs f6, 0xe8(r1)
    stw r0, 0x0(r7)
    fadds f1, f26, f6
    lwz r8, 0(r0)
    stfs f2, 0x20(r1)
    lwz r7, 0x8(r8)
    lwz r10, 0x20(r1)
    addi r5, r7, 0x4
    stfs f1, 0x1c(r1)
    stw r5, 0x8(r8)
    lwz r9, 0x1c(r1)
    stw r10, 0x0(r7)
    lwz r8, 0(r0)
    stfs f3, 0x44(r1)
    lwz r7, 0x8(r8)
    lwz r10, 0x44(r1)
    addi r5, r7, 0x4
    stw r5, 0x8(r8)
    stw r9, 0x0(r7)
    lwz r8, 0(r0)
    lfs f2, 0x0(r27)
    lfs f1, 0x0(r26)
    lwz r7, 0x8(r8)
    fsubs f1, f2, f1
    lfs f5, 0x8(r27)
    lfs f4, 0x8(r26)
    addi r5, r7, 0x4
    lfs f3, 0x4(r27)
    lfs f2, 0x4(r26)
    stfs f1, 0x18(r1)
    fsubs f4, f5, f4
    fsubs f1, f3, f2
    stw r5, 0x8(r8)
    lwz r5, 0x18(r1)
    stfs f1, 0x14(r1)
    stw r5, 0x0(r7)
    lwz r9, 0x14(r1)
    lwz r8, 0(r0)
    stw r10, 0xec(r1)
    lwz r7, 0x8(r8)
    addi r5, r7, 0x4
    stw r5, 0x8(r8)
    stw r9, 0x0(r7)
    lwz r8, 0(r0)
    fadds f2, f25, f7
    stfs f4, 0x10(r1)
    fadds f1, f24, f6
    lwz r7, 0x8(r8)
    addi r28, r28, 0x4
    stfs f2, 0xc(r1)
    addi r5, r7, 0x4
    lwz r10, 0x10(r1)
    stw r5, 0x8(r8)
    addi r27, r27, 0xc
    lwz r9, 0xc(r1)
    addi r26, r26, 0xc
    stw r10, 0x0(r7)
    addi r6, r6, 0x1
    lwz r10, 0(r0)
    stfs f1, 0x8(r1)
    lwz r7, 0x8(r10)
    lwz r8, 0x8(r1)
    addi r5, r7, 0x4
    stw r5, 0x8(r10)
    stw r0, 0x0(r7)
    lwz r7, 0(r0)
    lwz r5, 0x8(r7)
    addi r0, r5, 0x4
    stw r0, 0x8(r7)
    stw r9, 0x0(r5)
    lwz r7, 0(r0)
    lwz r5, 0x8(r7)
    addi r0, r5, 0x4
    stw r0, 0x8(r7)
    stw r8, 0x0(r5)
    L_800DD5B4:
    cmpw r6, r30
    blt L_800DD224
    lwz r3, 0(r0)
    lhz r0, 0x44(r3)
    rlwinm. r0, r0, 0, 28, 28
    beq L_800DD610
    lwz r3, 0(r0)
    lis r0, 0x4330
    lis r4, lbl_802FA0B0@ha
    stw r0, 0x800(r1)
    lbz r0, 0xef(r3)
    addi r3, r4, lbl_802FA0B0@l
    lfs f0, 0x38(r3)
    extsb r0, r0
    lfd f1, 0(r0)
    xoris r0, r0, 0x8000
    fneg f2, f0
    stw r0, 0x804(r1)
    lwz r3, 0(r0)
    lfd f0, 0x800(r1)
    fsubs f0, f0, f1
    fadds f1, f2, f0
    bl fn_800D6B68
    L_800DD610:
    psq_l f31, -0x708(r1), 0, 0
    lfd f31, 0x8f0(r1)
    psq_l f30, -0x718(r1), 0, 0
    lfd f30, 0x8e0(r1)
    psq_l f29, -0x728(r1), 0, 0
    lfd f29, 0x8d0(r1)
    psq_l f28, -0x738(r1), 0, 0
    lfd f28, 0x8c0(r1)
    psq_l f27, -0x748(r1), 0, 0
    lfd f27, 0x8b0(r1)
    psq_l f26, -0x758(r1), 0, 0
    lfd f26, 0x8a0(r1)
    psq_l f25, -0x768(r1), 0, 0
    lfd f25, 0x890(r1)
    psq_l f24, -0x778(r1), 0, 0
    lfd f24, 0x880(r1)
    psq_l f23, -0x788(r1), 0, 0
    lfd f23, 0x870(r1)
    psq_l f22, -0x798(r1), 0, 0
    lfd f22, 0x860(r1)
    psq_l f21, -0x7a8(r1), 0, 0
    lfd f21, 0x850(r1)
    psq_l f20, -0x7b8(r1), 0, 0
    lfd f20, 0x840(r1)
    psq_l f19, -0x7c8(r1), 0, 0
    lfd f19, 0x830(r1)
    lmw r25, 0x814(r1)
    lwz r0, 0x904(r1)
    mtlr r0
    addi r1, r1, 0x900
    blr
}
