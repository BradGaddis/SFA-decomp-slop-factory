#include "types.h"

extern u8 lbl_80212980[];
extern u8 lbl_80215638[];
extern u8 lbl_802FA270[];
extern u8 lbl_802FA2B0[];
extern void fn_800134B4(void);
extern void fn_800139B8(void);
extern void fn_8015D214(void);
extern void fn_8015DE64(void);
extern void fn_8015E974(void);
extern void fn_8015F1BC(void);
extern void fn_80175064(void);
extern void fn_8018898C(void);
extern void fn_801F9500(void);

asm void fn_800F194C(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x200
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
    stfd f26, -0x60(r12)
    psq_st f26, -0x58(r12), 0, 0
    stfd f25, -0x70(r12)
    psq_st f25, -0x68(r12), 0, 0
    stfd f24, -0x80(r12)
    psq_st f24, -0x78(r12), 0, 0
    stfd f23, -0x90(r12)
    psq_st f23, -0x88(r12), 0, 0
    stfd f22, -0xa0(r12)
    psq_st f22, -0x98(r12), 0, 0
    stfd f21, -0xb0(r12)
    psq_st f21, -0xa8(r12), 0, 0
    stfd f20, -0xc0(r12)
    psq_st f20, -0xb8(r12), 0, 0
    stmw r23, -0xe4(r12)
    lis r4, lbl_80212980@ha
    mr r23, r3
    addi r3, r4, lbl_80212980@l
    li r4, 0x0
    bl fn_8018898C
    lis r4, lbl_80215638@ha
    lis r3, lbl_802FA2B0@ha
    addi r6, r4, lbl_80215638@l
    lfs f1, 0(r0)
    lwz r5, 0x0(r6)
    addi r3, r3, lbl_802FA2B0@l
    lwz r4, 0x4(r6)
    lwz r0, 0x8(r6)
    stw r5, 0x80(r1)
    stw r4, 0x84(r1)
    stw r0, 0x88(r1)
    lfs f0, 0x18(r23)
    fneg f0, f0
    fmuls f0, f1, f0
    stfs f0, 0x88(r1)
    bl fn_8015D214
    bl fn_8015DE64
    addi r3, r1, 0x70
    addi r4, r1, 0x80
    bl fn_8015E974
    lfs f26, 0x78(r1)
    lis r3, lbl_802FA270@ha
    lfs f2, 0x30(r23)
    lis r4, lbl_802FA2B0@ha
    lfs f1, 0(r0)
    addi r29, r3, lbl_802FA270@l
    lfs f0, 0(r0)
    fsubs f2, f26, f2
    lfs f28, 0x70(r1)
    addi r26, r23, 0x34
    fdivs f20, f1, f0
    lfs f3, 0x28(r23)
    stfs f2, 0x50(r1)
    lfs f27, 0x74(r1)
    addi r28, r4, lbl_802FA2B0@l
    lfs f0, 0x2c(r23)
    fsubs f1, f27, f0
    lwz r0, 0x50(r1)
    fsubs f2, f28, f3
    lfs f0, 0x14(r23)
    stw r0, 0x68(r1)
    li r25, 0x0
    stfs f2, 0x48(r1)
    fctiwz f3, f0
    lfs f23, 0x68(r1)
    lis r31, 0x4330
    lwz r3, 0x48(r1)
    stfs f1, 0x4c(r1)
    fmuls f0, f23, f23
    lwz r0, 0x8(r23)
    stw r3, 0x60(r1)
    lwz r3, 0x4c(r1)
    stfd f3, 0xf0(r1)
    lfs f2, 0x18(r23)
    lfs f1, 0(r0)
    stw r3, 0x64(r1)
    fmuls f22, f2, f1
    lfs f1, 0x60(r1)
    lfs f29, 0(r0)
    fmadds f25, f1, f1, f0
    lfs f24, 0x64(r1)
    fmuls f21, f22, f22
    stw r0, 0x34(r1)
    lwz r27, 0xf4(r1)
    lfs f30, 0(r0)
    lfd f31, 0(r0)
    b L_800F20E0
    L_800F1AE8:
    lwz r0, 0x0(r26)
    li r24, 0x0
    lwz r3, 0x4(r26)
    stw r0, 0x54(r1)
    lwz r0, 0x8(r26)
    stw r3, 0x58(r1)
    lfs f1, 0x54(r1)
    lfs f0, 0x58(r1)
    stw r0, 0x5c(r1)
    fsubs f1, f1, f28
    fsubs f2, f0, f27
    lfs f0, 0x5c(r1)
    fmuls f1, f1, f1
    fsubs f3, f0, f26
    fmuls f0, f2, f2
    fmuls f2, f3, f3
    fadds f0, f1, f0
    fadds f0, f2, f0
    fcmpo cr0, f0, f21
    ble L_800F1CA0
    fmr f2, f23
    lfs f1, 0x60(r1)
    li r24, 0x1
    bl fn_8015F1BC
    lfs f0, 0(r0)
    extsh r30, r3
    fcmpu cr0, f0, f25
    bne L_800F1B60
    lfd f0, 0(r0)
    b L_800F1B68
    L_800F1B60:
    frsqrte f0, f25
    fmul f0, f25, f0
    L_800F1B68:
    fmr f1, f24
    frsp f2, f0
    bl fn_8015F1BC
    neg r3, r3
    li r0, 0x0
    sth r3, 0x40(r1)
    addi r3, r1, 0xc0
    addi r4, r1, 0x40
    li r5, 0x4
    sth r30, 0x42(r1)
    li r6, 0x0
    sth r0, 0x44(r1)
    bl fn_800139B8
    bl fn_801F9500
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xf4(r1)
    lfd f2, 0(r0)
    stw r0, 0xf0(r1)
    lfs f3, 0(r0)
    lfd f0, 0xf0(r1)
    lfs f1, 0(r0)
    fsubs f2, f0, f2
    lfs f0, 0(r0)
    fmuls f2, f3, f2
    fdivs f1, f2, f1
    fmuls f0, f0, f1
    fdivs f0, f0, f3
    fctiwz f0, f0
    stfd f0, 0xf8(r1)
    lwz r30, 0xfc(r1)
    bl fn_801F9500
    xoris r0, r3, 0x8000
    lis r3, 0x4330
    stw r0, 0x104(r1)
    li r0, 0x0
    lfd f1, 0(r0)
    addi r4, r1, 0x38
    stw r3, 0x100(r1)
    addi r3, r1, 0x90
    lfs f3, 0(r0)
    li r5, 0x0
    lfd f0, 0x100(r1)
    li r6, 0x0
    lfs f2, 0(r0)
    fsubs f4, f0, f1
    lfs f1, 0(r0)
    lfs f0, 0(r0)
    sth r0, 0x3a(r1)
    fmuls f3, f3, f4
    sth r30, 0x3c(r1)
    fdivs f2, f3, f2
    fmuls f1, f1, f2
    fdivs f0, f1, f0
    fctiwz f0, f0
    stfd f0, 0x108(r1)
    lwz r0, 0x10c(r1)
    sth r0, 0x38(r1)
    bl fn_800139B8
    addi r3, r1, 0x90
    addi r5, r1, 0xc0
    mr r4, r3
    bl fn_800134B4
    lfs f0, 0xa8(r1)
    lfs f1, 0xac(r1)
    fmadds f0, f22, f0, f28
    lfs f2, 0xb0(r1)
    fmadds f1, f22, f1, f27
    fmadds f2, f22, f2, f26
    stfs f0, 0x0(r26)
    stfs f1, 0x4(r26)
    stfs f2, 0x8(r26)
    lfs f2, 0x0(r26)
    lfs f1, 0x4(r26)
    lfs f0, 0x8(r26)
    stfs f2, 0x54(r1)
    stfs f1, 0x58(r1)
    stfs f0, 0x5c(r1)
    L_800F1CA0:
    lfs f6, 0x58(r1)
    lfs f1, 0x18(r28)
    lfs f0, 0x14(r28)
    fmuls f2, f6, f1
    lfs f7, 0x54(r1)
    lfs f4, 0x8(r28)
    fmuls f3, f6, f0
    lfs f1, 0x10(r28)
    fmadds f5, f7, f4, f2
    lfs f0, 0x5c(r1)
    fmuls f1, f6, f1
    lfs f6, 0x28(r28)
    lfs f4, 0x4(r28)
    lfs f2, 0x0(r28)
    fmadds f5, f0, f6, f5
    lfs f6, 0x38(r28)
    fmadds f3, f7, f4, f3
    lfs f4, 0x24(r28)
    fmadds f1, f7, f2, f1
    fadds f6, f6, f5
    lfs f2, 0x20(r28)
    fmadds f4, f0, f4, f3
    lfs f5, 0x34(r28)
    frsp f7, f6
    lfs f3, 0x30(r28)
    fmadds f0, f0, f2, f1
    stfs f6, 0x5c(r1)
    fadds f1, f5, f4
    fcmpo cr0, f7, f29
    fadds f0, f3, f0
    stfs f1, 0x58(r1)
    stfs f0, 0x54(r1)
    mfcr r0
    lfs f1, 0x18(r23)
    extrwi r30, r0, 1, 1
    fadds f0, f1, f7
    fdivs f1, f0, f1
    fcmpo cr0, f1, f30
    bge L_800F1D44
    fmr f0, f30
    b L_800F1DB4
    L_800F1D44:
    lfs f0, 0(r0)
    fcmpo cr0, f1, f0
    bge L_800F1D80
    fsubs f1, f1, f30
    lbz r3, 0xb(r23)
    fsubs f0, f0, f30
    lis r0, 0x4330
    stw r3, 0x10c(r1)
    lfd f2, 0(r0)
    fdivs f0, f1, f0
    stw r0, 0x108(r1)
    lfd f1, 0x108(r1)
    fsubs f1, f1, f2
    fmuls f0, f1, f0
    b L_800F1DB4
    L_800F1D80:
    lfs f0, 0(r0)
    fcmpo cr0, f1, f0
    bge L_800F1D94
    lbz r0, 0xb(r23)
    b L_800F1D98
    L_800F1D94:
    li r0, 0x0
    L_800F1D98:
    xoris r3, r0, 0x8000
    lis r0, 0x4330
    stw r3, 0x104(r1)
    lfd f1, 0(r0)
    stw r0, 0x100(r1)
    lfd f0, 0x100(r1)
    fsubs f0, f0, f1
    L_800F1DB4:
    fctiwz f2, f0
    stw r31, 0x100(r1)
    lfs f1, 0(r0)
    lfs f0, 0x20(r23)
    stfd f2, 0x108(r1)
    fmuls f1, f1, f0
    lfs f0, 0x2c(r29)
    lwz r3, 0x10c(r1)
    lfs f2, 0x5c(r1)
    clrlwi r0, r3, 24
    stb r3, 0x37(r1)
    fmuls f7, f0, f2
    stw r0, 0x104(r1)
    lfd f0, 0x100(r1)
    fcmpu cr0, f7, f30
    fsubs f0, f0, f31
    fmuls f0, f0, f1
    fctiwz f0, f0
    stfd f0, 0xf8(r1)
    lwz r0, 0xfc(r1)
    stb r0, 0x37(r1)
    beq L_800F1E58
    lfs f1, 0x24(r29)
    lis r3, lbl_802FA270@ha
    lfs f0, 0x20(r29)
    fmuls f4, f1, f2
    lfs f6, 0x14(r29)
    lfs f5, 0x58(r1)
    fmuls f0, f0, f2
    fneg f1, f2
    lfs f3, lbl_802FA270@l(r3)
    lfs f2, 0x54(r1)
    fmadds f4, f6, f5, f4
    fmadds f2, f3, f2, f0
    fdivs f0, f4, f7
    fdivs f2, f2, f7
    stfs f0, 0x58(r1)
    stfs f2, 0x54(r1)
    bl fn_80175064
    stfs f1, 0x5c(r1)
    b L_800F1E64
    L_800F1E58:
    stfs f30, 0x54(r1)
    stfs f30, 0x58(r1)
    stfs f30, 0x5c(r1)
    L_800F1E64:
    cmplwi r24, 0x0
    beq L_800F1EA0
    lfs f2, 0(r0)
    lfs f1, 0x54(r1)
    lfs f0, 0x58(r1)
    fadds f1, f2, f1
    fadds f0, f2, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x108(r1)
    lwz r3, 0x10c(r1)
    stfd f0, 0x100(r1)
    lwz r0, 0x104(r1)
    sth r3, 0xc(r26)
    sth r0, 0xe(r26)
    L_800F1EA0:
    cmplwi r30, 0x0
    bne L_800F20D8
    lwz r4, 0(r0)
    li r5, 0xb0
    lwz r0, 0(r0)
    lwz r3, 0x8(r4)
    subfic r6, r0, 0x2
    lfs f4, 0x54(r1)
    addi r0, r3, 0x1
    lfs f3, 0x58(r1)
    stw r0, 0x8(r4)
    cntlzw r0, r6
    lfs f1, 0x5c(r1)
    srwi r4, r0, 5
    stb r5, 0x0(r3)
    addi r5, r4, 0x2
    lwz r7, 0x34(r1)
    lwz r4, 0(r0)
    stfs f4, 0x30(r1)
    lwz r3, 0x8(r4)
    stfs f3, 0x2c(r1)
    addi r0, r3, 0x2
    lwz r8, 0x30(r1)
    stw r0, 0x8(r4)
    lwz r6, 0x2c(r1)
    sth r5, 0x0(r3)
    lwz r4, 0(r0)
    stfs f1, 0x28(r1)
    lwz r3, 0x8(r4)
    lwz r5, 0x28(r1)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r8, 0x0(r3)
    lwz r4, 0(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r6, 0x0(r3)
    lwz r4, 0(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r5, 0x0(r3)
    lwz r4, 0(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r7, 0x0(r3)
    lwz r0, 0(r0)
    cmpwi r0, 0x0
    bne L_800F1FE0
    lwz r4, 0(r0)
    stfs f4, 0x24(r1)
    lwz r3, 0x8(r4)
    lfs f0, 0(r0)
    addi r0, r3, 0x4
    stfs f1, 0x1c(r1)
    lwz r6, 0x24(r1)
    fsubs f0, f3, f0
    stw r0, 0x8(r4)
    lwz r5, 0x1c(r1)
    stw r6, 0x0(r3)
    lwz r4, 0(r0)
    stfs f0, 0x20(r1)
    lwz r3, 0x8(r4)
    lwz r6, 0x20(r1)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r6, 0x0(r3)
    lwz r4, 0(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r5, 0x0(r3)
    lwz r4, 0(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r7, 0x0(r3)
    b L_800F20A4
    L_800F1FE0:
    cmpwi r0, 0x1
    bne L_800F20A4
    lha r0, 0xc(r26)
    lis r7, 0x4330
    lha r3, 0xe(r26)
    li r6, 0x0
    xoris r0, r0, 0x8000
    lwz r4, 0(r0)
    stw r0, 0x104(r1)
    xoris r5, r3, 0x8000
    lwz r3, 0x8(r4)
    stw r7, 0x100(r1)
    lfd f2, 0(r0)
    addi r0, r3, 0x4
    lfd f0, 0x100(r1)
    stfs f1, 0x10(r1)
    fsubs f0, f0, f2
    stb r6, 0x37(r1)
    lwz r6, 0x10(r1)
    fsubs f0, f0, f4
    stw r5, 0x10c(r1)
    lwz r5, 0x34(r1)
    stw r7, 0x108(r1)
    fmadds f0, f20, f0, f4
    lfd f1, 0x108(r1)
    stw r0, 0x8(r4)
    fsubs f1, f1, f2
    stfs f0, 0x18(r1)
    lwz r0, 0x18(r1)
    fsubs f0, f1, f3
    stw r0, 0x0(r3)
    fmadds f0, f20, f0, f3
    lwz r4, 0(r0)
    lwz r3, 0x8(r4)
    stfs f0, 0x14(r1)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    lwz r0, 0x14(r1)
    stw r0, 0x0(r3)
    lwz r4, 0(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r6, 0x0(r3)
    lwz r4, 0(r0)
    lwz r3, 0x8(r4)
    addi r0, r3, 0x4
    stw r0, 0x8(r4)
    stw r5, 0x0(r3)
    L_800F20A4:
    lfs f2, 0(r0)
    lfs f1, 0x54(r1)
    lfs f0, 0x58(r1)
    fadds f1, f2, f1
    fadds f0, f2, f0
    fctiwz f1, f1
    fctiwz f0, f0
    stfd f1, 0x108(r1)
    lwz r3, 0x10c(r1)
    stfd f0, 0x100(r1)
    lwz r0, 0x104(r1)
    sth r3, 0xc(r26)
    sth r0, 0xe(r26)
    L_800F20D8:
    addi r25, r25, 0x1
    addi r26, r26, 0x10
    L_800F20E0:
    cmpw r25, r27
    blt L_800F1AE8
    stfs f28, 0x28(r23)
    li r3, 0x1
    stfs f27, 0x2c(r23)
    stfs f26, 0x30(r23)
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
    lfd f27, -0x50(r10)
    psq_l f26, -0x58(r10), 0, 0
    lfd f26, -0x60(r10)
    psq_l f25, -0x68(r10), 0, 0
    lfd f25, -0x70(r10)
    psq_l f24, -0x78(r10), 0, 0
    lfd f24, -0x80(r10)
    psq_l f23, -0x88(r10), 0, 0
    lfd f23, -0x90(r10)
    psq_l f22, -0x98(r10), 0, 0
    lfd f22, -0xa0(r10)
    psq_l f21, -0xa8(r10), 0, 0
    lfd f21, -0xb0(r10)
    psq_l f20, -0xb8(r10), 0, 0
    lfd f20, -0xc0(r10)
    lmw r23, -0xe4(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}
