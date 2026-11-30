#include "types.h"

extern M2C_UNK lbl_802BD060;
extern M2C_UNK lbl_802BD0B0;
extern M2C_UNK lbl_802BD0D8;
extern M2C_UNK lbl_80385468;
extern M2C_UNK lbl_8038546C;
extern M2C_UNK lbl_80385470;
extern M2C_UNK lbl_80385B00;
extern M2C_UNK lbl_80388888;
extern M2C_UNK lbl_8038888C;
extern M2C_UNK lbl_80388890;
extern M2C_UNK lbl_80388898;
extern M2C_UNK lbl_803888A0;
extern M2C_UNK lbl_803888A4;
extern M2C_UNK lbl_803888A8;
extern void fn_800134B4(void);
extern void fn_800135E8(void);
extern void fn_800139B8(void);
extern void fn_80015AFC(void);
extern void fn_8006F028(void);
extern void fn_8006F160(void);
extern void fn_80089F7C(void);
extern void fn_8008A798(void);
extern void fn_80160E14(void);

asm void fn_8009A438(void) {
    nofralloc
    clrlwi r11, r1, 28
    mr r12, r1
    subfic r11, r11, -0x130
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
    stmw r21, -0x7c(r12)
    lis r4, lbl_802BD060@ha
    lfs f1, lbl_80388888
    lfs f2, lbl_802BD060@l(r4)
    mr r31, r3
    lfs f3, lbl_803888A0
    addi r5, r1, 0x20
    lfs f0, lbl_803888A4
    li r4, -0x1
    fmuls f31, f3, f2
    stfs f1, 0x20(r1)
    lha r3, lbl_80385470
    stfs f1, 0x24(r1)
    stfs f1, 0x28(r1)
    stfs f0, 0x2c(r1)
    bl fn_80160E14
    lfs f0, 0x2c(r1)
    lis r4, lbl_802BD0B0@ha
    lis r3, lbl_802BD0D8@ha
    lfs f27, lbl_80388888
    fadds f31, f31, f0
    lfs f28, lbl_80388890
    lfd f29, lbl_80388898
    addi r28, r4, lbl_802BD0B0@l
    lfs f30, lbl_8038888C
    addi r29, r3, lbl_802BD0D8@l
    li r23, 0x0
    li r26, lbl_8038546C@l
    li r25, lbl_80385470@l
    li r24, lbl_80385468@l
    lis r27, 0x4330
    L_8009A4F4:
    li r22, 0x0
    L_8009A4F8:
    xoris r0, r22, 0x8000
    li r7, 0x0
    stw r0, 0xac(r1)
    addi r3, r1, 0x78
    lfs f0, 0x0(r28)
    addi r4, r1, 0x18
    stw r27, 0xa8(r1)
    addi r6, r1, 0x3c
    fadds f0, f30, f0
    lha r0, 0x0(r29)
    lfd f1, 0xa8(r1)
    li r5, 0x0
    sth r7, 0x1c(r1)
    fsubs f1, f1, f29
    stfs f27, 0x44(r1)
    fmadds f0, f28, f1, f0
    stfs f27, 0x3c(r1)
    stfs f27, 0x40(r1)
    sth r7, 0x18(r1)
    sth r7, 0x1a(r1)
    stfs f0, 0x44(r1)
    sth r0, 0x1c(r1)
    bl fn_800139B8
    lha r3, 0x0(r26)
    bl fn_8006F160
    mr r30, r3
    li r21, 0x0
    b L_8009A640
    L_8009A568:
    li r3, 0x2
    bl fn_80015AFC
    cmpwi r3, 0x6c
    bge L_8009A63C
    lfs f0, lbl_80388888
    mr r4, r21
    lha r3, 0x0(r26)
    addi r5, r1, 0x3c
    stfs f0, 0x30(r1)
    addi r6, r1, 0x18
    stfs f0, 0x34(r1)
    stfs f0, 0x38(r1)
    bl fn_8006F028
    addi r3, r1, 0x48
    addi r4, r1, 0x18
    addi r6, r1, 0x3c
    li r5, 0x2
    bl fn_800139B8
    addi r3, r1, 0x48
    addi r5, r1, 0x78
    mr r4, r3
    bl fn_800134B4
    addi r3, r1, 0x48
    addi r4, r1, 0x10
    addi r6, r1, 0x30
    li r5, 0x2
    bl fn_800135E8
    lfs f0, 0x38(r1)
    fcmpo cr0, f0, f31
    cror eq, lt, eq
    bne L_8009A63C
    bl fn_80089F7C
    lfs f0, lbl_803888A0
    lfs f2, lbl_80385B00
    fmuls f1, f0, f1
    lfs f0, 0x38(r1)
    fmadds f0, f2, f1, f0
    fcmpo cr0, f0, f31
    ble L_8009A63C
    li r3, 0x0
    li r0, -0x1
    stw r3, 0x8(r1)
    mr r3, r31
    lfs f1, lbl_803888A8
    addi r5, r1, 0x30
    stw r0, 0xc(r1)
    addi r6, r1, 0x10
    li r7, 0x2
    li r9, 0x26
    lha r4, 0x0(r24)
    li r10, 0x7d
    lha r8, 0x0(r25)
    bl fn_8008A798
    L_8009A63C:
    addi r21, r21, 0x1
    L_8009A640:
    cmpw r21, r30
    ble L_8009A568
    addi r22, r22, 0x1
    cmpwi r22, 0x2
    blt L_8009A4F8
    addi r23, r23, 0x1
    addi r25, r25, 0x2
    cmpwi r23, 0x2
    addi r24, r24, 0x2
    addi r26, r26, 0x2
    blt L_8009A4F4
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
    lmw r21, -0x7c(r10)
    lwz r0, 0x4(r10)
    mtlr r0
    mr r1, r10
    blr
}