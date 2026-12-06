#include "types.h"

extern void fn_800131C4(void);
extern void fn_80013454(void);
extern u8 lbl_802B86A8;
extern u8 lbl_802B86D8;
extern u8 lbl_80385DA4;
extern u8 lbl_80387DA4;
extern u8 lbl_80387DB0;
extern u8 lbl_80387DC8;
extern u8 lbl_80387DD8;

asm void fn_80060578(void) {
    nofralloc
    stwu r1, -0xb0(r1)
    mflr r0
    stw r0, 0xb4(r1)
    stfd f31, 0xa0(r1)
    psq_st f31, 0xa8(r1), 0, 0
    stfd f30, 0x90(r1)
    psq_st f30, 0x98(r1), 0, 0
    stmw r16, 0x50(r1)
    mr r31, r5
    li r0, -0x1
    lis r5, lbl_802B86A8@ha
    stw r0, 0x0(r31)
    mr r16, r3
    fmr f30, f1
    addi r26, r5, lbl_802B86A8@l
    lfs f4, 0x34(r3)
    lfs f3, 0x28(r26)
    mr r30, r4
    fadds f3, f4, f3
    fcmpo cr0, f3, f30
    cror eq, lt, eq
    bne L_800605D4
    b L_80060A14
L_800605D4:
    lha r0, lbl_80385DA4
    lfs f4, 0x0(r30)
    lfs f3, 0x4(r30)
    cmpwi r0, 0x0
    lfs f1, 0x8(r30)
    stfs f4, 0x20(r1)
    stfs f3, 0x24(r1)
    stfs f1, 0x28(r1)
    beq L_8006060C
    lis r4, lbl_802B86D8@ha
    addi r3, r1, 0x20
    addi r5, r4, lbl_802B86D8@l
    mr r4, r3
    bl fn_80013454
L_8006060C:
    lfs f3, 0x28(r1)
    lfs f5, 0x2c(r16)
    fcmpo cr0, f3, f5
    blt L_80060644
    lfs f1, 0x38(r16)
    fcmpo cr0, f3, f1
    bgt L_80060644
    lfs f4, 0x20(r1)
    lfs f7, 0x24(r16)
    fcmpo cr0, f4, f7
    blt L_80060644
    lfs f1, 0x30(r16)
    fcmpo cr0, f4, f1
    ble L_8006064C
L_80060644:
    fmr f1, f30
    b L_80060A14
L_8006064C:
    fsubs f3, f3, f5
    lfs f6, 0x14(r16)
    lfs f5, 0x24(r1)
    fsubs f1, f4, f7
    lfs f4, 0x28(r16)
    fmuls f6, f6, f3
    lfs f3, 0xc(r16)
    fsubs f4, f5, f4
    lfs f5, 0x10(r16)
    fctiwz f6, f6
    fmuls f4, f5, f4
    fmuls f1, f3, f1
    stfd f6, 0x30(r1)
    fctiwz f3, f4
    fctiwz f1, f1
    lwz r23, 0x34(r1)
    stfd f3, 0x38(r1)
    cmpwi r23, 0x0
    stfd f1, 0x40(r1)
    lwz r22, 0x3c(r1)
    lwz r21, 0x44(r1)
    blt L_800606C4
    lha r0, 0x1c(r16)
    cmpw r23, r0
    bge L_800606C4
    cmpwi r21, 0x0
    blt L_800606C4
    lha r0, 0x18(r16)
    cmpw r21, r0
    blt L_800606CC
L_800606C4:
    fmr f1, f30
    b L_80060A14
L_800606CC:
    cmpwi r22, 0x0
    bge L_800606DC
    fmr f1, f30
    b L_80060A14
L_800606DC:
    lha r3, 0x1a(r16)
    cmpw r22, r3
    blt L_800606EC
    subi r22, r3, 0x1
L_800606EC:
    lwz r25, 0x4c(r16)
    lwz r24, 0x58(r16)
    lwz r29, 0x50(r16)
    lfs f31, lbl_80387DB0
    lwz r27, 0x54(r16)
    lha r28, 0x18(r16)
    lha r17, 0x1c(r16)
    b L_800609FC
L_8006070C:
    mullw r0, r22, r17
    add r0, r23, r0
    mullw r0, r28, r0
    add r0, r21, r0
    slwi r0, r0, 2
    add r3, r27, r0
    lwz r19, 0x0(r3)
    lwz r18, 0x4(r3)
    b L_800609F0
L_80060730:
    lha r20, 0x0(r19)
    slwi r0, r20, 4
    add r3, r29, r0
    lha r4, 0x0(r3)
    cmpwi r4, 0x0
    ble L_8006075C
    subi r0, r4, 0x1
    mulli r0, r0, 0x6
    add r4, r24, r0
    psq_l f1, 0x2(r4), 0, 6
    b L_80060770
L_8006075C:
    addi r0, r4, 0x1
    mulli r0, r0, 0x6
    subf r4, r0, r24
    psq_l f1, 0x2(r4), 0, 6
    fneg f1, f1
L_80060770:
    fcmpo cr0, f1, f31
    ble L_800609EC
    lha r0, 0xa(r3)
    lfs f7, 0x20(r1)
    mulli r0, r0, 0xc
    lfs f5, 0x28(r1)
    add r16, r25, r0
    lfs f3, 0x0(r16)
    lfs f1, 0x8(r16)
    fsubs f6, f3, f7
    fsubs f3, f1, f5
    psq_l f4, 0x9(r3), 0, 2
    lfs f1, lbl_80387DA4
    fcmpo cr0, f4, f1
    cror eq, lt, eq
    beq L_800607C8
    fmuls f3, f3, f3
    fmuls f1, f4, f4
    fmadds f3, f6, f6, f3
    fcmpo cr0, f3, f1
    cror eq, lt, eq
    bne L_800609EC
L_800607C8:
    lfs f1, lbl_80387DA4
    fcmpo cr0, f4, f1
    cror eq, lt, eq
    beq L_800607F4
    lfs f1, 0x4(r16)
    lfs f3, 0x28(r26)
    fadds f1, f1, f4
    fadds f1, f3, f1
    fcmpo cr0, f1, f30
    cror eq, gt, eq
    bne L_800609EC
L_800607F4:
    lha r0, 0xc(r3)
    lfs f11, 0x0(r16)
    mulli r0, r0, 0xc
    lfs f12, 0x8(r16)
    fsubs f3, f7, f11
    lfs f6, lbl_80387DD8
    fsubs f1, f5, f12
    add r4, r25, r0
    lfs f4, 0x0(r4)
    lfs f8, 0x8(r4)
    fsubs f9, f4, f11
    fsubs f10, f8, f12
    fmuls f1, f9, f1
    fmsubs f1, f10, f3, f1
    fcmpo cr0, f1, f6
    cror eq, gt, eq
    bne L_800609EC
    lha r0, 0xe(r3)
    fsubs f1, f5, f8
    fsubs f3, f7, f4
    mulli r0, r0, 0xc
    add r4, r25, r0
    lfs f9, 0x0(r4)
    lfs f10, 0x8(r4)
    fsubs f4, f9, f4
    fsubs f8, f10, f8
    fmuls f1, f4, f1
    fmsubs f1, f8, f3, f1
    fcmpo cr0, f1, f6
    cror eq, gt, eq
    bne L_800609EC
    fsubs f3, f11, f9
    fsubs f1, f5, f10
    fsubs f5, f12, f10
    fsubs f4, f7, f9
    fmuls f1, f3, f1
    fmsubs f1, f5, f4, f1
    fcmpo cr0, f1, f6
    cror eq, gt, eq
    bne L_800609EC
    lha r3, 0x0(r3)
    cmpwi r3, 0x0
    ble L_800608C0
    subi r0, r3, 0x1
    mulli r0, r0, 0x6
    add r3, r24, r0
    psq_l f0, 0x0(r3), 0, 6
    psq_l f2, 0x4(r3), 0, 6
    psq_st f0, 0x14(r1), 0, 0
    stfs f2, 0x1c(r1)
    b L_800608E4
L_800608C0:
    addi r0, r3, 0x1
    mulli r0, r0, 0x6
    subf r3, r0, r24
    psq_l f0, 0x0(r3), 0, 6
    psq_l f2, 0x4(r3), 0, 6
    ps_neg f0, f0
    fneg f2, f2
    psq_st f0, 0x14(r1), 0, 0
    stfs f2, 0x1c(r1)
L_800608E4:
    lha r0, lbl_80385DA4
    cmpwi r0, 0x0
    beq L_80060904
    lis r4, lbl_802B86A8@ha
    addi r3, r1, 0x14
    addi r5, r4, lbl_802B86A8@l
    mr r4, r3
    bl fn_800131C4
L_80060904:
    lfs f3, 0x18(r1)
    lfd f1, lbl_80387DC8
    fabs f3, f3
    fcmpo cr0, f3, f1
    bge L_80060958
    lfs f1, 0x0(r16)
    lha r0, lbl_80385DA4
    stfs f1, 0x8(r1)
    cmpwi r0, 0x0
    lfs f1, 0x4(r16)
    stfs f1, 0xc(r1)
    lfs f1, 0x8(r16)
    stfs f1, 0x10(r1)
    beq L_80060950
    lis r4, lbl_802B86A8@ha
    addi r3, r1, 0x8
    addi r5, r4, lbl_802B86A8@l
    mr r4, r3
    bl fn_80013454
L_80060950:
    lfs f3, 0xc(r1)
    b L_800609CC
L_80060958:
    lfs f1, 0x0(r16)
    lha r0, lbl_80385DA4
    stfs f1, 0x8(r1)
    cmpwi r0, 0x0
    lfs f1, 0x4(r16)
    stfs f1, 0xc(r1)
    lfs f1, 0x8(r16)
    stfs f1, 0x10(r1)
    beq L_80060990
    lis r4, lbl_802B86A8@ha
    addi r3, r1, 0x8
    addi r5, r4, lbl_802B86A8@l
    mr r4, r3
    bl fn_80013454
L_80060990:
    lfs f3, 0x18(r1)
    lfs f1, 0x14(r1)
    fres f9, f3
    lfs f8, 0x1c(r1)
    lfs f4, 0x8(r1)
    lfs f3, 0x0(r30)
    lfs f7, 0x10(r1)
    lfs f6, 0x8(r30)
    fmuls f5, f1, f9
    lfs f1, 0xc(r1)
    fsubs f3, f4, f3
    fmuls f8, f8, f9
    fsubs f4, f7, f6
    fmadds f1, f5, f3, f1
    fmadds f3, f8, f4, f1
L_800609CC:
    lfs f1, 0x4(r30)
    fcmpo cr0, f3, f1
    cror eq, lt, eq
    bne L_800609EC
    fcmpo cr0, f3, f30
    ble L_800609EC
    stw r20, 0x0(r31)
    fmr f30, f3
L_800609EC:
    addi r19, r19, 0x2
L_800609F0:
    cmplw r19, r18
    bne L_80060730
    subi r22, r22, 0x1
L_800609FC:
    cmpwi r22, 0x0
    blt L_80060A10
    lwz r0, 0x0(r31)
    cmpwi r0, 0x0
    blt L_8006070C
L_80060A10:
    fmr f1, f30
L_80060A14:
    psq_l f31, 0xa8(r1), 0, 0
    lfd f31, 0xa0(r1)
    psq_l f30, 0x98(r1), 0, 0
    lfd f30, 0x90(r1)
    lmw r16, 0x50(r1)
    lwz r0, 0xb4(r1)
    mtlr r0
    addi r1, r1, 0xb0
    blr
}
