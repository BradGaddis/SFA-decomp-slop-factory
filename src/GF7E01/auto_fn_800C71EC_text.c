#include "types.h"

extern unsigned int strlen(const char *);

extern M2C_UNK lbl_8025A8C0;
extern M2C_UNK lbl_8025A910;
extern M2C_UNK lbl_802A2B60;
extern M2C_UNK lbl_80389208;
extern M2C_UNK lbl_8038920C;
extern M2C_UNK lbl_80389218;
extern M2C_UNK lbl_8038921C;
extern M2C_UNK lbl_8038922C;
extern M2C_UNK lbl_80389230;
extern M2C_UNK lbl_80389238;
extern M2C_UNK lbl_80389240;
extern M2C_UNK lbl_80389248;
extern M2C_UNK lbl_80389258;
extern M2C_UNK lbl_8038925C;
extern M2C_UNK lbl_80389260;
extern M2C_UNK lbl_80389264;
extern void fn_800A1460(void);
extern void fn_800C7964(void);
extern void fn_800C91A4(void);

asm void fn_800C71EC(void) {
    nofralloc
    stwu r1, -0xe0(r1)
    mflr r0
    stw r0, 0xe4(r1)
    stfd f31, 0xd0(r1)
    psq_st f31, 0xd8(r1), 0, 0
    stfd f30, 0xc0(r1)
    psq_st f30, 0xc8(r1), 0, 0
    stfd f29, 0xb0(r1)
    psq_st f29, 0xb8(r1), 0, 0
    stfd f28, 0xa0(r1)
    psq_st f28, 0xa8(r1), 0, 0
    stfd f27, 0x90(r1)
    psq_st f27, 0x98(r1), 0, 0
    stfd f26, 0x80(r1)
    psq_st f26, 0x88(r1), 0, 0
    stfd f25, 0x70(r1)
    psq_st f25, 0x78(r1), 0, 0
    stfd f24, 0x60(r1)
    psq_st f24, 0x68(r1), 0, 0
    stmw r22, 0x38(r1)
    mr r30, r3
    bl fn_800C7964
    lis r4, lbl_802A2B60@ha
    lis r3, lbl_8025A8C0@ha
    addi r31, r4, lbl_802A2B60@l
    lbz r0, 0x140(r31)
    addi r3, r3, lbl_8025A8C0@l
    slwi r0, r0, 3
    lwzx r22, r3, r0
    mr r3, r22
    bl strlen
    mr r25, r3
    lis r26, 0x4330
    xoris r0, r25, 0x8000
    lfs f0, lbl_8038925C
    stw r0, 0x14(r1)
    lis r4, 0x100
    fctiwz f0, f0
    lis r3, 0x4ec5
    stw r26, 0x10(r1)
    mr r23, r22
    lfd f28, lbl_80389240
    addi r29, r4, 0x714
    stfd f0, 0x18(r1)
    subi r27, r3, 0x13b1
    lfd f1, 0x10(r1)
    li r22, 0x0
    lfs f29, lbl_8038921C
    lis r28, 0x1000
    fsubs f1, f1, f28
    lfs f0, lbl_80389218
    lwz r24, 0x1c(r1)
    lfs f27, lbl_80389230
    fnmsubs f24, f29, f1, f0
    b L_800C7390
    L_800C72C8:
    lfs f30, 0x3c(r30)
    lbz r3, 0x0(r23)
    bl fn_800C91A4
    mulhw r0, r27, r3
    xoris r4, r22, 0x8000
    stw r4, 0x1c(r1)
    fmr f2, f30
    lfs f3, lbl_80389208
    fmr f7, f29
    srawi r4, r0, 2
    stw r26, 0x18(r1)
    srwi r5, r4, 31
    srawi r0, r0, 2
    add r4, r4, r5
    lfd f0, 0x18(r1)
    mulli r5, r4, 0xd
    stw r26, 0x20(r1)
    fsubs f0, f0, f28
    srwi r4, r0, 31
    stw r26, 0x28(r1)
    fmr f4, f3
    subf r3, r5, r3
    add r0, r0, r4
    xoris r3, r3, 0x8000
    fmadds f5, f29, f0, f24
    stw r3, 0x24(r1)
    xoris r0, r0, 0x8000
    fmr f8, f27
    lfs f1, lbl_8038922C
    fctiwz f6, f5
    lfd f0, 0x20(r1)
    mr r5, r24
    stw r0, 0x2c(r1)
    fsubs f5, f0, f28
    addi r3, r28, 0x3a1d
    lfd f0, 0x28(r1)
    li r6, 0x10
    stfd f6, 0x10(r1)
    li r7, 0xe4
    fsubs f0, f0, f28
    stw r29, 0x8(r1)
    fmuls f5, f29, f5
    lwz r4, 0x14(r1)
    li r8, 0x84
    li r9, 0x0
    fmuls f6, f27, f0
    li r10, 0x0
    bl fn_800A1460
    addi r22, r22, 0x1
    addi r23, r23, 0x1
    L_800C7390:
    cmpw r22, r25
    blt L_800C72C8
    lbz r0, 0x140(r31)
    lis r3, lbl_8025A8C0@ha
    addi r3, r3, lbl_8025A8C0@l
    slwi r0, r0, 3
    add r3, r3, r0
    lwz r26, 0x4(r3)
    mr r3, r26
    bl strlen
    lis r27, 0x4330
    stw r3, 0x2c(r1)
    lfd f2, lbl_80389248
    mr r29, r26
    stw r27, 0x28(r1)
    li r22, 0x0
    lfs f0, 0x48(r30)
    li r23, 0x0
    lfd f1, 0x28(r1)
    lfs f27, lbl_8038921C
    fsubs f1, f1, f2
    lfd f28, lbl_80389240
    lfs f29, lbl_80389218
    lfs f30, lbl_80389264
    fmuls f0, f0, f1
    lfs f31, lbl_80389260
    fctiwz f0, f0
    stfd f0, 0x20(r1)
    lwz r28, 0x24(r1)
    b L_800C76C0
    L_800C7408:
    mr r3, r26
    mtctr r22
    cmpwi r22, 0x0
    ble L_800C7444
    L_800C7418:
    b L_800C7430
    L_800C741C:
    extsb. r0, r4
    bne L_800C742C
    li r3, 0x0
    b L_800C7444
    L_800C742C:
    addi r3, r3, 0x1
    L_800C7430:
    lbz r4, 0x0(r3)
    cmpwi r4, 0xa
    bne L_800C741C
    addi r3, r3, 0x1
    bdnz L_800C7418
    L_800C7444:
    mr r5, r3
    li r4, 0x0
    b L_800C747C
    b L_800C7468
    L_800C7454:
    extsb. r0, r6
    bne L_800C7464
    li r6, 0x0
    b L_800C74B0
    L_800C7464:
    addi r5, r5, 0x1
    L_800C7468:
    lbz r6, 0x0(r5)
    cmpwi r6, 0xa
    bne L_800C7454
    addi r4, r4, 0x1
    addi r5, r5, 0x1
    L_800C747C:
    cmpwi r4, 0x0
    blt L_800C7468
    li r6, 0x0
    b L_800C74A4
    L_800C748C:
    extsb r0, r4
    cmpwi r0, 0xa
    bne L_800C749C
    b L_800C74B0
    L_800C749C:
    addi r6, r6, 0x1
    addi r5, r5, 0x1
    L_800C74A4:
    lbz r4, 0x0(r5)
    extsb. r0, r4
    bne L_800C748C
    L_800C74B0:
    xoris r0, r6, 0x8000
    subf r3, r3, r29
    stw r0, 0x24(r1)
    xoris r5, r3, 0x8000
    xoris r4, r22, 0x8000
    lbz r3, 0x0(r29)
    stw r27, 0x20(r1)
    cmpwi r3, 0xa
    lfd f0, 0x20(r1)
    stw r5, 0x2c(r1)
    fsubs f0, f0, f28
    stw r27, 0x28(r1)
    lfd f2, 0x28(r1)
    fnmsubs f1, f27, f0, f29
    stw r4, 0x1c(r1)
    fsubs f2, f2, f28
    stw r27, 0x18(r1)
    lfd f0, 0x18(r1)
    fmadds f25, f27, f2, f1
    fsubs f0, f0, f28
    fmadds f24, f30, f0, f31
    bne L_800C7510
    addi r22, r22, 0x1
    b L_800C76B8
    L_800C7510:
    lfs f26, 0x3c(r30)
    bl fn_800C91A4
    lis r4, 0x4ec5
    lis r5, 0x4330
    subi r0, r4, 0x13b1
    fctiwz f0, f24
    mulhw r0, r0, r3
    fctiwz f1, f25
    lfs f3, lbl_80389208
    lis r7, 0x100
    stfd f0, 0x20(r1)
    addi r8, r7, 0x714
    srawi r4, r0, 2
    stfd f1, 0x28(r1)
    srwi r6, r4, 31
    srawi r0, r0, 2
    add r4, r4, r6
    stw r8, 0x8(r1)
    mulli r6, r4, 0xd
    lfd f6, lbl_80389240
    srwi r4, r0, 31
    stw r5, 0x18(r1)
    lfs f7, lbl_8038921C
    fmr f2, f26
    subf r3, r6, r3
    add r0, r0, r4
    xoris r3, r3, 0x8000
    lwz r25, 0x2c(r1)
    stw r3, 0x1c(r1)
    xoris r0, r0, 0x8000
    lis r7, 0x1000
    lfs f8, lbl_80389230
    lfd f0, 0x18(r1)
    addi r3, r7, 0x3a1d
    stw r0, 0x14(r1)
    fmr f4, f3
    fsubs f5, f0, f6
    lwz r24, 0x24(r1)
    stw r5, 0x10(r1)
    mr r4, r25
    lfs f1, lbl_8038922C
    lfd f0, 0x10(r1)
    fmuls f5, f7, f5
    mr r5, r24
    fsubs f0, f0, f6
    li r6, 0x10
    li r7, 0xe4
    li r8, 0x84
    fmuls f6, f8, f0
    li r9, 0x0
    li r10, 0x0
    bl fn_800A1460
    lfs f1, 0x48(r30)
    lfs f0, lbl_80389208
    fcmpo cr0, f1, f0
    bge L_800C76B8
    subi r0, r28, 0x1
    cmpw r23, r0
    blt L_800C76B8
    lfs f26, 0x3c(r30)
    li r3, 0x24
    bl fn_800C91A4
    lis r5, 0x4ec5
    lis r4, 0x4330
    subi r0, r5, 0x13b1
    lis r6, 0x100
    mulhw r0, r0, r3
    lfs f3, lbl_80389208
    addi r8, r6, 0x714
    stw r4, 0x28(r1)
    lfd f6, lbl_80389240
    fmr f2, f26
    srawi r5, r0, 2
    stw r8, 0x8(r1)
    srwi r6, r5, 31
    srawi r0, r0, 2
    add r5, r5, r6
    stw r4, 0x20(r1)
    mulli r5, r5, 0xd
    srwi r4, r0, 31
    lfs f7, lbl_8038921C
    fmr f4, f3
    add r0, r0, r4
    lfs f8, lbl_80389230
    subf r3, r5, r3
    xoris r0, r0, 0x8000
    xoris r3, r3, 0x8000
    stw r0, 0x24(r1)
    lis r7, 0x1000
    lfs f1, lbl_8038922C
    stw r3, 0x2c(r1)
    addi r3, r7, 0x3a1d
    lfd f0, 0x20(r1)
    mr r4, r25
    lfd f5, 0x28(r1)
    mr r5, r24
    fsubs f0, f0, f6
    li r6, 0x10
    fsubs f5, f5, f6
    li r7, 0xe4
    li r8, 0x84
    li r9, 0x0
    fmuls f6, f8, f0
    li r10, 0x0
    fmuls f5, f7, f5
    bl fn_800A1460
    L_800C76B8:
    addi r23, r23, 0x1
    addi r29, r29, 0x1
    L_800C76C0:
    cmpw r23, r28
    blt L_800C7408
    lfs f1, 0x48(r30)
    lfs f0, lbl_80389208
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_800C77D0
    lfs f26, 0x38(r30)
    li r3, 0x24
    bl fn_800C91A4
    lis r4, 0x4ec5
    lis r7, 0x4330
    subi r0, r4, 0x13b1
    addi r5, r22, 0x1
    mulhw r6, r0, r3
    lfs f0, lbl_80389238
    xoris r4, r5, 0x8000
    lfs f3, lbl_80389208
    fctiwz f5, f0
    stw r4, 0x24(r1)
    srawi r0, r6, 2
    stw r7, 0x20(r1)
    srwi r4, r0, 31
    lfd f9, lbl_80389240
    add r0, r0, r4
    lfd f0, 0x20(r1)
    mulli r5, r0, 0xd
    lfs f2, lbl_80389264
    fsubs f1, f0, f9
    lfs f0, lbl_80389260
    srawi r0, r6, 2
    stw r7, 0x10(r1)
    subf r3, r5, r3
    fmadds f1, f2, f1, f0
    xoris r3, r3, 0x8000
    srwi r4, r0, 31
    stw r3, 0x14(r1)
    add r0, r0, r4
    fctiwz f6, f1
    lfd f0, 0x10(r1)
    xoris r0, r0, 0x8000
    stw r7, 0x30(r1)
    lis r8, 0x100
    fsubs f0, f0, f9
    stfd f5, 0x28(r1)
    addi r6, r8, 0x714
    lfs f7, lbl_8038921C
    lis r3, 0x1000
    stw r0, 0x34(r1)
    fmuls f5, f7, f0
    lfs f8, lbl_80389230
    lfd f0, 0x30(r1)
    fmr f2, f26
    stfd f6, 0x18(r1)
    fmr f4, f3
    fsubs f0, f0, f9
    stw r6, 0x8(r1)
    lfs f1, lbl_8038922C
    addi r3, r3, 0x3a1d
    lwz r4, 0x2c(r1)
    li r6, 0x10
    fmuls f6, f8, f0
    lwz r5, 0x1c(r1)
    li r7, 0xe4
    li r8, 0x84
    li r9, 0x0
    li r10, 0x0
    bl fn_800A1460
    L_800C77D0:
    lis r4, lbl_8025A910@ha
    lis r3, 0x102
    lfs f28, lbl_80389258
    addi r26, r4, lbl_8025A910@l
    lfd f27, lbl_80389240
    addi r27, r3, 0x714
    li r23, 0x0
    li r25, 0x30
    lis r28, 0x1000
    lis r29, 0x4330
    L_800C77F8:
    xoris r0, r23, 0x8000
    lfs f3, lbl_80389208
    stw r0, 0x34(r1)
    fmr f7, f28
    fmr f4, f3
    lfs f1, lbl_8038922C
    stw r29, 0x30(r1)
    fmr f8, f28
    lfs f6, lbl_8038920C
    lfd f0, 0x30(r1)
    stw r27, 0x8(r1)
    mr r5, r25
    fsubs f0, f0, f27
    addi r3, r28, 0x3a1f
    lfs f2, 0x3c(r30)
    li r4, 0x210
    li r6, 0xf8
    li r7, 0x50
    fmuls f5, f28, f0
    li r8, 0x30
    li r9, 0x0
    li r10, 0x0
    bl fn_800A1460
    li r22, 0x0
    li r24, 0x0
    L_800C785C:
    lbz r0, 0x140(r31)
    li r3, 0x1
    slw r3, r3, r22
    slwi r0, r0, 2
    lbzx r0, r26, r0
    and. r0, r3, r0
    beq L_800C78F0
    addi r0, r22, 0x6
    lfs f7, lbl_80389258
    xoris r3, r0, 0x8000
    lfs f3, lbl_80389208
    lis r0, 0x4330
    stw r3, 0x34(r1)
    lis r3, 0x102
    lfd f1, lbl_80389240
    stw r0, 0x30(r1)
    addi r4, r3, 0x714
    lis r3, 0x1000
    fmr f4, f3
    lfd f0, 0x30(r1)
    fmr f8, f7
    stw r4, 0x8(r1)
    mr r5, r25
    fsubs f0, f0, f1
    lfs f1, lbl_8038922C
    addi r3, r3, 0x3a1f
    lfs f2, 0x3c(r30)
    subfic r4, r24, 0x1d8
    fmuls f5, f7, f0
    lfs f6, lbl_8038920C
    li r6, 0x18
    li r7, 0x8c
    li r8, 0xf8
    li r9, 0x0
    li r10, 0x0
    bl fn_800A1460
    addi r24, r24, 0x30
    L_800C78F0:
    addi r22, r22, 0x1
    cmpwi r22, 0x3
    blt L_800C785C
    addi r23, r23, 0x1
    addi r26, r26, 0x1
    cmpwi r23, 0x4
    addi r25, r25, 0x30
    blt L_800C77F8
    psq_l f31, 0xd8(r1), 0, 0
    lfd f31, 0xd0(r1)
    psq_l f30, 0xc8(r1), 0, 0
    lfd f30, 0xc0(r1)
    psq_l f29, 0xb8(r1), 0, 0
    lfd f29, 0xb0(r1)
    psq_l f28, 0xa8(r1), 0, 0
    lfd f28, 0xa0(r1)
    psq_l f27, 0x98(r1), 0, 0
    lfd f27, 0x90(r1)
    psq_l f26, 0x88(r1), 0, 0
    lfd f26, 0x80(r1)
    psq_l f25, 0x78(r1), 0, 0
    lfd f25, 0x70(r1)
    psq_l f24, 0x68(r1), 0, 0
    lfd f24, 0x60(r1)
    lmw r22, 0x38(r1)
    lwz r0, 0xe4(r1)
    mtlr r0
    addi r1, r1, 0xe0
    blr
}