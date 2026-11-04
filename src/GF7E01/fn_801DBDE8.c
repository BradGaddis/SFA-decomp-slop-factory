#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 lbl_8021A8D4[];
extern u8 lbl_8036C1A8[];
extern u8 lbl_8037EEF0[];
extern void __div2i(void);
extern void fn_801DF5FC(void);
extern void fn_801F7320(void);
extern void fn_801FA8E4(void);
extern void memset(void);

asm void fn_801DBDE8(void) {
    nofralloc
    stwu r1, -0x190(r1)
    mflr r0
    lis r9, lbl_8037EEF0@ha
    stw r0, 0x194(r1)
    li r0, 0x0
    stmw r21, 0x164(r1)
    mr r29, r5
    mr r31, r3
    mr r30, r4
    mr r28, r6
    addi r26, r9, lbl_8037EEF0@l
    lwz r7, 0x8(r5)
    lwz r8, 0xc(r5)
    li r5, 0x1
    xor r0, r7, r0
    xor r3, r8, r5
    or. r0, r3, r0
    beq L_801DBE3C
    lwz r0, 0x0(r31)
    cmpwi r0, 0x0
    bne L_801DBE50
    L_801DBE3C:
    lfd f1, 0x0(r30)
    lfd f0, 0x8(r30)
    stfd f1, 0x0(r28)
    stfd f0, 0x8(r28)
    b L_801DC824
    L_801DBE50:
    lwz r5, 0x188(r31)
    lwz r7, 0x0(r30)
    lwz r6, 0x18c(r31)
    xoris r3, r5, 0x8000
    lwz r8, 0x4(r30)
    xoris r4, r7, 0x8000
    subfc r0, r6, r8
    subfe r3, r3, r4
    subfe r3, r4, r4
    neg. r3, r3
    beq L_801DBE80
    b L_801DBE88
    L_801DBE80:
    mr r6, r8
    mr r5, r7
    L_801DBE88:
    stw r6, 0x4(r30)
    stw r5, 0x0(r30)
    lwz r0, 0x4(r31)
    cmpwi r0, 0x1
    bne L_801DBEA8
    li r0, 0x0
    stw r0, 0x8(r31)
    b L_801DBFE4
    L_801DBEA8:
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    bne L_801DBFE4
    lwz r3, 0x0(r30)
    lwz r0, 0x188(r31)
    lwz r6, 0x4(r30)
    xoris r3, r3, 0x8000
    lwz r5, 0x18c(r31)
    xoris r4, r0, 0x8000
    subfc r0, r6, r5
    subfe r3, r3, r4
    subfe r3, r4, r4
    neg. r3, r3
    beq L_801DBFD0
    li r0, 0x1
    li r3, -0x1
    stw r0, 0x8(r31)
    lwz r0, 0x178(r31)
    lwz r4, 0x17c(r31)
    xor r0, r0, r3
    xor r3, r4, r3
    or. r0, r3, r0
    bne L_801DBF44
    lwz r8, 0xc(r30)
    lwz r4, 0x15c(r31)
    lwz r3, 0x8(r30)
    mulhwu r0, r8, r4
    lwz r7, 0x158(r31)
    lwz r5, 0x160(r31)
    lwz r6, 0x164(r31)
    mullw r3, r3, r4
    add r3, r0, r3
    mullw r0, r8, r7
    mullw r4, r8, r4
    add r3, r3, r0
    bl __div2i
    mr r8, r4
    mr r7, r3
    b L_801DBF80
    L_801DBF44:
    lwz r8, 0xc(r30)
    lwz r4, 0x16c(r31)
    lwz r3, 0x8(r30)
    mulhwu r0, r8, r4
    lwz r7, 0x168(r31)
    lwz r5, 0x170(r31)
    lwz r6, 0x174(r31)
    mullw r3, r3, r4
    add r3, r0, r3
    mullw r0, r8, r7
    mullw r4, r8, r4
    add r3, r3, r0
    bl __div2i
    mr r8, r4
    mr r7, r3
    L_801DBF80:
    lwz r0, 0x0(r29)
    addi r3, r31, 0x18
    lwz r6, 0x4(r29)
    li r4, 0x0
    li r5, 0xf0
    stw r6, 0x17c(r31)
    stw r0, 0x178(r31)
    lwz r0, 0x4(r30)
    lwz r6, 0x0(r30)
    addc r0, r0, r8
    stw r0, 0x184(r31)
    adde r0, r6, r7
    stw r0, 0x180(r31)
    bl memset
    li r0, 0x0
    stw r0, 0x14(r31)
    lwz r3, 0x19c(r31)
    addi r0, r3, 0x1
    stw r0, 0x19c(r31)
    b L_801DBFE4
    L_801DBFD0:
    lwz r0, 0xc(r31)
    cmpwi r0, 0x0
    bne L_801DBFE4
    li r0, 0x1
    stw r0, 0x8(r31)
    L_801DBFE4:
    lwz r5, 0x188(r31)
    lwz r7, 0x0(r30)
    lwz r6, 0x18c(r31)
    xoris r3, r5, 0x8000
    lwz r8, 0x4(r30)
    xoris r4, r7, 0x8000
    subfc r0, r6, r8
    subfe r3, r3, r4
    subfe r3, r4, r4
    neg. r3, r3
    beq L_801DC014
    b L_801DC01C
    L_801DC014:
    mr r6, r8
    mr r5, r7
    L_801DC01C:
    stw r6, 0x18c(r31)
    li r3, -0x1
    stw r5, 0x188(r31)
    lwz r6, 0x178(r31)
    lwz r4, 0x17c(r31)
    xor r0, r6, r3
    xor r3, r4, r3
    or. r0, r3, r0
    bne L_801DC04C
    li r27, 0x0
    mr r24, r27
    b L_801DC098
    L_801DC04C:
    lwz r0, 0x4(r29)
    lwz r9, 0xc(r30)
    subfc r4, r4, r0
    lwz r3, 0x0(r29)
    lwz r8, 0x8(r30)
    mulhwu r0, r9, r4
    subfe r7, r6, r3
    lwz r5, 0x8(r29)
    lwz r6, 0xc(r29)
    mullw r3, r8, r4
    add r3, r0, r3
    mullw r0, r9, r7
    mullw r4, r9, r4
    add r3, r3, r0
    bl __div2i
    lwz r5, 0x184(r31)
    lwz r0, 0x180(r31)
    addc r27, r5, r4
    adde r24, r0, r3
    L_801DC098:
    lwz r0, 0x8(r31)
    cmpwi r0, 0x0
    bne L_801DC128
    lwz r0, 0x188(r31)
    xoris r3, r24, 0x8000
    lwz r5, 0x18c(r31)
    xoris r4, r0, 0x8000
    subfc r0, r27, r5
    subfe r3, r3, r4
    subfe r3, r4, r4
    neg. r3, r3
    beq L_801DC554
    lwz r0, 0xc(r31)
    cmpwi r0, 0x0
    beq L_801DC0F8
    lwz r0, 0x0(r29)
    lwz r3, 0x4(r29)
    stw r3, 0x17c(r31)
    stw r0, 0x178(r31)
    lwz r0, 0x188(r31)
    lwz r3, 0x18c(r31)
    stw r3, 0x184(r31)
    stw r0, 0x180(r31)
    b L_801DC118
    L_801DC0F8:
    lwz r0, 0x0(r29)
    lwz r3, 0x4(r29)
    stw r3, 0x17c(r31)
    stw r0, 0x178(r31)
    lwz r0, 0x128(r31)
    lwz r3, 0x12c(r31)
    stw r3, 0x184(r31)
    stw r0, 0x180(r31)
    L_801DC118:
    lwz r3, 0x190(r31)
    addi r0, r3, 0x1
    stw r0, 0x190(r31)
    b L_801DC554
    L_801DC128:
    lwz r0, 0xc(r31)
    cmpwi r0, 0x1
    bne L_801DC554
    lwz r5, 0x4(r30)
    li r0, 0x0
    lwz r4, 0x0(r30)
    xoris r3, r0, 0x8000
    subfc r25, r27, r5
    subfe r23, r24, r4
    xoris r4, r23, 0x8000
    subfc r0, r0, r25
    subfe r3, r3, r4
    subfe r3, r4, r4
    neg. r3, r3
    beq L_801DC170
    subfic r22, r25, 0x0
    subfze r23, r23
    b L_801DC174
    L_801DC170:
    mr r22, r25
    L_801DC174:
    lwz r8, 0xc(r30)
    lwz r4, 0x14c(r31)
    lwz r3, 0x8(r30)
    mulhwu r0, r8, r4
    lwz r7, 0x148(r31)
    lwz r5, 0x150(r31)
    lwz r6, 0x154(r31)
    mullw r3, r3, r4
    add r3, r0, r3
    mullw r0, r8, r7
    mullw r4, r8, r4
    add r3, r3, r0
    bl __div2i
    xoris r5, r3, 0x8000
    xoris r3, r23, 0x8000
    subfc r0, r22, r4
    subfe r3, r3, r5
    subfe r3, r5, r5
    neg. r3, r3
    beq L_801DC218
    lwz r0, 0x0(r29)
    addi r3, r31, 0x18
    lwz r6, 0x4(r29)
    li r4, 0x0
    li r5, 0xf0
    stw r6, 0x17c(r31)
    stw r0, 0x178(r31)
    lwz r0, 0x0(r30)
    lwz r6, 0x4(r30)
    stw r6, 0x184(r31)
    stw r0, 0x180(r31)
    bl memset
    li r0, 0x0
    stw r0, 0x14(r31)
    lwz r3, 0x19c(r31)
    addi r0, r3, 0x1
    stw r0, 0x19c(r31)
    lwz r3, 0x1a0(r31)
    addi r0, r3, 0x1
    stw r0, 0x1a0(r31)
    b L_801DC554
    L_801DC218:
    lwz r6, 0x14(r31)
    li r0, 0x0
    mr r3, r0
    addi r4, r6, 0x1
    stw r4, 0x14(r31)
    lwz r5, 0x10(r31)
    divw r4, r6, r5
    mullw r4, r4, r5
    subf r4, r4, r6
    slwi r4, r4, 2
    add r4, r31, r4
    stw r25, 0x18(r4)
    lwz r7, 0x10(r31)
    cmpwi r7, 0x0
    ble L_801DC2EC
    cmpwi r7, 0x8
    subi r5, r7, 0x8
    ble L_801DC2C4
    addi r4, r5, 0x7
    mr r6, r31
    srwi r4, r4, 3
    mtctr r4
    cmpwi r5, 0x0
    ble L_801DC2C4
    L_801DC278:
    lwz r5, 0x18(r6)
    addi r3, r3, 0x8
    lwz r4, 0x1c(r6)
    add r0, r0, r5
    lwz r5, 0x20(r6)
    add r0, r0, r4
    lwz r4, 0x24(r6)
    add r0, r0, r5
    lwz r5, 0x28(r6)
    add r0, r0, r4
    lwz r4, 0x2c(r6)
    add r0, r0, r5
    lwz r5, 0x30(r6)
    add r0, r0, r4
    lwz r4, 0x34(r6)
    add r0, r0, r5
    addi r6, r6, 0x20
    add r0, r0, r4
    bdnz L_801DC278
    L_801DC2C4:
    slwi r5, r3, 2
    subf r4, r3, r7
    add r5, r31, r5
    mtctr r4
    cmpw r3, r7
    bge L_801DC2EC
    L_801DC2DC:
    lwz r3, 0x18(r5)
    addi r5, r5, 0x4
    add r0, r0, r3
    bdnz L_801DC2DC
    L_801DC2EC:
    divw r0, r0, r7
    stw r0, 0x1a4(r31)
    mr r25, r0
    srawi r22, r0, 31
    stw r0, 0x1a8(r31)
    lwz r8, 0xc(r30)
    lwz r4, 0x13c(r31)
    lwz r3, 0x8(r30)
    mulhwu r0, r8, r4
    lwz r7, 0x138(r31)
    lwz r5, 0x140(r31)
    lwz r6, 0x144(r31)
    mullw r3, r3, r4
    add r3, r0, r3
    mullw r0, r8, r7
    mullw r4, r8, r4
    add r3, r3, r0
    bl __div2i
    li r0, 0x0
    xoris r6, r22, 0x8000
    xoris r5, r0, 0x8000
    mr r21, r4
    subfc r0, r0, r25
    mr r23, r3
    subfe r5, r5, r6
    subfe r5, r6, r6
    neg. r5, r5
    beq L_801DC368
    subfic r5, r25, 0x0
    subfze r0, r22
    b L_801DC370
    L_801DC368:
    mr r5, r25
    mr r0, r22
    L_801DC370:
    xoris r3, r0, 0x8000
    xoris r4, r23, 0x8000
    subfc r0, r5, r21
    subfe r3, r3, r4
    subfe r3, r4, r4
    neg. r3, r3
    beq L_801DC554
    xoris r3, r22, 0x8000
    subfc r0, r25, r21
    subfe r3, r3, r4
    subfe r3, r4, r4
    neg. r3, r3
    beq L_801DC3E0
    slwi r3, r22, 1
    slwi r4, r25, 1
    rlwimi r3, r25, 1, 31, 31
    mr r5, r23
    mr r6, r21
    bl __div2i
    li r5, -0x1
    lwz r0, 0x194(r31)
    addc r4, r4, r5
    add r0, r0, r4
    adde r3, r3, r5
    stw r0, 0x194(r31)
    mr r8, r4
    mr r5, r3
    b L_801DC424
    L_801DC3E0:
    slwi r3, r22, 1
    slwi r4, r25, 1
    rlwimi r3, r25, 1, 31, 31
    mr r5, r23
    mr r6, r21
    bl __div2i
    li r5, 0x1
    li r0, 0x0
    addc r5, r4, r5
    lwz r4, 0x198(r31)
    adde r3, r3, r0
    subfic r0, r5, 0x0
    mr r8, r5
    add r0, r4, r0
    mr r5, r3
    stw r0, 0x198(r31)
    subfze r0, r3
    L_801DC424:
    mulhwu r4, r8, r21
    lwz r0, 0x0(r29)
    lwz r3, 0x4(r29)
    mr r7, r31
    li r6, 0x0
    stw r3, 0x17c(r31)
    mullw r3, r5, r21
    stw r0, 0x178(r31)
    mullw r5, r8, r21
    add r3, r4, r3
    mullw r0, r8, r23
    rotrwi r4, r5, 1
    add r3, r3, r0
    mr r0, r3
    rlwimi r0, r5, 0, 31, 31
    rlwimi r4, r3, 31, 0, 0
    srawi r3, r0, 1
    addze r4, r4
    addze r3, r3
    addc r0, r27, r4
    stw r0, 0x184(r31)
    adde r0, r24, r3
    stw r0, 0x180(r31)
    b L_801DC498
    L_801DC484:
    lwz r0, 0x18(r7)
    addi r6, r6, 0x1
    subf r0, r4, r0
    stw r0, 0x18(r7)
    addi r7, r7, 0x4
    L_801DC498:
    lwz r8, 0x10(r31)
    cmpw r6, r8
    blt L_801DC484
    cmpwi r8, 0x0
    li r4, 0x0
    mr r5, r4
    ble L_801DC54C
    cmpwi r8, 0x8
    subi r3, r8, 0x8
    ble L_801DC524
    addi r0, r3, 0x7
    mr r6, r31
    srwi r0, r0, 3
    mtctr r0
    cmpwi r3, 0x0
    ble L_801DC524
    L_801DC4D8:
    lwz r3, 0x18(r6)
    addi r5, r5, 0x8
    lwz r0, 0x1c(r6)
    add r4, r4, r3
    lwz r3, 0x20(r6)
    add r4, r4, r0
    lwz r0, 0x24(r6)
    add r4, r4, r3
    lwz r3, 0x28(r6)
    add r4, r4, r0
    lwz r0, 0x2c(r6)
    add r4, r4, r3
    lwz r3, 0x30(r6)
    add r4, r4, r0
    lwz r0, 0x34(r6)
    add r4, r4, r3
    addi r6, r6, 0x20
    add r4, r4, r0
    bdnz L_801DC4D8
    L_801DC524:
    slwi r3, r5, 2
    subf r0, r5, r8
    add r3, r31, r3
    mtctr r0
    cmpw r5, r8
    bge L_801DC54C
    L_801DC53C:
    lwz r0, 0x18(r3)
    addi r3, r3, 0x4
    add r4, r4, r0
    bdnz L_801DC53C
    L_801DC54C:
    divw r0, r4, r8
    stw r0, 0x1a8(r31)
    L_801DC554:
    lwz r6, 0x178(r31)
    li r3, -0x1
    lwz r4, 0x17c(r31)
    xor r0, r6, r3
    xor r3, r4, r3
    or. r0, r3, r0
    bne L_801DC57C
    li r4, 0x0
    mr r0, r4
    b L_801DC5C8
    L_801DC57C:
    lwz r0, 0x4(r29)
    lwz r9, 0xc(r30)
    subfc r4, r4, r0
    lwz r3, 0x0(r29)
    lwz r8, 0x8(r30)
    mulhwu r0, r9, r4
    subfe r7, r6, r3
    lwz r5, 0x8(r29)
    lwz r6, 0xc(r29)
    mullw r3, r8, r4
    add r3, r0, r3
    mullw r0, r9, r7
    mullw r4, r9, r4
    add r3, r3, r0
    bl __div2i
    lwz r5, 0x184(r31)
    lwz r0, 0x180(r31)
    addc r4, r5, r4
    adde r0, r0, r3
    L_801DC5C8:
    stw r4, 0x4(r28)
    stw r0, 0x0(r28)
    lwz r0, 0x8(r30)
    lwz r3, 0xc(r30)
    stw r3, 0xc(r28)
    stw r0, 0x8(r28)
    lwz r3, 0x0(r28)
    lwz r0, 0x128(r31)
    xoris r4, r3, 0x8000
    lwz r6, 0x4(r28)
    lwz r5, 0x12c(r31)
    xoris r3, r0, 0x8000
    subfc r0, r5, r6
    subfe r3, r3, r4
    subfe r3, r4, r4
    neg. r3, r3
    beq L_801DC61C
    lfd f1, 0x128(r31)
    lfd f0, 0x130(r31)
    stfd f1, 0x0(r28)
    stfd f0, 0x8(r28)
    L_801DC61C:
    lfd f1, 0x0(r30)
    lfd f0, 0x8(r30)
    stfd f1, 0x108(r31)
    stfd f0, 0x110(r31)
    lfd f1, 0x0(r29)
    lfd f0, 0x8(r29)
    stfd f1, 0x118(r31)
    stfd f0, 0x120(r31)
    lfd f1, 0x0(r28)
    lfd f0, 0x8(r28)
    stfd f1, 0x128(r31)
    stfd f0, 0x130(r31)
    lwz r0, 0x8(r31)
    lwz r5, 0x4(r30)
    lwz r3, 0x4(r28)
    cmpwi r0, 0x0
    subfc r3, r3, r5
    mr r5, r3
    bne L_801DC698
    lwz r0, 0x1ac(r31)
    cmpw r0, r3
    ble L_801DC678
    mr r3, r0
    L_801DC678:
    stw r3, 0x1ac(r31)
    mr r0, r5
    lwz r3, 0x1b0(r31)
    cmpw r3, r5
    bge L_801DC690
    mr r0, r3
    L_801DC690:
    stw r0, 0x1b0(r31)
    b L_801DC6C4
    L_801DC698:
    lwz r0, 0x1b4(r31)
    cmpw r0, r3
    ble L_801DC6A8
    mr r3, r0
    L_801DC6A8:
    stw r3, 0x1b4(r31)
    mr r0, r5
    lwz r3, 0x1b8(r31)
    cmpw r3, r5
    bge L_801DC6C0
    mr r0, r3
    L_801DC6C0:
    stw r0, 0x1b8(r31)
    L_801DC6C4:
    lwz r0, 0x4(r26)
    stw r31, 0x10(r26)
    cmplwi r0, 0x0
    beq L_801DC824
    lwz r30, 0x11c(r31)
    li r3, 0x3e8
    lwz r22, 0x128(r31)
    lwz r23, 0x12c(r31)
    mr r4, r30
    lwz r21, 0x108(r31)
    lwz r25, 0x10c(r31)
    lwz r27, 0x188(r31)
    lwz r28, 0x18c(r31)
    lwz r29, 0x118(r31)
    lwz r5, 0x124(r31)
    bl fn_801DF5FC
    mr r24, r3
    lwz r4, 0x11c(r31)
    lwz r3, 0x118(r31)
    lwz r5, 0x120(r31)
    lwz r6, 0x124(r31)
    bl __div2i
    stw r28, 0x8(r1)
    subfc r9, r23, r25
    subfe r0, r22, r21
    lis r3, 0x8000
    stw r25, 0xc(r1)
    subi r0, r3, 0x1
    lis r7, lbl_8036C1A8@ha
    subfc r8, r23, r28
    stw r23, 0x10(r1)
    addi r11, r7, lbl_8036C1A8@l
    and r10, r30, r0
    lis r5, lbl_8021A8D4@ha
    stw r9, 0x14(r1)
    mr r6, r4
    addi r4, r5, lbl_8021A8D4@l
    mr r5, r31
    stw r8, 0x18(r1)
    mr r7, r24
    mr r8, r29
    mr r9, r30
    lwz r3, 0x1ac(r31)
    stw r3, 0x1c(r1)
    addi r3, r1, 0x58
    lwz r0, 0x1b0(r31)
    stw r0, 0x20(r1)
    lwz r0, 0x1b4(r31)
    stw r0, 0x24(r1)
    lwz r0, 0x1b8(r31)
    stw r0, 0x28(r1)
    lwz r0, 0x4(r31)
    stw r0, 0x2c(r1)
    lwz r0, 0x8(r31)
    stw r0, 0x30(r1)
    lwz r0, 0x19c(r31)
    stw r0, 0x34(r1)
    lwz r0, 0x1a0(r31)
    stw r0, 0x38(r1)
    lwz r0, 0x190(r31)
    stw r0, 0x3c(r1)
    lwz r0, 0x194(r31)
    stw r0, 0x40(r1)
    lwz r0, 0x198(r31)
    stw r0, 0x44(r1)
    lwz r0, 0x1a4(r31)
    stw r0, 0x48(r1)
    lwz r0, 0x1a8(r31)
    stw r0, 0x4c(r1)
    lwz r0, 0x0(r11)
    stw r0, 0x50(r1)
    crxor 6, 6, 6
    bl fn_801F7320
    mr r21, r3
    lwz r3, 0xc(r26)
    addi r4, r1, 0x58
    bl fn_801FA8E4
    lwz r3, 0x0(r26)
    lwz r5, 0xc(r26)
    lwz r4, 0x4(r26)
    subi r0, r3, 0x400
    add r3, r5, r21
    add r0, r4, r0
    stw r3, 0xc(r26)
    cmplw r3, r0
    blt L_801DC824
    lwz r0, 0x8(r26)
    stw r0, 0xc(r26)
    L_801DC824:
    lmw r21, 0x164(r1)
    lwz r0, 0x194(r1)
    mtlr r0
    addi r1, r1, 0x190
    blr
}
