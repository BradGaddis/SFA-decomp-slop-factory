#include "types.h"

extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_80385AF8;
extern M2C_UNK lbl_80389BE4;
extern M2C_UNK lbl_80389BE8;
extern M2C_UNK lbl_80389BF0;
extern M2C_UNK lbl_80389BF4;
extern M2C_UNK lbl_80389C00;
extern M2C_UNK lbl_80389C04;
extern M2C_UNK lbl_80389C08;
extern M2C_UNK lbl_80389C0C;
extern M2C_UNK lbl_80389C10;
extern void fn_80108CD8(void);
extern void fn_80108DA4(void);
extern void fn_8015E8A8(void);
extern void fn_8015ECE4(void);

asm void fn_800F9FC0(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x190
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
    stfd f19, -0xd0(r12)
    psq_st f19, -0xc8(r12), 0, 0
    stfd f18, -0xe0(r12)
    psq_st f18, -0xd8(r12), 0, 0
    stfd f17, -0xf0(r12)
    psq_st f17, -0xe8(r12), 0, 0
    stfd f16, -0x100(r12)
    psq_st f16, -0xf8(r12), 0, 0
    stfd f15, -0x110(r12)
    psq_st f15, -0x108(r12), 0, 0
    stfd f14, -0x120(r12)
    psq_st f14, -0x118(r12), 0, 0
    stmw r25, -0x13c(r12)
    lis r8, lbl_802A2B60@ha
    lfs f16, lbl_80389BE4
    addi r8, r8, lbl_802A2B60@l
    stfs f1, 0x48(r1)
    lhz r0, 0x148(r8)
    mr r31, r3
    mr r25, r4
    mr r26, r5
    rlwinm. r0, r0, 0, 27, 27
    mr r29, r6
    li r28, 0x0
    li r27, 0x0
    beq L_800FA0A8
    li r3, 0x0
    b L_800FA358
    L_800FA0A8:
    fcmpu cr0, f16, f1
    bne L_800FA0B8
    li r3, 0x0
    b L_800FA358
    L_800FA0B8:
    rlwinm. r0, r29, 0, 30, 30
    beq L_800FA0DC
    lfs f3, lbl_80389BF0
    lfs f2, lbl_80389BF4
    lfs f0, lbl_80385AF8
    fmuls f1, f3, f1
    fmuls f0, f2, f0
    fdivs f0, f1, f0
    stfs f0, 0x48(r1)
    L_800FA0DC:
    xoris r3, r7, 0x8000
    lis r0, 0x4330
    stw r3, 0x44(r1)
    mr r3, r31
    lfd f1, lbl_80389BE8
    stw r0, 0x40(r1)
    lwz r4, 0x0(r25)
    lfd f0, 0x40(r1)
    fsubs f1, f0, f1
    lfs f0, 0x48(r1)
    fmuls f0, f0, f1
    stfs f0, 0x48(r1)
    bl fn_80108CD8
    lfs f6, 0x0(r26)
    lfs f1, lbl_80389C00
    fmuls f2, f6, f6
    lfs f0, lbl_80389C04
    fsubs f5, f1, f6
    lfs f26, 0xc(r3)
    lfs f25, 0x10(r3)
    lfs f24, 0x14(r3)
    fmuls f4, f5, f5
    lfs f29, 0x0(r3)
    fmuls f1, f0, f5
    lfs f28, 0x4(r3)
    lfs f27, 0x8(r3)
    fmuls f3, f2, f6
    fmuls f0, f0, f4
    lfs f23, 0x18(r3)
    fmuls f4, f4, f5
    lfs f22, 0x1c(r3)
    fmuls f5, f1, f2
    lfs f21, 0x20(r3)
    fmuls f0, f0, f6
    lfs f20, 0x24(r3)
    lfs f19, 0x28(r3)
    lfs f18, 0x2c(r3)
    mr r3, r31
    fmuls f2, f26, f0
    fmuls f1, f25, f0
    fmuls f0, f24, f0
    fmadds f2, f4, f29, f2
    fmadds f1, f4, f28, f1
    fmadds f0, f4, f27, f0
    fmadds f2, f23, f5, f2
    fmadds f1, f22, f5, f1
    fmadds f0, f21, f5, f0
    fmadds f2, f3, f20, f2
    fmadds f1, f3, f19, f1
    fmadds f0, f3, f18, f0
    stfs f2, 0x30(r1)
    stfs f1, 0x34(r1)
    stfs f0, 0x38(r1)
    bl fn_80108DA4
    lfs f15, lbl_80389C08
    mr r30, r3
    lfs f30, lbl_80389C00
    clrlwi r29, r29, 31
    lfs f31, lbl_80389C04
    b L_800FA34C
    b L_800FA2AC
    L_800FA1D0:
    lfs f0, 0x0(r26)
    fmr f14, f16
    addi r3, r1, 0x10
    addi r4, r1, 0x30
    fadds f0, f0, f15
    addi r5, r1, 0x20
    stfs f0, 0x0(r26)
    lfs f6, 0x0(r26)
    fsubs f5, f30, f6
    fmuls f2, f6, f6
    fmuls f4, f5, f5
    fmuls f1, f31, f5
    fmuls f3, f2, f6
    fmuls f0, f31, f4
    fmuls f4, f4, f5
    fmuls f5, f1, f2
    fmuls f0, f0, f6
    fmuls f2, f26, f0
    fmuls f1, f25, f0
    fmuls f0, f24, f0
    fmadds f2, f4, f29, f2
    fmadds f1, f4, f28, f1
    fmadds f0, f4, f27, f0
    fmadds f2, f23, f5, f2
    fmadds f1, f22, f5, f1
    fmadds f0, f21, f5, f0
    fmadds f2, f3, f20, f2
    fmadds f1, f3, f19, f1
    fmadds f0, f3, f18, f0
    stfs f2, 0x20(r1)
    stfs f1, 0x24(r1)
    stfs f0, 0x28(r1)
    bl fn_8015E8A8
    addi r3, r1, 0x10
    bl fn_8015ECE4
    fadds f16, f16, f1
    lfs f0, 0x48(r1)
    fcmpo cr0, f16, f0
    cror eq, gt, eq
    bne L_800FA294
    lfs f0, lbl_80389C0C
    fcmpu cr0, f0, f15
    bne L_800FA284
    li r27, 0x1
    b L_800FA2B8
    L_800FA284:
    lfs f0, lbl_80389C10
    fmr f16, f14
    stfs f17, 0x0(r26)
    fmuls f15, f15, f0
    L_800FA294:
    lfs f2, 0x20(r1)
    lfs f1, 0x24(r1)
    lfs f0, 0x28(r1)
    stfs f2, 0x30(r1)
    stfs f1, 0x34(r1)
    stfs f0, 0x38(r1)
    L_800FA2AC:
    lfs f17, 0x0(r26)
    fcmpo cr0, f17, f30
    blt L_800FA1D0
    L_800FA2B8:
    cmplwi r27, 0x0
    bne L_800FA34C
    lwz r3, 0x0(r25)
    lfs f0, lbl_80389BE4
    addi r0, r3, 0x1
    stw r0, 0x0(r25)
    stfs f0, 0x0(r26)
    lwz r3, 0x0(r25)
    cmpw r3, r30
    blt L_800FA310
    cmpwi r29, 0x0
    beq L_800FA2F8
    li r0, 0x0
    stw r0, 0x0(r25)
    stfs f0, 0x0(r26)
    b L_800FA310
    L_800FA2F8:
    subi r0, r3, 0x1
    lfs f0, lbl_80389C00
    stw r0, 0x0(r25)
    li r27, 0x1
    li r28, 0x1
    stfs f0, 0x0(r26)
    L_800FA310:
    lwz r4, 0x0(r25)
    mr r3, r31
    bl fn_80108CD8
    lfs f29, 0x0(r3)
    lfs f28, 0x4(r3)
    lfs f27, 0x8(r3)
    lfs f26, 0xc(r3)
    lfs f25, 0x10(r3)
    lfs f24, 0x14(r3)
    lfs f23, 0x18(r3)
    lfs f22, 0x1c(r3)
    lfs f21, 0x20(r3)
    lfs f20, 0x24(r3)
    lfs f19, 0x28(r3)
    lfs f18, 0x2c(r3)
    L_800FA34C:
    cmplwi r27, 0x0
    beq L_800FA2AC
    mr r3, r28
    L_800FA358:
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
    psq_l f19, -0xc8(r10), 0, 0
    lfd f19, -0xd0(r10)
    psq_l f18, -0xd8(r10), 0, 0
    lfd f18, -0xe0(r10)
    psq_l f17, -0xe8(r10), 0, 0
    lfd f17, -0xf0(r10)
    psq_l f16, -0xf8(r10), 0, 0
    lfd f16, -0x100(r10)
    psq_l f15, -0x108(r10), 0, 0
    lfd f15, -0x110(r10)
    psq_l f14, -0x118(r10), 0, 0
    lfd f14, -0x120(r10)
    lmw r25, -0x13c(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}