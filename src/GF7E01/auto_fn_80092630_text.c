#include "types.h"

extern M2C_UNK lbl_802C9640;
extern volatile f32 lbl_8038864C;
extern const f64 lbl_80388650;
extern f32 lbl_80388658;

asm void fn_80092630(void) {
    nofralloc
    stwu r1, -0xc0(r1)
    lis r6, lbl_802C9640@ha
    slwi r0, r4, 2
    stmw r16, 0x80(r1)
    addi r4, r6, lbl_802C9640@l
    lwzx r20, r4, r0
    cmplwi r20, 0x0
    beq L_8009265C
    lbz r7, 0x0(r20)
    extsb. r0, r7
    bgt L_8009279C
    L_8009265C:
    cmpwi r5, 0x0
    li r6, 0x0
    ble L_80092794
    cmpwi r5, 0x8
    subi r4, r5, 0x8
    ble L_8009275C
    addi r0, r4, 0x7
    lfs f2, lbl_80388658(r2)
    srwi r0, r0, 3
    mtctr r0
    cmpwi r4, 0x0
    ble L_8009275C
    L_8009268C:
    stfs f2, 0x0(r3)
    li r0, 0x0
    addi r6, r6, 0x8
    stfs f2, 0x4(r3)
    stfs f2, 0x8(r3)
    sth r0, 0xc(r3)
    sth r0, 0xe(r3)
    sth r0, 0x10(r3)
    stfs f2, 0x14(r3)
    stfs f2, 0x18(r3)
    stfs f2, 0x1c(r3)
    sth r0, 0x20(r3)
    sth r0, 0x22(r3)
    sth r0, 0x24(r3)
    stfs f2, 0x28(r3)
    stfs f2, 0x2c(r3)
    stfs f2, 0x30(r3)
    sth r0, 0x34(r3)
    sth r0, 0x36(r3)
    sth r0, 0x38(r3)
    stfs f2, 0x3c(r3)
    stfs f2, 0x40(r3)
    stfs f2, 0x44(r3)
    sth r0, 0x48(r3)
    sth r0, 0x4a(r3)
    sth r0, 0x4c(r3)
    stfs f2, 0x50(r3)
    stfs f2, 0x54(r3)
    stfs f2, 0x58(r3)
    sth r0, 0x5c(r3)
    sth r0, 0x5e(r3)
    sth r0, 0x60(r3)
    stfs f2, 0x64(r3)
    stfs f2, 0x68(r3)
    stfs f2, 0x6c(r3)
    sth r0, 0x70(r3)
    sth r0, 0x72(r3)
    sth r0, 0x74(r3)
    stfs f2, 0x78(r3)
    stfs f2, 0x7c(r3)
    stfs f2, 0x80(r3)
    sth r0, 0x84(r3)
    sth r0, 0x86(r3)
    sth r0, 0x88(r3)
    stfs f2, 0x8c(r3)
    stfs f2, 0x90(r3)
    stfs f2, 0x94(r3)
    sth r0, 0x98(r3)
    sth r0, 0x9a(r3)
    sth r0, 0x9c(r3)
    addi r3, r3, 0xa0
    bdnz L_8009268C
    L_8009275C:
    subf r0, r6, r5
    lfs f2, lbl_80388658(r2)
    li r4, 0x0
    mtctr r0
    cmpw r6, r5
    bge L_80092794
    L_80092774:
    stfs f2, 0x0(r3)
    stfs f2, 0x4(r3)
    stfs f2, 0x8(r3)
    sth r4, 0xc(r3)
    sth r4, 0xe(r3)
    sth r4, 0x10(r3)
    addi r3, r3, 0x14
    bdnz L_80092774
    L_80092794:
    li r3, 0x0
    b L_80092D70
    L_8009279C:
    lfs f2, lbl_80388658(r2)
    fcmpo cr0, f1, f2
    bge L_800927AC
    fmr f1, f2
    L_800927AC:
    lha r6, 0x4(r20)
    lis r4, 0x4330
    stw r4, 0x30(r1)
    xoris r0, r6, 0x8000
    lfd f3, lbl_80388650(r2)
    stw r0, 0x34(r1)
    lfd f2, 0x30(r1)
    fsubs f2, f2, f3
    fcmpo cr0, f1, f2
    cror eq, gt, eq
    bne L_800927F0
    subi r0, r6, 0x1
    stw r4, 0x38(r1)
    xoris r0, r0, 0x8000
    stw r0, 0x3c(r1)
    lfd f2, 0x38(r1)
    fsubs f1, f2, f3
    L_800927F0:
    extsb r0, r7
    lis r4, 0x4330
    xoris r6, r0, 0x8000
    lbz r0, 0x0(r20)
    stw r6, 0x44(r1)
    lfd f3, lbl_80388650(r2)
    extsb r7, r0
    stw r4, 0x40(r1)
    lha r0, 0x4(r20)
    lfd f2, 0x40(r1)
    fsubs f2, f2, f3
    fres f2, f2
    fmuls f1, f1, f2
    fctiwz f2, f1
    stfd f2, 0x48(r1)
    lwz r4, 0x4c(r1)
    addi r6, r4, 0x1
    mullw r7, r6, r7
    cmpw r7, r0
    blt L_80092844
    subi r6, r6, 0x1
    L_80092844:
    xoris r0, r4, 0x8000
    lis r8, 0x4330
    stw r0, 0x4c(r1)
    cmpwi r4, 0x0
    lwz r7, 0xc(r20)
    addi r0, r20, 0x10
    stw r8, 0x48(r1)
    lfd f4, lbl_80388650(r2)
    add r7, r20, r7
    lfd f2, 0x48(r1)
    mr r19, r7
    lfs f3, lbl_8038864C(r2)
    fsubs f2, f2, f4
    fsubs f2, f1, f2
    fsubs f3, f3, f2
    ble L_800928A8
    lbz r9, 0x3(r20)
    subi r8, r4, 0x1
    lbz r10, 0x2(r20)
    extsb r9, r9
    mullw r8, r9, r8
    extsb r9, r10
    add r8, r9, r8
    mulli r8, r8, 0x6
    add r19, r7, r8
    L_800928A8:
    cmpwi r6, 0x0
    mr r18, r7
    ble L_800928D8
    lbz r9, 0x3(r20)
    subi r8, r6, 0x1
    lbz r10, 0x2(r20)
    extsb r9, r9
    mullw r8, r9, r8
    extsb r9, r10
    add r8, r9, r8
    mulli r8, r8, 0x6
    add r18, r7, r8
    L_800928D8:
    lbz r8, 0x1(r20)
    extsb r8, r8
    slwi r8, r8, 8
    ori r9, r8, 0x7
    slwi r8, r9, 16
    or r8, r9, r8
    mtspr GQR7, r8
    lbz r8, 0x2(r20)
    extsb r8, r8
    srawi r16, r8, 1
    cmpw r16, r5
    ble L_8009290C
    mr r16, r5
    L_8009290C:
    lis r8, 0x1
    mr r25, r0
    mr r24, r7
    addi r29, r8, -0x8000
    mtctr r16
    cmpwi r16, 0x0
    ble L_80092C54
    L_80092928:
    lha r7, 0x0(r25)
    cmpwi r7, 0x0
    blt L_80092948
    cmpwi r4, 0x0
    ble L_80092948
    mulli r0, r7, 0x6
    add r12, r19, r0
    b L_8009294C
    L_80092948:
    mr r12, r24
    L_8009294C:
    psq_l f0, 0x0(r12), 0, 7
    psq_l f1, 0x4(r12), 1, 7
    cmpwi r7, 0x0
    psq_st f0, 0x8(r1), 0, 0
    stfs f1, 0x10(r1)
    blt L_80092978
    cmpwi r6, 0x0
    ble L_80092978
    mulli r0, r7, 0x6
    add r12, r18, r0
    b L_8009297C
    L_80092978:
    mr r12, r24
    L_8009297C:
    psq_l f0, 0x0(r12), 0, 7
    psq_l f1, 0x4(r12), 1, 7
    lha r9, 0x2(r25)
    psq_st f0, 0x1c(r1), 0, 0
    cmpwi r9, 0x0
    stfs f1, 0x24(r1)
    blt L_800929AC
    cmpwi r4, 0x0
    ble L_800929AC
    mulli r0, r9, 0x6
    add r12, r19, r0
    b L_800929B0
    L_800929AC:
    addi r12, r24, 0x6
    L_800929B0:
    lha r8, 0x0(r12)
    cmpwi r9, 0x0
    lha r7, 0x2(r12)
    lha r0, 0x4(r12)
    sth r8, 0x14(r1)
    sth r7, 0x16(r1)
    sth r0, 0x18(r1)
    blt L_800929E4
    cmpwi r6, 0x0
    ble L_800929E4
    mulli r0, r9, 0x6
    add r12, r18, r0
    b L_800929E8
    L_800929E4:
    addi r12, r24, 0x6
    L_800929E8:
    lha r22, 0x18(r1)
    lha r21, 0x14(r1)
    lha r23, 0x16(r1)
    addis r9, r22, 0x1
    lha r0, 0x2(r12)
    addis r11, r21, 0x1
    lha r8, 0x4(r12)
    subf r10, r23, r29
    lha r7, 0x0(r12)
    addi r9, r9, -0x8000
    lfs f6, 0x1c(r1)
    addi r11, r11, -0x8000
    extsh r27, r10
    extsh r26, r9
    extsh r28, r11
    subf r12, r23, r0
    subf r11, r22, r8
    subf r10, r27, r0
    subf r9, r26, r8
    lfs f5, 0x20(r1)
    subf r17, r21, r7
    extsh r31, r12
    extsh r12, r11
    subf r11, r28, r7
    extsh r10, r10
    extsh r9, r9
    extsh r30, r17
    extsh r11, r11
    lfs f4, 0x24(r1)
    fmuls f8, f6, f2
    lfs f9, 0x8(r1)
    fmuls f6, f5, f2
    lfs f7, 0xc(r1)
    mullw r17, r12, r12
    fmadds f8, f9, f3, f8
    fmuls f4, f4, f2
    lfs f5, 0x10(r1)
    fmadds f6, f7, f3, f6
    sth r7, 0x28(r1)
    mullw r7, r31, r31
    stfs f8, 0x0(r3)
    fmadds f4, f5, f3, f4
    stfs f6, 0x4(r3)
    sth r0, 0x2a(r1)
    mullw r0, r9, r9
    add r7, r7, r17
    sth r8, 0x2c(r1)
    stfs f4, 0x8(r3)
    mullw r17, r10, r10
    mullw r8, r30, r30
    add r0, r17, r0
    mullw r17, r11, r11
    add r7, r8, r7
    add r0, r17, r0
    cmplw r7, r0
    bge L_80092B88
    lis r11, 0x4330
    xoris r0, r30, 0x8000
    xoris r10, r21, 0x8000
    stw r0, 0x4c(r1)
    xoris r9, r31, 0x8000
    xoris r8, r23, 0x8000
    stw r11, 0x48(r1)
    xoris r7, r12, 0x8000
    xoris r0, r22, 0x8000
    lfd f7, lbl_80388650(r2)
    lfd f4, 0x48(r1)
    stw r10, 0x44(r1)
    fsubs f6, f4, f7
    stw r11, 0x40(r1)
    lfd f4, 0x40(r1)
    stw r9, 0x34(r1)
    fsubs f5, f4, f7
    stw r11, 0x30(r1)
    lfd f4, 0x30(r1)
    fmadds f6, f6, f2, f5
    stw r8, 0x54(r1)
    fsubs f5, f4, f7
    stw r11, 0x50(r1)
    fctiwz f6, f6
    lfd f4, 0x50(r1)
    stfd f6, 0x38(r1)
    fsubs f4, f4, f7
    lwz r8, 0x3c(r1)
    stw r7, 0x64(r1)
    fmadds f5, f5, f2, f4
    stw r11, 0x60(r1)
    lfd f4, 0x60(r1)
    fctiwz f6, f5
    stw r0, 0x6c(r1)
    fsubs f5, f4, f7
    stw r11, 0x68(r1)
    lfd f4, 0x68(r1)
    stfd f6, 0x58(r1)
    fsubs f4, f4, f7
    sth r8, 0xc(r3)
    lwz r0, 0x5c(r1)
    fmadds f4, f5, f2, f4
    sth r0, 0xe(r3)
    fctiwz f4, f4
    stfd f4, 0x70(r1)
    lwz r0, 0x74(r1)
    sth r0, 0x10(r3)
    b L_80092C44
    L_80092B88:
    lis r12, 0x4330
    xoris r0, r11, 0x8000
    xoris r11, r28, 0x8000
    stw r0, 0x74(r1)
    xoris r10, r10, 0x8000
    xoris r8, r27, 0x8000
    stw r12, 0x70(r1)
    xoris r7, r9, 0x8000
    xoris r0, r26, 0x8000
    lfd f7, lbl_80388650(r2)
    lfd f4, 0x70(r1)
    stw r11, 0x6c(r1)
    fsubs f6, f4, f7
    stw r12, 0x68(r1)
    lfd f4, 0x68(r1)
    stw r10, 0x5c(r1)
    fsubs f5, f4, f7
    stw r12, 0x58(r1)
    lfd f4, 0x58(r1)
    fmadds f6, f6, f2, f5
    stw r8, 0x54(r1)
    fsubs f5, f4, f7
    stw r12, 0x50(r1)
    fctiwz f6, f6
    lfd f4, 0x50(r1)
    stfd f6, 0x60(r1)
    fsubs f4, f4, f7
    lwz r8, 0x64(r1)
    stw r7, 0x44(r1)
    fmadds f5, f5, f2, f4
    stw r12, 0x40(r1)
    lfd f4, 0x40(r1)
    fctiwz f6, f5
    stw r0, 0x3c(r1)
    fsubs f5, f4, f7
    stw r12, 0x38(r1)
    lfd f4, 0x38(r1)
    stfd f6, 0x48(r1)
    fsubs f4, f4, f7
    sth r8, 0xc(r3)
    lwz r0, 0x4c(r1)
    fmadds f4, f5, f2, f4
    sth r0, 0xe(r3)
    fctiwz f4, f4
    stfd f4, 0x30(r1)
    lwz r0, 0x34(r1)
    sth r0, 0x10(r3)
    L_80092C44:
    addi r3, r3, 0x14
    addi r25, r25, 0x4
    addi r24, r24, 0xc
    bdnz L_80092928
    L_80092C54:
    cmpw r16, r5
    lfs f2, lbl_80388658(r2)
    subf r4, r16, r5
    li r5, 0x0
    bge L_80092D68
    srwi. r0, r4, 3
    mtctr r0
    beq L_80092D44
    L_80092C74:
    stfs f2, 0x0(r3)
    stfs f2, 0x4(r3)
    stfs f2, 0x8(r3)
    sth r5, 0xc(r3)
    sth r5, 0xe(r3)
    sth r5, 0x10(r3)
    stfs f2, 0x14(r3)
    stfs f2, 0x18(r3)
    stfs f2, 0x1c(r3)
    sth r5, 0x20(r3)
    sth r5, 0x22(r3)
    sth r5, 0x24(r3)
    stfs f2, 0x28(r3)
    stfs f2, 0x2c(r3)
    stfs f2, 0x30(r3)
    sth r5, 0x34(r3)
    sth r5, 0x36(r3)
    sth r5, 0x38(r3)
    stfs f2, 0x3c(r3)
    stfs f2, 0x40(r3)
    stfs f2, 0x44(r3)
    sth r5, 0x48(r3)
    sth r5, 0x4a(r3)
    sth r5, 0x4c(r3)
    stfs f2, 0x50(r3)
    stfs f2, 0x54(r3)
    stfs f2, 0x58(r3)
    sth r5, 0x5c(r3)
    sth r5, 0x5e(r3)
    sth r5, 0x60(r3)
    stfs f2, 0x64(r3)
    stfs f2, 0x68(r3)
    stfs f2, 0x6c(r3)
    sth r5, 0x70(r3)
    sth r5, 0x72(r3)
    sth r5, 0x74(r3)
    stfs f2, 0x78(r3)
    stfs f2, 0x7c(r3)
    stfs f2, 0x80(r3)
    sth r5, 0x84(r3)
    sth r5, 0x86(r3)
    sth r5, 0x88(r3)
    stfs f2, 0x8c(r3)
    stfs f2, 0x90(r3)
    stfs f2, 0x94(r3)
    sth r5, 0x98(r3)
    sth r5, 0x9a(r3)
    sth r5, 0x9c(r3)
    addi r3, r3, 0xa0
    bdnz L_80092C74
    andi. r4, r4, 0x7
    beq L_80092D68
    L_80092D44:
    mtctr r4
    L_80092D48:
    stfs f2, 0x0(r3)
    stfs f2, 0x4(r3)
    stfs f2, 0x8(r3)
    sth r5, 0xc(r3)
    sth r5, 0xe(r3)
    sth r5, 0x10(r3)
    addi r3, r3, 0x14
    bdnz L_80092D48
    L_80092D68:
    lbz r3, 0x1(r20)
    extsb r3, r3
    L_80092D70:
    lmw r16, 0x80(r1)
    addi r1, r1, 0xc0
    blr
}