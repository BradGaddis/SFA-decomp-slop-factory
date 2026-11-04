#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern void DCFlushRange(void);
extern void fn_8017528C(void);
extern void fn_80175298(void);
extern void fn_801818A4(void);

asm void fn_801658B0(void) {
    nofralloc
    stwu r1, -0x60(r1)
    mflr r0
    stw r0, 0x64(r1)
    stfd f31, 0x50(r1)
    psq_st f31, 0x58(r1), 0, 0
    stfd f30, 0x40(r1)
    psq_st f30, 0x48(r1), 0, 0
    stmw r23, 0x1c(r1)
    mr r23, r3
    mr r24, r4
    lbz r0, 0x66(r3)
    mr r25, r5
    mr r26, r6
    mr r27, r7
    clrlwi r0, r0, 30
    mr r28, r8
    cmpwi r0, 0x3
    mr r29, r9
    mr r30, r10
    li r31, 0x4
    bne L_80165908
    li r31, 0x2
    L_80165908:
    bl fn_8017528C
    stw r3, 0x0(r27)
    lhz r0, 0x64(r23)
    lbz r3, 0x67(r23)
    mullw r0, r31, r0
    lwz r4, 0x0(r27)
    mullw r0, r3, r0
    add r3, r4, r0
    bl fn_80175298
    bl fn_801818A4
    lhz r0, 0x64(r23)
    lwz r5, 0x60(r23)
    mulli r0, r0, 0x3
    lwz r4, 0x0(r27)
    mullw r3, r31, r0
    addi r0, r3, 0x3
    srwi. r3, r0, 2
    beq L_801659C8
    srwi. r0, r3, 3
    mtctr r0
    beq L_801659B0
    L_8016595C:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lwz r0, 0x4(r5)
    stw r0, 0x4(r4)
    lwz r0, 0x8(r5)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r5)
    stw r0, 0xc(r4)
    lwz r0, 0x10(r5)
    stw r0, 0x10(r4)
    lwz r0, 0x14(r5)
    stw r0, 0x14(r4)
    lwz r0, 0x18(r5)
    stw r0, 0x18(r4)
    lwz r0, 0x1c(r5)
    addi r5, r5, 0x20
    stw r0, 0x1c(r4)
    addi r4, r4, 0x20
    bdnz L_8016595C
    andi. r3, r3, 0x7
    beq L_801659C8
    L_801659B0:
    mtctr r3
    L_801659B4:
    lwz r0, 0x0(r5)
    addi r5, r5, 0x4
    stw r0, 0x0(r4)
    addi r4, r4, 0x4
    bdnz L_801659B4
    L_801659C8:
    cmpwi r31, 0x2
    bne L_80165B14
    lis r3, 0xa07
    mr r8, r26
    addi r0, r3, 0xa07
    mr r9, r25
    mtspr 917, r0
    mr r5, r24
    b L_80165B08
    L_801659EC:
    lhz r3, 0x64(r23)
    lbz r0, 0x67(r23)
    lwz r4, 0x0(r9)
    mullw. r0, r3, r0
    lwz r6, 0x60(r23)
    lwz r4, 0x60(r4)
    lwz r7, 0x0(r27)
    mr r3, r0
    beq L_80165AFC
    srwi. r0, r0, 2
    mtctr r0
    beq L_80165AC4
    L_80165A1C:
    psq_l f0, 0x0(r6), 1, 5
    psq_l f1, 0x0(r4), 1, 5
    psq_l f30, 0x0(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f30, f1, f0, f30
    psq_st f30, 0xc(r1), 1, 5
    lha r0, 0xc(r1)
    sth r0, 0x0(r7)
    psq_l f0, 0x2(r6), 1, 5
    psq_l f1, 0x2(r4), 1, 5
    psq_l f30, 0x2(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f30, f1, f0, f30
    psq_st f30, 0xc(r1), 1, 5
    lha r0, 0xc(r1)
    sth r0, 0x2(r7)
    psq_l f0, 0x4(r6), 1, 5
    psq_l f1, 0x4(r4), 1, 5
    psq_l f30, 0x4(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f30, f1, f0, f30
    psq_st f30, 0xc(r1), 1, 5
    lha r0, 0xc(r1)
    sth r0, 0x4(r7)
    psq_l f0, 0x6(r6), 1, 5
    psq_l f1, 0x6(r4), 1, 5
    psq_l f30, 0x6(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f30, f1, f0, f30
    psq_st f30, 0xc(r1), 1, 5
    addi r6, r6, 0x8
    addi r4, r4, 0x8
    lha r0, 0xc(r1)
    sth r0, 0x6(r7)
    addi r7, r7, 0x8
    bdnz L_80165A1C
    andi. r3, r3, 0x3
    beq L_80165AFC
    L_80165AC4:
    mtctr r3
    L_80165AC8:
    psq_l f0, 0x0(r6), 1, 5
    psq_l f1, 0x0(r4), 1, 5
    psq_l f30, 0x0(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f30, f1, f0, f30
    psq_st f30, 0xc(r1), 1, 5
    addi r6, r6, 0x2
    addi r4, r4, 0x2
    lha r0, 0xc(r1)
    sth r0, 0x0(r7)
    addi r7, r7, 0x2
    bdnz L_80165AC8
    L_80165AFC:
    subi r5, r5, 0x1
    addi r9, r9, 0x4
    addi r8, r8, 0x4
    L_80165B08:
    cmpwi r5, 0x0
    bne L_801659EC
    b L_80165D10
    L_80165B14:
    mr r8, r26
    mr r9, r25
    mr r5, r24
    b L_80165C18
    L_80165B24:
    lhz r3, 0x64(r23)
    lbz r0, 0x67(r23)
    lwz r4, 0x0(r9)
    mullw. r0, r3, r0
    lwz r6, 0x60(r23)
    lwz r4, 0x60(r4)
    lwz r7, 0x0(r27)
    mr r3, r0
    beq L_80165C0C
    srwi. r0, r0, 2
    mtctr r0
    beq L_80165BDC
    L_80165B54:
    lfs f1, 0x0(r4)
    lfs f0, 0x0(r6)
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x0(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x0(r7)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r6)
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x4(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x4(r7)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r6)
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x8(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x8(r7)
    lfs f1, 0xc(r4)
    addi r4, r4, 0x10
    lfs f0, 0xc(r6)
    addi r6, r6, 0x10
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0xc(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0xc(r7)
    addi r7, r7, 0x10
    bdnz L_80165B54
    andi. r3, r3, 0x3
    beq L_80165C0C
    L_80165BDC:
    mtctr r3
    L_80165BE0:
    lfs f1, 0x0(r4)
    addi r4, r4, 0x4
    lfs f0, 0x0(r6)
    addi r6, r6, 0x4
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x0(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x0(r7)
    addi r7, r7, 0x4
    bdnz L_80165BE0
    L_80165C0C:
    subi r5, r5, 0x1
    addi r9, r9, 0x4
    addi r8, r8, 0x4
    L_80165C18:
    cmpwi r5, 0x0
    bne L_80165B24
    cmplwi r29, 0x0
    beq L_80165D10
    lhz r3, 0x64(r23)
    mr r6, r29
    lbz r0, 0x67(r23)
    lwz r4, 0x60(r23)
    mullw. r0, r3, r0
    lwz r5, 0x0(r27)
    mr r3, r0
    beq L_80165D10
    srwi. r0, r0, 3
    mtctr r0
    beq L_80165CEC
    L_80165C54:
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x0(r6)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x4(r6)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r6)
    lfs f1, 0xc(r5)
    lfs f0, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0xc(r6)
    lfs f1, 0x10(r5)
    lfs f0, 0x10(r4)
    fsubs f0, f1, f0
    stfs f0, 0x10(r6)
    lfs f1, 0x14(r5)
    lfs f0, 0x14(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r6)
    lfs f1, 0x18(r5)
    lfs f0, 0x18(r4)
    fsubs f0, f1, f0
    stfs f0, 0x18(r6)
    lfs f1, 0x1c(r5)
    addi r5, r5, 0x20
    lfs f0, 0x1c(r4)
    addi r4, r4, 0x20
    fsubs f0, f1, f0
    stfs f0, 0x1c(r6)
    addi r6, r6, 0x20
    bdnz L_80165C54
    andi. r3, r3, 0x7
    beq L_80165D10
    L_80165CEC:
    mtctr r3
    L_80165CF0:
    lfs f1, 0x0(r5)
    addi r5, r5, 0x4
    lfs f0, 0x0(r4)
    addi r4, r4, 0x4
    fsubs f0, f1, f0
    stfs f0, 0x0(r6)
    addi r6, r6, 0x4
    bdnz L_80165CF0
    L_80165D10:
    lhz r0, 0x6c(r23)
    cmplwi r0, 0x0
    beq L_8016611C
    bl fn_8017528C
    stw r3, 0x0(r28)
    lhz r0, 0x6c(r23)
    lbz r3, 0x6f(r23)
    mullw r0, r31, r0
    lwz r4, 0x0(r28)
    mullw r0, r3, r0
    add r3, r4, r0
    bl fn_80175298
    bl fn_801818A4
    lhz r0, 0x6c(r23)
    lwz r5, 0x68(r23)
    mulli r0, r0, 0x3
    lwz r4, 0x0(r28)
    mullw r3, r31, r0
    addi r0, r3, 0x3
    srwi. r0, r0, 2
    mr r3, r0
    beq L_80165DE0
    srwi. r0, r0, 3
    mtctr r0
    beq L_80165DC8
    L_80165D74:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lwz r0, 0x4(r5)
    stw r0, 0x4(r4)
    lwz r0, 0x8(r5)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r5)
    stw r0, 0xc(r4)
    lwz r0, 0x10(r5)
    stw r0, 0x10(r4)
    lwz r0, 0x14(r5)
    stw r0, 0x14(r4)
    lwz r0, 0x18(r5)
    stw r0, 0x18(r4)
    lwz r0, 0x1c(r5)
    addi r5, r5, 0x20
    stw r0, 0x1c(r4)
    addi r4, r4, 0x20
    bdnz L_80165D74
    andi. r3, r3, 0x7
    beq L_80165DE0
    L_80165DC8:
    mtctr r3
    L_80165DCC:
    lwz r0, 0x0(r5)
    addi r5, r5, 0x4
    stw r0, 0x0(r4)
    addi r4, r4, 0x4
    bdnz L_80165DCC
    L_80165DE0:
    cmpwi r31, 0x2
    bne L_80165F20
    mr r8, r26
    mr r9, r25
    mr r5, r24
    b L_80165F14
    L_80165DF8:
    lhz r3, 0x6c(r23)
    lbz r0, 0x6f(r23)
    lwz r4, 0x0(r9)
    mullw. r0, r3, r0
    lwz r6, 0x68(r23)
    lwz r4, 0x68(r4)
    lwz r7, 0x0(r28)
    mr r3, r0
    beq L_80165F08
    srwi. r0, r0, 2
    mtctr r0
    beq L_80165ED0
    L_80165E28:
    psq_l f0, 0x0(r6), 1, 5
    psq_l f1, 0x0(r4), 1, 5
    psq_l f31, 0x0(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f31, f1, f0, f31
    psq_st f31, 0x8(r1), 1, 5
    lha r0, 0x8(r1)
    sth r0, 0x0(r7)
    psq_l f0, 0x2(r6), 1, 5
    psq_l f1, 0x2(r4), 1, 5
    psq_l f31, 0x2(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f31, f1, f0, f31
    psq_st f31, 0x8(r1), 1, 5
    lha r0, 0x8(r1)
    sth r0, 0x2(r7)
    psq_l f0, 0x4(r6), 1, 5
    psq_l f1, 0x4(r4), 1, 5
    psq_l f31, 0x4(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f31, f1, f0, f31
    psq_st f31, 0x8(r1), 1, 5
    lha r0, 0x8(r1)
    sth r0, 0x4(r7)
    psq_l f0, 0x6(r6), 1, 5
    psq_l f1, 0x6(r4), 1, 5
    psq_l f31, 0x6(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f31, f1, f0, f31
    psq_st f31, 0x8(r1), 1, 5
    addi r6, r6, 0x8
    addi r4, r4, 0x8
    lha r0, 0x8(r1)
    sth r0, 0x6(r7)
    addi r7, r7, 0x8
    bdnz L_80165E28
    andi. r3, r3, 0x3
    beq L_80165F08
    L_80165ED0:
    mtctr r3
    L_80165ED4:
    psq_l f0, 0x0(r6), 1, 5
    psq_l f1, 0x0(r4), 1, 5
    psq_l f31, 0x0(r7), 1, 5
    fsubs f0, f1, f0
    lfs f1, 0x0(r8)
    fmadds f31, f1, f0, f31
    psq_st f31, 0x8(r1), 1, 5
    addi r6, r6, 0x2
    addi r4, r4, 0x2
    lha r0, 0x8(r1)
    sth r0, 0x0(r7)
    addi r7, r7, 0x2
    bdnz L_80165ED4
    L_80165F08:
    subi r5, r5, 0x1
    addi r9, r9, 0x4
    addi r8, r8, 0x4
    L_80165F14:
    cmpwi r5, 0x0
    bne L_80165DF8
    b L_8016611C
    L_80165F20:
    mr r8, r26
    mr r9, r25
    mr r5, r24
    b L_80166024
    L_80165F30:
    lhz r3, 0x6c(r23)
    lbz r0, 0x6f(r23)
    lwz r4, 0x0(r9)
    mullw. r0, r3, r0
    lwz r6, 0x68(r23)
    lwz r4, 0x68(r4)
    lwz r7, 0x0(r28)
    mr r3, r0
    beq L_80166018
    srwi. r0, r0, 2
    mtctr r0
    beq L_80165FE8
    L_80165F60:
    lfs f1, 0x0(r4)
    lfs f0, 0x0(r6)
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x0(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x0(r7)
    lfs f1, 0x4(r4)
    lfs f0, 0x4(r6)
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x4(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x4(r7)
    lfs f1, 0x8(r4)
    lfs f0, 0x8(r6)
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x8(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x8(r7)
    lfs f1, 0xc(r4)
    addi r4, r4, 0x10
    lfs f0, 0xc(r6)
    addi r6, r6, 0x10
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0xc(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0xc(r7)
    addi r7, r7, 0x10
    bdnz L_80165F60
    andi. r3, r3, 0x3
    beq L_80166018
    L_80165FE8:
    mtctr r3
    L_80165FEC:
    lfs f1, 0x0(r4)
    addi r4, r4, 0x4
    lfs f0, 0x0(r6)
    addi r6, r6, 0x4
    lfs f2, 0x0(r8)
    fsubs f1, f1, f0
    lfs f0, 0x0(r7)
    fmadds f0, f2, f1, f0
    stfs f0, 0x0(r7)
    addi r7, r7, 0x4
    bdnz L_80165FEC
    L_80166018:
    subi r5, r5, 0x1
    addi r9, r9, 0x4
    addi r8, r8, 0x4
    L_80166024:
    cmpwi r5, 0x0
    bne L_80165F30
    cmplwi r30, 0x0
    beq L_8016611C
    lhz r3, 0x6c(r23)
    mr r6, r30
    lbz r0, 0x6f(r23)
    lwz r4, 0x68(r23)
    mullw. r0, r3, r0
    lwz r5, 0x0(r28)
    mr r3, r0
    beq L_8016611C
    srwi. r0, r0, 3
    mtctr r0
    beq L_801660F8
    L_80166060:
    lfs f1, 0x0(r5)
    lfs f0, 0x0(r4)
    fsubs f0, f1, f0
    stfs f0, 0x0(r6)
    lfs f1, 0x4(r5)
    lfs f0, 0x4(r4)
    fsubs f0, f1, f0
    stfs f0, 0x4(r6)
    lfs f1, 0x8(r5)
    lfs f0, 0x8(r4)
    fsubs f0, f1, f0
    stfs f0, 0x8(r6)
    lfs f1, 0xc(r5)
    lfs f0, 0xc(r4)
    fsubs f0, f1, f0
    stfs f0, 0xc(r6)
    lfs f1, 0x10(r5)
    lfs f0, 0x10(r4)
    fsubs f0, f1, f0
    stfs f0, 0x10(r6)
    lfs f1, 0x14(r5)
    lfs f0, 0x14(r4)
    fsubs f0, f1, f0
    stfs f0, 0x14(r6)
    lfs f1, 0x18(r5)
    lfs f0, 0x18(r4)
    fsubs f0, f1, f0
    stfs f0, 0x18(r6)
    lfs f1, 0x1c(r5)
    addi r5, r5, 0x20
    lfs f0, 0x1c(r4)
    addi r4, r4, 0x20
    fsubs f0, f1, f0
    stfs f0, 0x1c(r6)
    addi r6, r6, 0x20
    bdnz L_80166060
    andi. r3, r3, 0x7
    beq L_8016611C
    L_801660F8:
    mtctr r3
    L_801660FC:
    lfs f1, 0x0(r5)
    addi r5, r5, 0x4
    lfs f0, 0x0(r4)
    addi r4, r4, 0x4
    fsubs f0, f1, f0
    stfs f0, 0x0(r6)
    addi r6, r6, 0x4
    bdnz L_801660FC
    L_8016611C:
    lhz r0, 0x64(r23)
    lwz r3, 0x0(r27)
    mulli r0, r0, 0x3
    mullw r4, r31, r0
    bl DCFlushRange
    lhz r0, 0x6c(r23)
    lwz r3, 0x0(r28)
    mulli r0, r0, 0x3
    mullw r4, r31, r0
    bl DCFlushRange
    psq_l f31, 0x58(r1), 0, 0
    lfd f31, 0x50(r1)
    psq_l f30, 0x48(r1), 0, 0
    lfd f30, 0x40(r1)
    lmw r23, 0x1c(r1)
    lwz r0, 0x64(r1)
    mtlr r0
    addi r1, r1, 0x60
    blr
}
