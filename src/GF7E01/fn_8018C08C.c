#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 s10y_d_fn_8018BCEC[];
extern u8 s10y_d_lbl_80215F20[];
extern u8 s10y_d_lbl_802FD048[];
extern u8 s10y_d_lbl_80301848[];
extern u8 s10y_d_lbl_80301C48[];
extern u8 s10y_d_lbl_80305948[];
extern u8 s10y_d_lbl_80385A48[];
extern u8 s10y_d_lbl_8038AFC8[];
extern u8 s10y_d_lbl_8038AFCC[];
extern u8 s10y_d_lbl_8038AFD0[];
extern u8 s10y_d_lbl_8038AFD8[];
extern u8 s10y_d_lbl_8038AFDC[];
extern u8 s10y_d_lbl_8038AFE0[];
extern u8 s10y_d_lbl_8038AFE8[];
extern u8 s10y_d_lbl_8038AFEC[];
extern u8 s10y_d_lbl_8038AFF0[];
extern u8 s10y_d_lbl_8038AFF4[];
extern u8 s10y_d_lbl_8038AFF8[];
extern u8 s10y_d_lbl_8038AFFC[];
extern u8 s10y_d_lbl_8038B000[];
extern u8 s10y_d_lbl_8038B004[];
extern u8 s10y_d_lbl_8038B008[];
extern u8 s10y_d_lbl_8038B010[];
extern u8 s10y_d_lbl_8038B014[];
extern u8 s10y_d_lbl_8038B018[];
extern void OSDisableInterrupts(void);
extern void OSRestoreInterrupts(void);
extern void fn_80146244(void);
extern void fn_80148814(void);
extern void fn_80148980(void);
extern void fn_80148A90(void);
extern void fn_80148B34(void);
extern void fn_80148BCC(void);
extern void fn_80148C64(void);
extern void fn_8018A130(void);
extern void fn_8018B630(void);
extern void fn_8018BE88(void);
extern void fn_8018CCD4(void);
extern void fn_8018CE8C(void);
extern void fn_80191B34(void);
extern void fn_80194294(void);
extern void fn_8019436C(void);
extern void fn_801FFD40(void);

asm void fn_8018C08C(void) {
    nofralloc
    stwu r1, -0x1b0(r1)
    mflr r0
    stw r0, 0x1b4(r1)
    stfd f31, 0x1a0(r1)
    psq_st f31, 0x1a8(r1), 0, 0
    stmw r14, 0x158(r1)
    mr r24, r3
    lis r10, s10y_d_lbl_80305948@ha
    mr r25, r4
    lis r3, s10y_d_lbl_80301848@ha
    addi r11, r3, s10y_d_lbl_80301848@l
    lis r4, s10y_d_lbl_80215F20@ha
    clrlslwi r3, r24, 16, 10
    addi r0, r10, s10y_d_lbl_80305948@l
    add r3, r0, r3
    clrlslwi r19, r25, 16, 2
    fmr f31, f1
    li r0, 0x20
    mr r26, r5
    mr r27, r6
    mr r28, r7
    mr r22, r8
    mr r29, r9
    addi r23, r4, s10y_d_lbl_80215F20@l
    lwzx r30, r3, r19
    li r18, 0x0
    mtctr r0
    L_8018C0F8:
    lwz r0, 0x0(r11)
    cmplwi r0, 0x0
    bne L_8018C108
    b L_8018C1A8
    L_8018C108:
    lwzu r0, 0x4(r11)
    addi r18, r18, 0x1
    cmplwi r0, 0x0
    bne L_8018C11C
    b L_8018C1A8
    L_8018C11C:
    lwzu r0, 0x4(r11)
    addi r18, r18, 0x1
    cmplwi r0, 0x0
    bne L_8018C130
    b L_8018C1A8
    L_8018C130:
    lwzu r0, 0x4(r11)
    addi r18, r18, 0x1
    cmplwi r0, 0x0
    bne L_8018C144
    b L_8018C1A8
    L_8018C144:
    lwzu r0, 0x4(r11)
    addi r18, r18, 0x1
    cmplwi r0, 0x0
    bne L_8018C158
    b L_8018C1A8
    L_8018C158:
    lwzu r0, 0x4(r11)
    addi r18, r18, 0x1
    cmplwi r0, 0x0
    bne L_8018C16C
    b L_8018C1A8
    L_8018C16C:
    lwzu r0, 0x4(r11)
    addi r18, r18, 0x1
    cmplwi r0, 0x0
    bne L_8018C180
    b L_8018C1A8
    L_8018C180:
    lwzu r0, 0x4(r11)
    addi r18, r18, 0x1
    cmplwi r0, 0x0
    bne L_8018C194
    b L_8018C1A8
    L_8018C194:
    addi r11, r11, 0x4
    addi r18, r18, 0x1
    bdnz L_8018C0F8
    lis r3, 0x8000
    addi r18, r3, 0x12
    L_8018C1A8:
    cmpwi r18, 0x0
    mr r31, r18
    bge L_8018C1DC
    mr r3, r24
    mr r4, r25
    addi r5, r1, 0x74
    bl fn_8018B630
    mr r3, r28
    addi r4, r1, 0x74
    li r5, 0x0
    bl fn_8019436C
    mr r3, r18
    b L_8018CCB8
    L_8018C1DC:
    stw r18, 0x0(r28)
    lis r3, s10y_d_lbl_80305948@ha
    li r5, 0x0
    clrlslwi r4, r24, 16, 10
    sth r25, 0x4(r28)
    addi r0, r3, s10y_d_lbl_80305948@l
    add r17, r0, r4
    clrlwi r15, r25, 16
    sth r24, 0x6(r28)
    clrlwi r20, r24, 16
    stw r5, 0xc(r28)
    stfs f31, 0x10(r28)
    sth r26, 0x14(r28)
    sth r27, 0x1c(r28)
    lwzx r3, r17, r19
    lha r0, 0xa(r3)
    stw r0, 0x18(r28)
    lwzx r3, r17, r19
    lbz r0, 0x2a(r3)
    extsb r0, r0
    sth r0, 0x1e(r28)
    lwzx r3, r17, r19
    lbz r0, 0x41(r3)
    extsb r0, r0
    stw r0, 0x20(r28)
    lbz r3, 0x39(r30)
    cmplwi r3, 0x7f
    beq L_8018C298
    lfs f0, s10y_d_lbl_8038AFC8@l(r0)
    fmuls f0, f0, f31
    fctiwz f0, f0
    stfd f0, 0x120(r1)
    lwz r0, 0x124(r1)
    extsb r0, r0
    cmpw r0, r3
    ble L_8018C298
    mr r3, r24
    mr r4, r25
    addi r5, r1, 0x68
    bl fn_8018B630
    mr r3, r28
    addi r4, r1, 0x68
    li r5, 0x0
    bl fn_8019436C
    lis r3, 0x8000
    addi r3, r3, 0x16
    b L_8018CCB8
    L_8018C298:
    lbz r3, 0x38(r30)
    cmplwi r3, 0x0
    beq L_8018C2F0
    lfs f0, s10y_d_lbl_8038AFC8@l(r0)
    fmuls f0, f0, f31
    fctiwz f0, f0
    stfd f0, 0x120(r1)
    lwz r0, 0x124(r1)
    extsb r0, r0
    cmpw r0, r3
    bge L_8018C2F0
    mr r3, r24
    mr r4, r25
    addi r5, r1, 0x5c
    bl fn_8018B630
    mr r3, r28
    addi r4, r1, 0x5c
    li r5, 0x0
    bl fn_8019436C
    lis r3, 0x8000
    addi r3, r3, 0x16
    b L_8018CCB8
    L_8018C2F0:
    bl fn_8018CCD4
    lis r4, 0x51ec
    lbz r0, 0x2f(r30)
    subi r4, r4, 0x7ae1
    mulhwu r4, r4, r3
    extsb r0, r0
    srwi r4, r4, 5
    mulli r4, r4, 0x64
    subf r3, r4, r3
    cmplw r3, r0
    blt L_8018C348
    mr r3, r24
    mr r4, r25
    addi r5, r1, 0x50
    bl fn_8018B630
    mr r3, r28
    addi r4, r1, 0x50
    li r5, 0x0
    bl fn_8019436C
    lis r3, 0x8000
    addi r3, r3, 0x17
    b L_8018CCB8
    L_8018C348:
    mr r3, r30
    mr r5, r29
    addi r4, r1, 0x10
    bl fn_8018BE88
    mr. r14, r3
    bge L_8018C388
    mr r3, r24
    mr r4, r25
    addi r5, r1, 0x44
    bl fn_8018B630
    mr r3, r28
    addi r4, r1, 0x44
    li r5, 0x0
    bl fn_8019436C
    mr r3, r14
    b L_8018CCB8
    L_8018C388:
    lbz r3, 0x3c(r30)
    li r16, 0x0
    extsb. r0, r3
    beq L_8018C550
    clrlwi. r0, r3, 30
    beq L_8018C424
    cmpwi r0, 0x2
    beq L_8018C3E0
    bge L_8018C3B8
    cmpwi r0, 0x1
    bge L_8018C400
    b L_8018C424
    L_8018C3B8:
    cmpwi r0, 0x4
    bge L_8018C424
    bl fn_8018CCD4
    lha r4, 0x3e(r30)
    divwu r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    add r0, r27, r0
    extsh r27, r0
    b L_8018C424
    L_8018C3E0:
    bl fn_8018CCD4
    lha r4, 0x3e(r30)
    divwu r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    subf r0, r0, r27
    extsh r27, r0
    b L_8018C424
    L_8018C400:
    lha r21, 0x3e(r30)
    bl fn_8018CCD4
    slwi r4, r21, 1
    divwu r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    subf r0, r21, r0
    add r0, r27, r0
    extsh r27, r0
    L_8018C424:
    lbz r0, 0x3c(r30)
    rlwinm. r0, r0, 0, 28, 29
    beq L_8018C4B0
    srawi r0, r0, 2
    cmpwi r0, 0x2
    beq L_8018C470
    bge L_8018C44C
    cmpwi r0, 0x1
    bge L_8018C490
    b L_8018C4B0
    L_8018C44C:
    cmpwi r0, 0x4
    bge L_8018C4B0
    bl fn_8018CCD4
    lbz r0, 0x3d(r30)
    extsb r4, r0
    divwu r0, r3, r4
    mullw r0, r0, r4
    subf r16, r0, r3
    b L_8018C4B0
    L_8018C470:
    bl fn_8018CCD4
    lbz r0, 0x3d(r30)
    extsb r4, r0
    divwu r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    neg r16, r0
    b L_8018C4B0
    L_8018C490:
    lbz r14, 0x3d(r30)
    extsb r14, r14
    bl fn_8018CCD4
    slwi r4, r14, 1
    divwu r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    subf r16, r14, r0
    L_8018C4B0:
    lbz r0, 0x3c(r30)
    rlwinm. r0, r0, 0, 26, 27
    beq L_8018C550
    srawi r0, r0, 4
    cmpwi r0, 0x2
    beq L_8018C504
    bge L_8018C4D8
    cmpwi r0, 0x1
    bge L_8018C528
    b L_8018C550
    L_8018C4D8:
    cmpwi r0, 0x4
    bge L_8018C550
    bl fn_8018CCD4
    lbz r0, 0x40(r30)
    extsb r4, r0
    divwu r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    add r0, r26, r0
    extsh r26, r0
    b L_8018C550
    L_8018C504:
    bl fn_8018CCD4
    lbz r0, 0x40(r30)
    extsb r4, r0
    divwu r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    subf r0, r0, r26
    extsh r26, r0
    b L_8018C550
    L_8018C528:
    lbz r21, 0x40(r30)
    extsb r21, r21
    bl fn_8018CCD4
    slwi r4, r21, 1
    divwu r0, r3, r4
    mullw r0, r0, r4
    subf r0, r0, r3
    subf r0, r21, r0
    add r0, r26, r0
    extsh r26, r0
    L_8018C550:
    cmpwi r22, 0x1
    bne L_8018C5E0
    lwz r0, 0x8(r28)
    li r4, 0x0
    lwz r3, 0x18(r28)
    stw r18, 0x0(r28)
    sth r15, 0x4(r28)
    sth r20, 0x6(r28)
    stw r4, 0xc(r28)
    stfs f31, 0x10(r28)
    sth r26, 0x14(r28)
    sth r27, 0x1c(r28)
    lwzx r4, r17, r19
    lha r4, 0xa(r4)
    stw r4, 0x18(r28)
    lwzx r4, r17, r19
    lbz r4, 0x2a(r4)
    extsb r4, r4
    sth r4, 0x1e(r28)
    lwzx r4, r17, r19
    lbz r4, 0x41(r4)
    extsb r4, r4
    stw r4, 0x20(r28)
    lwz r4, s10y_d_lbl_80385A48@l(r0)
    stw r4, 0x8(r28)
    lwz r4, s10y_d_lbl_80385A48@l(r0)
    addi r5, r4, 0x1
    subis r4, r5, 0x7fff
    stw r5, s10y_d_lbl_80385A48@l(r0)
    cmplwi r4, 0xffff
    bne L_8018C5D4
    li r4, 0x1
    stw r4, s10y_d_lbl_80385A48@l(r0)
    L_8018C5D4:
    stw r0, 0x8(r28)
    stw r3, 0x18(r28)
    b L_8018C654
    L_8018C5E0:
    stw r18, 0x0(r28)
    li r0, 0x0
    sth r15, 0x4(r28)
    sth r20, 0x6(r28)
    stw r0, 0xc(r28)
    stfs f31, 0x10(r28)
    sth r26, 0x14(r28)
    sth r27, 0x1c(r28)
    lwzx r3, r17, r19
    lha r0, 0xa(r3)
    stw r0, 0x18(r28)
    lwzx r3, r17, r19
    lbz r0, 0x2a(r3)
    extsb r0, r0
    sth r0, 0x1e(r28)
    lwzx r3, r17, r19
    lbz r0, 0x41(r3)
    extsb r0, r0
    stw r0, 0x20(r28)
    lwz r0, s10y_d_lbl_80385A48@l(r0)
    stw r0, 0x8(r28)
    lwz r3, s10y_d_lbl_80385A48@l(r0)
    addi r3, r3, 0x1
    subis r0, r3, 0x7fff
    stw r3, s10y_d_lbl_80385A48@l(r0)
    cmplwi r0, 0xffff
    bne L_8018C654
    li r0, 0x1
    stw r0, s10y_d_lbl_80385A48@l(r0)
    L_8018C654:
    lwz r6, 0x8(r28)
    addi r3, r23, 0x74
    clrlwi r4, r24, 16
    clrlwi r5, r25, 16
    crxor 6, 6, 6
    bl fn_8018CE8C
    mulli r22, r31, 0x48
    lis r4, s10y_d_lbl_802FD048@ha
    lwz r5, 0x8(r28)
    mr r3, r28
    addi r0, r4, s10y_d_lbl_802FD048@l
    lfs f0, s10y_d_lbl_8038AFE8@l(r0)
    add r4, r0, r22
    stw r5, 0x2c(r4)
    addi r21, r4, 0x28
    addi r14, r4, 0x30
    addi r17, r4, 0x32
    stfs f31, 0x28(r4)
    addi r15, r4, 0x36
    addi r20, r4, 0x38
    addi r18, r4, 0x3b
    lbz r0, 0x7(r30)
    addi r19, r4, 0x24
    extsb r0, r0
    sth r0, 0x30(r4)
    lha r0, 0x4(r30)
    sth r0, 0x32(r4)
    lbz r0, 0x2a(r30)
    stb r0, 0x34(r4)
    lbz r0, 0x6(r30)
    add r0, r0, r16
    sth r0, 0x36(r4)
    lbz r0, 0x3a(r30)
    extsb r0, r0
    sth r0, 0x38(r4)
    lbz r0, 0x2c(r30)
    stb r0, 0x3a(r4)
    lbz r0, 0x2d(r30)
    stb r0, 0x3b(r4)
    stfs f0, 0x24(r4)
    lbz r0, 0x41(r30)
    stb r0, 0x44(r4)
    bl fn_80194294
    addis r0, r3, 0x8000
    cmplwi r0, 0x0
    beq L_8018C714
    li r3, 0x0
    b L_8018CCB8
    L_8018C714:
    lbz r3, 0x2a(r30)
    addi r4, r1, 0xd8
    extsb r3, r3
    bl fn_8018A130
    mr. r16, r3
    bge L_8018C754
    mr r3, r24
    mr r4, r25
    addi r5, r1, 0x38
    bl fn_8018B630
    mr r3, r28
    addi r4, r1, 0x38
    li r5, 0x0
    bl fn_8019436C
    mr r3, r16
    b L_8018CCB8
    L_8018C754:
    lbz r3, 0x2c(r30)
    addi r4, r1, 0x90
    extsb r3, r3
    bl fn_8018A130
    mr. r16, r3
    bge L_8018C794
    mr r3, r24
    mr r4, r25
    addi r5, r1, 0x2c
    bl fn_8018B630
    mr r3, r28
    addi r4, r1, 0x2c
    li r5, 0x0
    bl fn_8019436C
    mr r3, r16
    b L_8018CCB8
    L_8018C794:
    lha r4, 0x0(r15)
    lis r0, 0x4330
    lha r3, 0x0(r20)
    lis r6, 0x1062
    xoris r4, r4, 0x8000
    lwz r7, 0x58(r30)
    stw r4, 0x124(r1)
    xoris r5, r3, 0x8000
    lhz r3, 0x96(r1)
    lis r4, s10y_d_lbl_802FD048@ha
    stw r0, 0x120(r1)
    slwi r7, r7, 16
    lfd f4, s10y_d_lbl_8038AFD0@l(r0)
    addi r6, r6, 0x4dd3
    lfd f0, 0x120(r1)
    mulhwu r7, r6, r7
    stw r5, 0x12c(r1)
    addi r4, r4, s10y_d_lbl_802FD048@l
    fsubs f1, f0, f4
    lfs f3, 0xd8(r1)
    stw r0, 0x128(r1)
    lfd f0, 0x128(r1)
    cmplwi r3, 0x1
    lfs f2, 0x0(r19)
    add r3, r4, r22
    fsubs f0, f0, f4
    lha r4, 0x0(r14)
    fmuls f5, f3, f2
    lfs f2, 0x0(r21)
    lfs f3, s10y_d_lbl_8038AFC8@l(r0)
    extsh r5, r26
    fmadds f0, f2, f1, f0
    lha r6, 0xdc(r1)
    srwi r14, r7, 11
    add r4, r4, r6
    fmuls f0, f5, f0
    subi r15, r4, 0x40
    add r15, r5, r15
    fdivs f0, f0, f3
    stfs f0, 0x3c(r3)
    bne L_8018C8E8
    lbz r3, 0xb8(r1)
    cmpwi r3, 0x1
    bne L_8018C88C
    lbz r3, 0x0(r18)
    li r18, -0x388
    stw r0, 0x128(r1)
    extsb r0, r3
    lfs f1, 0x90(r1)
    xoris r0, r0, 0x8000
    lfs f2, s10y_d_lbl_8038AFCC@l(r0)
    stw r0, 0x12c(r1)
    lfd f0, 0x128(r1)
    fsubs f0, f0, f4
    fmuls f0, f1, f0
    fdivs f0, f0, f3
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x120(r1)
    lwz r3, 0x124(r1)
    subi r16, r3, 0x388
    b L_8018C8D0
    L_8018C88C:
    lbz r3, 0x0(r18)
    li r16, -0x388
    stw r0, 0x128(r1)
    extsb r0, r3
    lfs f1, 0x90(r1)
    xoris r0, r0, 0x8000
    lfs f2, s10y_d_lbl_8038AFCC@l(r0)
    stw r0, 0x12c(r1)
    lfd f0, 0x128(r1)
    fsubs f0, f0, f4
    fmuls f0, f1, f0
    fdivs f0, f0, f3
    fmuls f0, f2, f0
    fctiwz f0, f0
    stfd f0, 0x120(r1)
    lwz r3, 0x124(r1)
    subi r18, r3, 0x388
    L_8018C8D0:
    mr r4, r16
    mr r5, r18
    addi r3, r23, 0xac
    crxor 6, 6, 6
    bl fn_8018CE8C
    b L_8018C8F0
    L_8018C8E8:
    li r16, -0x388
    li r18, -0x388
    L_8018C8F0:
    lis r3, 0x4330
    lis r4, s10y_d_lbl_802FD048@ha
    stw r14, 0x12c(r1)
    addi r5, r4, s10y_d_lbl_802FD048@l
    li r0, 0x0
    lfd f4, s10y_d_lbl_8038B018@l(r0)
    stw r3, 0x128(r1)
    add r4, r5, r22
    lfs f2, s10y_d_lbl_8038AFEC@l(r0)
    lfd f0, 0x128(r1)
    stbx r0, r5, r22
    fsubs f3, f0, f4
    lfs f1, s10y_d_lbl_8038AFE0@l(r0)
    stw r0, 0x40(r4)
    lfs f0, s10y_d_lbl_8038AFF4@l(r0)
    fdivs f2, f3, f2
    stfs f2, 0x4(r4)
    stfs f1, 0x20(r4)
    lfs f2, 0xc(r30)
    fcmpo cr0, f2, f0
    cror eq, lt, eq
    addi r19, r4, 0x4
    bne L_8018C954
    lfs f1, s10y_d_lbl_8038AFF0@l(r0)
    b L_8018C974
    L_8018C954:
    srwi r0, r14, 1
    stw r3, 0x120(r1)
    lfs f1, s10y_d_lbl_8038AFD8@l(r0)
    stw r0, 0x124(r1)
    lfd f0, 0x120(r1)
    fsubs f0, f0, f4
    fmuls f0, f2, f0
    fdivs f1, f1, f0
    L_8018C974:
    lis r3, s10y_d_lbl_802FD048@ha
    lfs f0, s10y_d_lbl_8038AFF4@l(r0)
    addi r0, r3, s10y_d_lbl_802FD048@l
    add r4, r0, r22
    stfsu f1, 0x8(r4)
    lfs f3, 0x10(r30)
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne L_8018C9A0
    lfs f1, s10y_d_lbl_8038AFF8@l(r0)
    b L_8018C9C8
    L_8018C9A0:
    srwi r3, r14, 1
    lis r0, 0x4330
    stw r3, 0x134(r1)
    lfd f1, s10y_d_lbl_8038B018@l(r0)
    stw r0, 0x130(r1)
    lfs f2, s10y_d_lbl_8038AFFC@l(r0)
    lfd f0, 0x130(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    fdivs f1, f2, f0
    L_8018C9C8:
    lis r3, s10y_d_lbl_802FD048@ha
    lfs f0, s10y_d_lbl_8038B000@l(r0)
    addi r0, r3, s10y_d_lbl_802FD048@l
    add r3, r0, r22
    stfs f1, 0xc(r3)
    lfs f3, 0x14(r30)
    fcmpo cr0, f3, f0
    ble L_8018C9F0
    lfs f1, s10y_d_lbl_8038AFE0@l(r0)
    b L_8018CA18
    L_8018C9F0:
    srwi r3, r14, 1
    lis r0, 0x4330
    stw r3, 0x13c(r1)
    lfd f1, s10y_d_lbl_8038B018@l(r0)
    stw r0, 0x138(r1)
    lfs f2, s10y_d_lbl_8038AFFC@l(r0)
    lfd f0, 0x138(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    fdivs f1, f2, f0
    L_8018CA18:
    lis r3, s10y_d_lbl_802FD048@ha
    lfs f0, s10y_d_lbl_8038AFF4@l(r0)
    addi r0, r3, s10y_d_lbl_802FD048@l
    add r3, r0, r22
    stfs f1, 0x10(r3)
    lfs f3, 0x18(r30)
    fcmpo cr0, f3, f0
    cror eq, lt, eq
    bne L_8018CA44
    lfs f0, s10y_d_lbl_8038B004@l(r0)
    b L_8018CA6C
    L_8018CA44:
    srwi r3, r14, 1
    lis r0, 0x4330
    stw r3, 0x144(r1)
    lfd f1, s10y_d_lbl_8038B018@l(r0)
    stw r0, 0x140(r1)
    lfs f2, s10y_d_lbl_8038AFFC@l(r0)
    lfd f0, 0x140(r1)
    fsubs f0, f0, f1
    fmuls f0, f3, f0
    fdivs f0, f2, f0
    L_8018CA6C:
    lis r3, s10y_d_lbl_802FD048@ha
    lis r0, 0x4330
    addi r3, r3, s10y_d_lbl_802FD048@l
    lis r5, 0x288e
    add r3, r3, r22
    stw r0, 0x148(r1)
    subi r9, r5, 0xf35
    srwi r7, r14, 16
    stfs f0, 0x14(r3)
    extsh r5, r27
    lfd f3, s10y_d_lbl_8038AFD0@l(r0)
    li r6, 0x0
    lwz r8, 0x1c(r30)
    lfs f0, s10y_d_lbl_8038B010@l(r0)
    mulli r0, r8, 0x64
    sth r7, 0x80(r1)
    lfd f1, s10y_d_lbl_8038B008@l(r0)
    sth r14, 0x82(r1)
    mulhw r0, r9, r0
    sth r6, 0x84(r1)
    sth r6, 0x86(r1)
    srawi r0, r0, 4
    sth r6, 0x88(r1)
    srwi r7, r0, 31
    add r0, r0, r7
    sth r6, 0x8a(r1)
    stw r0, 0x18(r3)
    lfs f2, 0x0(r4)
    sth r6, 0x8c(r1)
    stfs f2, 0x1c(r3)
    lha r0, 0x0(r17)
    add r0, r5, r0
    xoris r0, r0, 0x8000
    stw r0, 0x14c(r1)
    lfd f2, 0x148(r1)
    fsubs f2, f2, f3
    fdivs f2, f2, f0
    bl fn_801FFD40
    lfs f2, s10y_d_lbl_8038AFDC@l(r0)
    frsp f3, f1
    lfs f1, 0x0(r19)
    lfs f0, s10y_d_lbl_8038B014@l(r0)
    fmuls f1, f2, f1
    fmuls f1, f1, f3
    fdivs f31, f1, f0
    bl OSDisableInterrupts
    lbz r0, 0x2e(r30)
    mr r20, r3
    extsb r0, r0
    srwi r3, r0, 2
    cmplwi r3, 0x1f
    bne L_8018CB40
    li r3, 0x1e
    L_8018CB40:
    lis r4, s10y_d_fn_8018BCEC@ha
    mr r5, r31
    addi r4, r4, s10y_d_fn_8018BCEC@l
    bl fn_80146244
    lis r4, s10y_d_lbl_80301848@ha
    cmplwi r3, 0x0
    slwi r19, r31, 2
    addi r17, r4, s10y_d_lbl_80301848@l
    stwx r3, r17, r19
    bne L_8018CB9C
    mr r3, r20
    bl OSRestoreInterrupts
    mr r3, r24
    mr r4, r25
    addi r5, r1, 0x20
    bl fn_8018B630
    mr r3, r28
    addi r4, r1, 0x20
    li r5, 0x0
    bl fn_8019436C
    lis r3, 0x8000
    addi r3, r3, 0x12
    b L_8018CCB8
    L_8018CB9C:
    lbz r0, 0x3b(r30)
    mr r6, r16
    mr r7, r18
    mr r8, r15
    extsb r0, r0
    li r4, 0x0
    stw r0, 0x8(r1)
    li r5, -0x388
    li r9, 0x7f
    li r10, 0x0
    lbz r0, 0x9(r30)
    extsb r0, r0
    stw r0, 0xc(r1)
    lwzx r3, r17, r19
    bl fn_80191B34
    lwzx r3, r17, r19
    addi r4, r30, 0x5c
    bl fn_80148980
    lwzx r3, r17, r19
    li r4, 0x1
    bl fn_80148814
    lwzx r3, r17, r19
    addi r4, r1, 0x80
    bl fn_80148B34
    lwzx r3, r17, r19
    addi r4, r30, 0x6c
    bl fn_80148A90
    lwzx r3, r17, r19
    addi r4, r30, 0x94
    bl fn_80148C64
    fmr f1, f31
    lwzx r3, r17, r19
    bl fn_80148BCC
    mr r3, r20
    bl OSRestoreInterrupts
    mulli r5, r29, 0x1e8
    lis r3, s10y_d_lbl_80301C48@ha
    lwz r0, 0x10(r1)
    mr r4, r29
    addi r3, r3, s10y_d_lbl_80301C48@l
    add r11, r3, r5
    lwz r3, 0x4(r11)
    slwi r0, r0, 2
    add r5, r11, r0
    mr r6, r31
    addi r0, r3, 0x1
    mr r9, r16
    stw r0, 0x4(r11)
    mr r10, r18
    addi r3, r23, 0xc8
    li r8, -0x388
    stw r31, 0x8(r5)
    lbz r0, 0x2e(r30)
    extsb r0, r0
    stw r0, 0xf8(r5)
    stw r15, 0x8(r1)
    stw r14, 0xc(r1)
    lbz r7, 0x2e(r30)
    lwz r5, 0x4(r11)
    extsb r7, r7
    crxor 6, 6, 6
    bl fn_8018CE8C
    mr r3, r24
    mr r4, r25
    addi r5, r1, 0x14
    bl fn_8018B630
    mr r3, r28
    addi r4, r1, 0x14
    li r5, 0x1
    bl fn_8019436C
    li r3, 0x0
    L_8018CCB8:
    psq_l f31, 0x1a8(r1), 0, 0
    lfd f31, 0x1a0(r1)
    lmw r14, 0x158(r1)
    lwz r0, 0x1b4(r1)
    mtlr r0
    addi r1, r1, 0x1b0
    blr
}
