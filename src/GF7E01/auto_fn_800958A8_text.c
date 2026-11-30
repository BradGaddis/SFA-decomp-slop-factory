#include "types.h"

extern M2C_UNK lbl_8022F2E8;
extern M2C_UNK lbl_8022F2F8;
extern M2C_UNK lbl_802CD6D0;
extern M2C_UNK lbl_80385190;
extern M2C_UNK lbl_80388660;
extern M2C_UNK lbl_80388664;
extern M2C_UNK lbl_80388668;
extern M2C_UNK lbl_80388670;
extern M2C_UNK lbl_80388674;
extern M2C_UNK lbl_80388678;
extern void fn_800131C4(void);
extern void fn_80013454(void);
extern void fn_800134B4(void);
extern void fn_800139B8(void);
extern void fn_80016D70(void);
extern void fn_8015F1BC(void);

asm void fn_800958A8(void) {
    nofralloc
    stwu r1, -0xa0(r1)
    mflr r0
    stw r0, 0xa4(r1)
    stfd f31, 0x90(r1)
    psq_st f31, 0x98(r1), 0, 0
    stfd f30, 0x80(r1)
    psq_st f30, 0x88(r1), 0, 0
    stfd f29, 0x70(r1)
    psq_st f29, 0x78(r1), 0, 0
    stfd f28, 0x60(r1)
    psq_st f28, 0x68(r1), 0, 0
    stmw r23, 0x3c(r1)
    fmr f29, f1
    lfs f0, lbl_80388670
    lis r5, lbl_802CD6D0@ha
    fmr f30, f2
    mr r29, r4
    fcmpo cr0, f29, f0
    addi r31, r5, lbl_802CD6D0@l
    cror eq, lt, eq
    beq L_80095BCC
    cmpwi r3, 0x0
    blt L_8009590C
    cmpwi r3, 0xf
    blt L_80095910
    L_8009590C:
    li r3, 0x0
    L_80095910:
    lwz r25, lbl_80385190
    lis r4, lbl_8022F2F8@ha
    lfs f2, 0x24(r29)
    mulli r5, r3, 0xd4
    lfs f3, 0x2c(r29)
    addi r3, r4, lbl_8022F2F8@l
    lha r0, 0xc(r25)
    add r30, r3, r5
    sth r0, 0x8(r1)
    lfs f1, 0x0(r25)
    lfs f0, 0x8(r25)
    fsubs f1, f1, f2
    fsubs f2, f0, f3
    bl fn_8015F1BC
    lha r5, 0xe(r25)
    extsh r3, r3
    subf r3, r5, r3
    extsh r0, r3
    cmpwi r0, -0x4000
    bge L_80095968
    li r3, -0x4000
    b L_80095974
    L_80095968:
    cmpwi r0, 0x4000
    ble L_80095974
    li r3, 0x4000
    L_80095974:
    lfs f1, lbl_80388660
    extsh r0, r3
    lfs f0, 0x30(r25)
    lis r8, 0x4330
    xoris r4, r0, 0x8000
    xoris r7, r5, 0x8000
    fmuls f1, f1, f0
    stw r4, 0x24(r1)
    lfs f0, lbl_80388664
    li r0, 0x0
    stw r8, 0x20(r1)
    addi r3, r31, 0x2c0
    stw r7, 0x2c(r1)
    fnmsubs f1, f1, f1, f0
    lfd f3, lbl_80388668
    addi r4, r30, 0xc0
    stw r8, 0x28(r1)
    li r5, 0x4
    lfd f2, 0x20(r1)
    lfd f0, 0x28(r1)
    li r6, 0x0
    fsubs f2, f2, f3
    sth r0, 0xc(r1)
    fsubs f0, f0, f3
    fmadds f0, f2, f1, f0
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    sth r0, 0xa(r1)
    bl fn_800139B8
    addi r3, r31, 0x290
    addi r4, r30, 0xc0
    li r5, 0x4
    li r6, 0x0
    bl fn_800139B8
    lwz r5, lbl_80385190
    addi r3, r1, 0x10
    addi r4, r30, 0xb4
    addi r5, r5, 0x2c
    bl fn_800131C4
    lha r3, 0xc6(r30)
    cmpwi r3, 0x0
    beq L_80095A2C
    fmr f1, f29
    mr r4, r29
    bl fn_80016D70
    L_80095A2C:
    lfs f1, lbl_80388678
    lis r3, lbl_8022F2E8@ha
    lfs f0, 0x2c(r29)
    addi r26, r31, 0x260
    mr r25, r26
    lfs f2, lbl_80388674
    fmuls f0, f1, f0
    lfs f1, 0x24(r29)
    lha r4, 0xc8(r30)
    addi r0, r3, lbl_8022F2E8@l
    lfs f31, lbl_80388670
    mr r28, r30
    fmsubs f0, f2, f1, f0
    slwi r3, r4, 3
    add r3, r0, r3
    mr r27, r30
    li r23, 0x0
    addi r26, r26, 0x24
    fctiwz f0, f0
    stfd f0, 0x30(r1)
    lwz r0, 0x34(r1)
    mulli r0, r0, 0xb
    clrlslwi r0, r0, 30, 1
    lhax r24, r3, r0
    L_80095A8C:
    lfs f1, 0x78(r30)
    fcmpo cr0, f1, f31
    ble L_80095BB4
    lfs f0, lbl_80388664
    fcmpo cr0, f1, f0
    bge L_80095AAC
    fmr f28, f30
    b L_80095AB0
    L_80095AAC:
    fmr f28, f29
    L_80095AB0:
    lfs f0, lbl_80388670
    fcmpo cr0, f28, f0
    ble L_80095BB4
    mr r6, r28
    addi r3, r31, 0x260
    addi r4, r1, 0x8
    li r5, 0x4
    bl fn_800139B8
    addi r6, r31, 0x260
    lfs f1, 0x78(r30)
    lfs f0, 0x0(r6)
    mr r3, r6
    mr r5, r3
    addi r4, r31, 0x290
    fmuls f0, f0, f1
    stfs f0, 0x0(r6)
    lfs f0, 0x4(r6)
    fmuls f0, f0, f1
    stfs f0, 0x4(r6)
    lfs f0, 0x8(r6)
    fmuls f0, f0, f1
    stfs f0, 0x8(r6)
    lfs f0, 0xc(r6)
    fmuls f0, f0, f1
    stfs f0, 0xc(r6)
    lfs f0, 0x10(r6)
    fmuls f0, f0, f1
    stfs f0, 0x10(r6)
    lfs f0, 0x14(r6)
    fmuls f0, f0, f1
    stfs f0, 0x14(r6)
    lfs f0, 0x18(r6)
    fmuls f0, f0, f1
    stfs f0, 0x18(r6)
    lfs f0, 0x1c(r6)
    fmuls f0, f0, f1
    stfs f0, 0x1c(r6)
    lfs f0, 0x20(r6)
    fmuls f0, f0, f1
    stfs f0, 0x20(r6)
    bl fn_800134B4
    mr r3, r26
    mr r4, r26
    mr r5, r29
    bl fn_80013454
    lha r3, 0xa0(r27)
    extsh. r0, r3
    beq L_80095B74
    mr r24, r3
    L_80095B74:
    lfs f2, 0x0(r26)
    fmr f1, f28
    lfs f0, 0x10(r1)
    mr r3, r24
    lfs f4, 0x28(r25)
    addi r4, r31, 0x260
    lfs f3, 0x14(r1)
    fadds f5, f2, f0
    lfs f2, 0x2c(r25)
    lfs f0, 0x18(r1)
    fadds f3, f4, f3
    fadds f0, f2, f0
    stfs f5, 0x0(r26)
    stfs f3, 0x28(r25)
    stfs f0, 0x2c(r25)
    bl fn_80016D70
    L_80095BB4:
    addi r23, r23, 0x1
    addi r28, r28, 0xc
    cmpwi r23, 0xa
    addi r27, r27, 0x2
    addi r30, r30, 0x4
    blt L_80095A8C
    L_80095BCC:
    psq_l f31, 0x98(r1), 0, 0
    lfd f31, 0x90(r1)
    psq_l f30, 0x88(r1), 0, 0
    lfd f30, 0x80(r1)
    psq_l f29, 0x78(r1), 0, 0
    lfd f29, 0x70(r1)
    psq_l f28, 0x68(r1), 0, 0
    lfd f28, 0x60(r1)
    lmw r23, 0x3c(r1)
    lwz r0, 0xa4(r1)
    mtlr r0
    addi r1, r1, 0xa0
    blr
}