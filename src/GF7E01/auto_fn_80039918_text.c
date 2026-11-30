#include "types.h"

extern M2C_UNK lbl_80225D10;
extern M2C_UNK lbl_80225D50;
extern M2C_UNK lbl_803851D8;
extern M2C_UNK lbl_80385CE8;
extern M2C_UNK lbl_80385CEC;
extern M2C_UNK lbl_80385D00;
extern M2C_UNK lbl_80387370;
extern M2C_UNK lbl_80387378;
extern M2C_UNK lbl_80387380;
extern M2C_UNK lbl_803873A8;
extern M2C_UNK lbl_8038741C;
extern void fn_8015EFD0(void);
extern void fn_8015F068(void);
extern void fn_8016F89C(void);

asm void fn_80039918(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0xe0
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
    stw r31, -0x44(r12)
    stw r30, -0x48(r12)
    stw r29, -0x4c(r12)
    stw r28, -0x50(r12)
    cmpwi r7, 0x2
    bne L_80039984
    lwz r0, lbl_80385D00
    lis r10, lbl_80225D10@ha
    addi r10, r10, lbl_80225D10@l
    mulli r0, r0, 0x1c
    add r10, r10, r0
    lfs f0, 0x4(r10)
    b L_80039998
    L_80039984:
    lwz r0, lbl_80385D00
    lis r10, lbl_80225D10@ha
    addi r10, r10, lbl_80225D10@l
    mulli r0, r0, 0x1c
    lfsx f0, r10, r0
    L_80039998:
    extsh r10, r3
    extsh r0, r4
    lis r12, 0x4330
    lfs f2, lbl_80387370
    xoris r10, r10, 0x8000
    xoris r0, r0, 0x8000
    stw r10, 0x74(r1)
    extsh r5, r5
    lfd f6, lbl_80387378
    neg r5, r5
    stw r12, 0x70(r1)
    xoris r29, r5, 0x8000
    lwz r11, lbl_80385D00
    li r10, lbl_803851D8@l
    lfd f4, 0x70(r1)
    slwi r5, r7, 5
    slwi r7, r11, 2
    lfs f3, lbl_803873A8
    fsubs f5, f4, f6
    lwzx r7, r10, r7
    stw r0, 0x7c(r1)
    cmpwi r9, 0x0
    add r9, r7, r5
    lfs f7, lbl_80385CE8
    stw r12, 0x78(r1)
    lfs f8, lbl_80385CEC
    lfd f4, 0x78(r1)
    stfs f5, 0x10(r1)
    fsubs f4, f4, f6
    stfs f3, 0x18(r1)
    stfs f4, 0x14(r1)
    stfs f2, 0x20(r1)
    stfs f2, 0x24(r1)
    lha r0, 0x4(r9)
    stw r12, 0x80(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x84(r1)
    lfd f2, 0x80(r1)
    stw r29, 0x64(r1)
    fsubs f2, f2, f6
    stw r12, 0x60(r1)
    stfs f2, 0x28(r1)
    lfd f2, 0x60(r1)
    lha r0, 0x6(r9)
    fsubs f2, f2, f6
    stw r29, 0x6c(r1)
    xoris r0, r0, 0x8000
    stw r12, 0x68(r1)
    fmuls f30, f2, f7
    lfd f2, 0x68(r1)
    stw r0, 0x8c(r1)
    fsubs f3, f2, f6
    stw r12, 0x88(r1)
    lfd f2, 0x88(r1)
    fmuls f31, f3, f8
    fsubs f2, f2, f6
    stfs f2, 0x2c(r1)
    bne L_80039A98
    lfs f2, 0x8(r9)
    fmuls f3, f2, f7
    fmuls f2, f2, f8
    stfs f3, 0x30(r1)
    stfs f2, 0x34(r1)
    b L_80039AA4
    L_80039A98:
    lfs f2, 0x8(r9)
    stfs f2, 0x30(r1)
    stfs f2, 0x34(r1)
    L_80039AA4:
    li r7, 0x0
    lis r5, 0x102
    stw r7, 0x38(r1)
    addi r0, r5, 0x4
    cmpwi r8, 0x0
    stw r7, 0x3c(r1)
    lfs f2, 0x10(r9)
    stfs f2, 0x40(r1)
    lfs f2, 0x14(r9)
    stfs f2, 0x44(r1)
    lfs f2, 0x18(r9)
    stfs f2, 0x48(r1)
    lfs f2, 0x1c(r9)
    stfs f2, 0x4c(r1)
    stw r0, 0x50(r1)
    lwz r0, 0x0(r9)
    stw r0, 0x54(r1)
    blt L_80039B1C
    lis r5, lbl_80225D50@ha
    lfs f2, lbl_80387380
    slwi r0, r8, 4
    addi r7, r5, lbl_80225D50@l
    stfs f2, 0x4c(r1)
    add r5, r7, r0
    lfsx f4, r7, r0
    lfs f3, 0x4(r5)
    lfs f2, 0x8(r5)
    stfs f4, 0x40(r1)
    stfs f3, 0x44(r1)
    stfs f2, 0x48(r1)
    L_80039B1C:
    lfs f2, lbl_80387370
    fcmpo cr0, f0, f2
    cror eq, lt, eq
    bne L_80039B30
    lfs f0, lbl_80387380
    L_80039B30:
    lfs f2, lbl_8038741C
    li r28, 0x0
    extsh r3, r3
    extsh r0, r4
    fadds f1, f2, f1
    lfs f2, 0x18(r1)
    stfs f0, 0x4c(r1)
    xoris r29, r3, 0x8000
    lfd f29, lbl_80387378
    xoris r31, r0, 0x8000
    fsubs f0, f2, f1
    stw r28, 0x3c(r1)
    lis r30, 0x4330
    stw r6, 0x38(r1)
    stfs f0, 0x18(r1)
    L_80039B6C:
    lwz r3, 0x38(r1)
    bl fn_8015F068
    fmr f28, f1
    lwz r3, 0x38(r1)
    bl fn_8015EFD0
    stw r29, 0x8c(r1)
    addi r3, r1, 0x10
    stw r30, 0x88(r1)
    lfd f0, 0x88(r1)
    stw r31, 0x84(r1)
    fsubs f2, f0, f29
    stw r30, 0x80(r1)
    lfd f0, 0x80(r1)
    fmadds f2, f1, f30, f2
    fsubs f0, f0, f29
    fnmsubs f2, f28, f31, f2
    fmadds f0, f28, f30, f0
    stfs f2, 0x10(r1)
    fmadds f0, f1, f31, f0
    stfs f0, 0x14(r1)
    bl fn_8016F89C
    lwz r3, 0x38(r1)
    addi r28, r28, 0x1
    cmpwi r28, 0x4
    addi r0, r3, 0x4000
    stw r0, 0x38(r1)
    blt L_80039B6C
    lwz r10, 0x0(r1)
    psq_l f31, -0x8(r10), 0, 0
    lfd f31, -0x10(r10)
    psq_l f30, -0x18(r10), 0, 0
    lfd f30, -0x20(r10)
    psq_l f29, -0x28(r10), 0, 0
    lfd f29, -0x30(r10)
    psq_l f28, -0x38(r10), 0, 0
    lfd f28, -0x40(r10)
    lwz r31, -0x44(r10)
    lwz r30, -0x48(r10)
    lwz r29, -0x4c(r10)
    lwz r0, 0x4(r10)
    lwz r28, -0x50(r10)
    mtlr r0
    mr r1, r10
    blr
}