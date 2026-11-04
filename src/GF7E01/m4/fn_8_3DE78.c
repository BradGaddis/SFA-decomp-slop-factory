#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 __files[];
extern u8 lbl_8_bss_10[];
extern u8 lbl_8_bss_14[];
extern u8 lbl_8_bss_18[];
extern u8 lbl_8_bss_1C[];
extern u8 lbl_8_bss_20[];
extern u8 lbl_8_bss_24[];
extern u8 lbl_8_bss_28[];
extern u8 lbl_8_bss_2C[];
extern u8 lbl_8_bss_30[];
extern u8 lbl_8_bss_34[];
extern u8 lbl_8_rodata_284[];
extern u8 lbl_8_rodata_2A0[];
extern u8 lbl_8_rodata_2D0[];
extern u8 lbl_8_rodata_B50[];
extern void abort(void);
extern void fn_801F7510(void);
extern void fn_801F75F0(void);
extern void fn_8_87C0(void);

asm void fn_8_3DE78(void) {
    nofralloc
    stwu r1, -0x30(r1)
    mflr r0
    stw r0, 0x34(r1)
    stmw r26, 0x18(r1)
    mr. r30, r5
    mr r28, r3
    mr r29, r4
    mr r31, r6
    beq L_0003E9CC
    lis r3, lbl_8_bss_34@ha
    lis r5, lbl_8_bss_24@ha
    lwz r0, lbl_8_bss_34@l(r3)
    lis r4, lbl_8_bss_30@ha
    lwz r8, lbl_8_bss_30@l(r4)
    li r6, 0x0
    lwz r7, lbl_8_bss_24@l(r5)
    li r4, 0x1
    mtctr r0
    cmplwi r0, 0x0
    ble L_0003DF04
    L_0003DEC8:
    lwz r3, 0x0(r7)
    li r5, 0x0
    b L_0003DEDC
    L_0003DED4:
    lwz r3, 0x0(r3)
    addi r5, r5, 0x1
    L_0003DEDC:
    cmplwi r3, 0x0
    bne L_0003DED4
    addi r0, r8, 0x1
    addi r7, r7, 0x4
    slw r3, r4, r0
    addi r8, r8, 0x1
    addi r0, r3, 0x10
    mullw r0, r0, r5
    add r6, r6, r0
    bdnz L_0003DEC8
    L_0003DF04:
    lis r3, lbl_8_bss_1C@ha
    lwz r0, lbl_8_bss_1C@l(r3)
    add r26, r6, r0
    cmplw r30, r26
    bgt L_0003DF28
    lwz r3, 0x4(r28)
    subf r0, r30, r26
    cmplw r3, r0
    ble L_0003DF48
    L_0003DF28:
    lis r4, __files@ha
    lis r3, lbl_8_rodata_B50@ha
    addi r5, r4, __files@l
    addi r4, r3, lbl_8_rodata_B50@l
    addi r3, r5, 0xa0
    crxor 6, 6, 6
    bl fn_801F7510
    bl abort
    L_0003DF48:
    lwz r3, 0x4(r28)
    lwz r0, 0x0(r28)
    add r4, r3, r30
    cmplw r4, r0
    bgt L_0003E4E8
    mulli r0, r3, 0x38
    lwz r3, 0x8(r28)
    lis r5, 0x9249
    mr r4, r31
    add r3, r3, r0
    addi r5, r5, 0x2493
    subf r0, r29, r3
    mulhw r5, r5, r0
    add r0, r5, r0
    srawi r0, r0, 5
    srwi r5, r0, 31
    add r7, r0, r5
    cmplw r30, r7
    ble L_0003E0E8
    subf r0, r7, r30
    mr r5, r3
    mtctr r0
    ble L_0003E034
    L_0003DFA4:
    cmplwi r5, 0x0
    beq L_0003E01C
    lwz r0, 0x0(r31)
    stw r0, 0x0(r5)
    lwz r0, 0x4(r31)
    stw r0, 0x4(r5)
    lwz r0, 0x8(r31)
    stw r0, 0x8(r5)
    lwz r0, 0xc(r31)
    stw r0, 0xc(r5)
    lwz r0, 0x10(r31)
    stw r0, 0x10(r5)
    lwz r0, 0x14(r31)
    stw r0, 0x14(r5)
    lwz r0, 0x18(r31)
    stw r0, 0x18(r5)
    lwz r0, 0x1c(r31)
    stw r0, 0x1c(r5)
    lwz r0, 0x20(r31)
    stw r0, 0x20(r5)
    lwz r0, 0x24(r31)
    stw r0, 0x24(r5)
    lwz r0, 0x28(r31)
    stw r0, 0x28(r5)
    lwz r0, 0x2c(r31)
    stw r0, 0x2c(r5)
    lwz r0, 0x30(r31)
    stw r0, 0x30(r5)
    lwz r0, 0x34(r31)
    stw r0, 0x34(r5)
    L_0003E01C:
    lwz r6, 0x4(r28)
    addi r5, r5, 0x38
    subi r30, r30, 0x1
    addi r0, r6, 0x1
    stw r0, 0x4(r28)
    bdnz L_0003DFA4
    L_0003E034:
    addi r6, r3, 0x37
    li r0, 0x38
    subf r6, r29, r6
    mr r7, r29
    divwu r6, r6, r0
    mtctr r6
    cmplw r29, r3
    bge L_0003E35C
    L_0003E054:
    cmplwi r5, 0x0
    beq L_0003E0CC
    lwz r0, 0x0(r7)
    stw r0, 0x0(r5)
    lwz r0, 0x4(r7)
    stw r0, 0x4(r5)
    lwz r0, 0x8(r7)
    stw r0, 0x8(r5)
    lwz r0, 0xc(r7)
    stw r0, 0xc(r5)
    lwz r0, 0x10(r7)
    stw r0, 0x10(r5)
    lwz r0, 0x14(r7)
    stw r0, 0x14(r5)
    lwz r0, 0x18(r7)
    stw r0, 0x18(r5)
    lwz r0, 0x1c(r7)
    stw r0, 0x1c(r5)
    lwz r0, 0x20(r7)
    stw r0, 0x20(r5)
    lwz r0, 0x24(r7)
    stw r0, 0x24(r5)
    lwz r0, 0x28(r7)
    stw r0, 0x28(r5)
    lwz r0, 0x2c(r7)
    stw r0, 0x2c(r5)
    lwz r0, 0x30(r7)
    stw r0, 0x30(r5)
    lwz r0, 0x34(r7)
    stw r0, 0x34(r5)
    L_0003E0CC:
    lwz r3, 0x4(r28)
    addi r7, r7, 0x38
    addi r5, r5, 0x38
    addi r0, r3, 0x1
    stw r0, 0x4(r28)
    bdnz L_0003E054
    b L_0003E35C
    L_0003E0E8:
    mulli r6, r30, 0x38
    addi r5, r3, 0x37
    li r0, 0x38
    mr r9, r3
    subf r8, r6, r3
    subf r5, r8, r5
    divwu r5, r5, r0
    mtctr r5
    cmplw r8, r3
    bge L_0003E1A0
    L_0003E110:
    cmplwi r9, 0x0
    beq L_0003E188
    lwz r0, 0x0(r8)
    stw r0, 0x0(r9)
    lwz r0, 0x4(r8)
    stw r0, 0x4(r9)
    lwz r0, 0x8(r8)
    stw r0, 0x8(r9)
    lwz r0, 0xc(r8)
    stw r0, 0xc(r9)
    lwz r0, 0x10(r8)
    stw r0, 0x10(r9)
    lwz r0, 0x14(r8)
    stw r0, 0x14(r9)
    lwz r0, 0x18(r8)
    stw r0, 0x18(r9)
    lwz r0, 0x1c(r8)
    stw r0, 0x1c(r9)
    lwz r0, 0x20(r8)
    stw r0, 0x20(r9)
    lwz r0, 0x24(r8)
    stw r0, 0x24(r9)
    lwz r0, 0x28(r8)
    stw r0, 0x28(r9)
    lwz r0, 0x2c(r8)
    stw r0, 0x2c(r9)
    lwz r0, 0x30(r8)
    stw r0, 0x30(r9)
    lwz r0, 0x34(r8)
    stw r0, 0x34(r9)
    L_0003E188:
    lwz r5, 0x4(r28)
    addi r8, r8, 0x38
    addi r9, r9, 0x38
    addi r0, r5, 0x1
    stw r0, 0x4(r28)
    bdnz L_0003E110
    L_0003E1A0:
    subf r0, r30, r7
    mulli r5, r0, 0x38
    subf r0, r5, r3
    cmplw r0, r31
    bgt L_0003E1C0
    cmplw r31, r3
    bge L_0003E1C0
    add r4, r4, r6
    L_0003E1C0:
    add r6, r29, r5
    li r0, 0x38
    addi r5, r6, 0x37
    subf r5, r29, r5
    cmplw r6, r29
    divwu r5, r5, r0
    ble L_0003E35C
    srwi. r0, r5, 1
    mtctr r0
    beq L_0003E2DC
    L_0003E1E8:
    lwz r0, -0x38(r6)
    stw r0, -0x38(r3)
    lwz r0, -0x34(r6)
    stw r0, -0x34(r3)
    lwz r0, -0x30(r6)
    stw r0, -0x30(r3)
    lwz r0, -0x2c(r6)
    stw r0, -0x2c(r3)
    lwz r0, -0x28(r6)
    stw r0, -0x28(r3)
    lwz r0, -0x24(r6)
    stw r0, -0x24(r3)
    lwz r0, -0x20(r6)
    stw r0, -0x20(r3)
    lwz r0, -0x1c(r6)
    stw r0, -0x1c(r3)
    lwz r0, -0x18(r6)
    stw r0, -0x18(r3)
    lwz r0, -0x14(r6)
    stw r0, -0x14(r3)
    lwz r0, -0x10(r6)
    stw r0, -0x10(r3)
    lwz r0, -0xc(r6)
    stw r0, -0xc(r3)
    lwz r0, -0x8(r6)
    stw r0, -0x8(r3)
    lwz r0, -0x4(r6)
    stw r0, -0x4(r3)
    lwz r0, -0x70(r6)
    stw r0, -0x70(r3)
    lwz r0, -0x6c(r6)
    stw r0, -0x6c(r3)
    lwz r0, -0x68(r6)
    stw r0, -0x68(r3)
    lwz r0, -0x64(r6)
    stw r0, -0x64(r3)
    lwz r0, -0x60(r6)
    stw r0, -0x60(r3)
    lwz r0, -0x5c(r6)
    stw r0, -0x5c(r3)
    lwz r0, -0x58(r6)
    stw r0, -0x58(r3)
    lwz r0, -0x54(r6)
    stw r0, -0x54(r3)
    lwz r0, -0x50(r6)
    stw r0, -0x50(r3)
    lwz r0, -0x4c(r6)
    stw r0, -0x4c(r3)
    lwz r0, -0x48(r6)
    stw r0, -0x48(r3)
    lwz r0, -0x44(r6)
    stw r0, -0x44(r3)
    lwz r0, -0x40(r6)
    stw r0, -0x40(r3)
    lwz r0, -0x3c(r6)
    subi r6, r6, 0x70
    stw r0, -0x3c(r3)
    subi r3, r3, 0x70
    bdnz L_0003E1E8
    andi. r5, r5, 0x1
    beq L_0003E35C
    L_0003E2DC:
    mtctr r5
    L_0003E2E0:
    lwz r0, -0x38(r6)
    stw r0, -0x38(r3)
    lwz r0, -0x34(r6)
    stw r0, -0x34(r3)
    lwz r0, -0x30(r6)
    stw r0, -0x30(r3)
    lwz r0, -0x2c(r6)
    stw r0, -0x2c(r3)
    lwz r0, -0x28(r6)
    stw r0, -0x28(r3)
    lwz r0, -0x24(r6)
    stw r0, -0x24(r3)
    lwz r0, -0x20(r6)
    stw r0, -0x20(r3)
    lwz r0, -0x1c(r6)
    stw r0, -0x1c(r3)
    lwz r0, -0x18(r6)
    stw r0, -0x18(r3)
    lwz r0, -0x14(r6)
    stw r0, -0x14(r3)
    lwz r0, -0x10(r6)
    stw r0, -0x10(r3)
    lwz r0, -0xc(r6)
    stw r0, -0xc(r3)
    lwz r0, -0x8(r6)
    stw r0, -0x8(r3)
    lwz r0, -0x4(r6)
    subi r6, r6, 0x38
    stw r0, -0x4(r3)
    subi r3, r3, 0x38
    bdnz L_0003E2E0
    L_0003E35C:
    cmplwi r30, 0x0
    mr r5, r29
    mr r3, r30
    beq L_0003E9CC
    srwi. r0, r30, 1
    mtctr r0
    beq L_0003E468
    L_0003E378:
    lwz r0, 0x0(r4)
    stw r0, 0x0(r5)
    lwz r0, 0x4(r4)
    stw r0, 0x4(r5)
    lwz r0, 0x8(r4)
    stw r0, 0x8(r5)
    lwz r0, 0xc(r4)
    stw r0, 0xc(r5)
    lwz r0, 0x10(r4)
    stw r0, 0x10(r5)
    lwz r0, 0x14(r4)
    stw r0, 0x14(r5)
    lwz r0, 0x18(r4)
    stw r0, 0x18(r5)
    lwz r0, 0x1c(r4)
    stw r0, 0x1c(r5)
    lwz r0, 0x20(r4)
    stw r0, 0x20(r5)
    lwz r0, 0x24(r4)
    stw r0, 0x24(r5)
    lwz r0, 0x28(r4)
    stw r0, 0x28(r5)
    lwz r0, 0x2c(r4)
    stw r0, 0x2c(r5)
    lwz r0, 0x30(r4)
    stw r0, 0x30(r5)
    lwz r0, 0x34(r4)
    stw r0, 0x34(r5)
    lwz r0, 0x0(r4)
    stw r0, 0x38(r5)
    lwz r0, 0x4(r4)
    stw r0, 0x3c(r5)
    lwz r0, 0x8(r4)
    stw r0, 0x40(r5)
    lwz r0, 0xc(r4)
    stw r0, 0x44(r5)
    lwz r0, 0x10(r4)
    stw r0, 0x48(r5)
    lwz r0, 0x14(r4)
    stw r0, 0x4c(r5)
    lwz r0, 0x18(r4)
    stw r0, 0x50(r5)
    lwz r0, 0x1c(r4)
    stw r0, 0x54(r5)
    lwz r0, 0x20(r4)
    stw r0, 0x58(r5)
    lwz r0, 0x24(r4)
    stw r0, 0x5c(r5)
    lwz r0, 0x28(r4)
    stw r0, 0x60(r5)
    lwz r0, 0x2c(r4)
    stw r0, 0x64(r5)
    lwz r0, 0x30(r4)
    stw r0, 0x68(r5)
    lwz r0, 0x34(r4)
    stw r0, 0x6c(r5)
    addi r5, r5, 0x70
    bdnz L_0003E378
    andi. r3, r3, 0x1
    beq L_0003E9CC
    L_0003E468:
    mtctr r3
    L_0003E46C:
    lwz r0, 0x0(r4)
    stw r0, 0x0(r5)
    lwz r0, 0x4(r4)
    stw r0, 0x4(r5)
    lwz r0, 0x8(r4)
    stw r0, 0x8(r5)
    lwz r0, 0xc(r4)
    stw r0, 0xc(r5)
    lwz r0, 0x10(r4)
    stw r0, 0x10(r5)
    lwz r0, 0x14(r4)
    stw r0, 0x14(r5)
    lwz r0, 0x18(r4)
    stw r0, 0x18(r5)
    lwz r0, 0x1c(r4)
    stw r0, 0x1c(r5)
    lwz r0, 0x20(r4)
    stw r0, 0x20(r5)
    lwz r0, 0x24(r4)
    stw r0, 0x24(r5)
    lwz r0, 0x28(r4)
    stw r0, 0x28(r5)
    lwz r0, 0x2c(r4)
    stw r0, 0x2c(r5)
    lwz r0, 0x30(r4)
    stw r0, 0x30(r5)
    lwz r0, 0x34(r4)
    stw r0, 0x34(r5)
    addi r5, r5, 0x38
    bdnz L_0003E46C
    b L_0003E9CC
    L_0003E4E8:
    li r3, 0x0
    li r0, 0x1
    stw r3, 0x8(r1)
    stw r3, 0xc(r1)
    stw r3, 0x10(r1)
    lwz r3, 0x0(r28)
    cmplwi r3, 0x0
    beq L_0003E50C
    mr r0, r3
    L_0003E50C:
    mr r27, r0
    srwi r0, r26, 1
    b L_0003E52C
    L_0003E518:
    cmplw r27, r0
    bge L_0003E528
    slwi r27, r27, 1
    b L_0003E52C
    L_0003E528:
    mr r27, r26
    L_0003E52C:
    cmplw r4, r27
    bgt L_0003E518
    mulli r5, r27, 0x38
    cmplwi r5, 0x0
    bne L_0003E558
    lis r3, lbl_8_rodata_284@ha
    addi r3, r3, lbl_8_rodata_284@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r7, 0x0
    b L_0003E778
    L_0003E558:
    lis r3, lbl_8_bss_30@ha
    subi r0, r5, 0x1
    lwz r6, lbl_8_bss_30@l(r3)
    srw. r0, r0, r6
    bne L_0003E574
    li r3, 0x0
    b L_0003E590
    L_0003E574:
    lis r4, lbl_8_bss_34@ha
    cntlzw r3, r0
    lwz r0, lbl_8_bss_34@l(r4)
    subfic r3, r3, 0x1f
    cmpw r3, r0
    blt L_0003E590
    li r3, -0x1
    L_0003E590:
    cmpwi r3, -0x1
    beq L_0003E5F8
    lis r4, lbl_8_bss_24@ha
    slwi r7, r3, 2
    lwz r8, lbl_8_bss_24@l(r4)
    lwzx r4, r8, r7
    cmplwi r4, 0x0
    beq L_0003E5F8
    lis r6, lbl_8_bss_10@ha
    lwz r9, lbl_8_bss_10@l(r6)
    cmplw r4, r9
    blt L_0003E5D4
    lis r6, lbl_8_bss_14@ha
    lwz r0, lbl_8_bss_14@l(r6)
    add r0, r9, r0
    cmplw r4, r0
    blt L_0003E5EC
    L_0003E5D4:
    lis r3, lbl_8_rodata_2A0@ha
    addi r3, r3, lbl_8_rodata_2A0@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r7, 0x0
    b L_0003E778
    L_0003E5EC:
    lwz r0, 0x0(r4)
    stwx r0, r8, r7
    b L_0003E724
    L_0003E5F8:
    lis r4, lbl_8_bss_18@ha
    addi r0, r3, 0x1
    addi r4, r4, lbl_8_bss_18@l
    cmpwi r3, -0x1
    add r0, r6, r0
    li r6, 0x1
    lwz r4, 0x0(r4)
    slw r7, r6, r0
    bne L_0003E624
    addi r0, r5, 0xf
    clrrwi r7, r0, 4
    L_0003E624:
    lis r6, lbl_8_bss_1C@ha
    addi r0, r7, 0x10
    addi r11, r6, lbl_8_bss_1C@l
    lwz r8, 0x0(r11)
    cmplw r0, r8
    ble L_0003E6F0
    lis r6, lbl_8_bss_28@ha
    lwz r8, lbl_8_bss_28@l(r6)
    b L_0003E6C4
    L_0003E648:
    lwz r7, 0x8(r8)
    addi r6, r7, 0xf
    clrrwi r6, r6, 4
    addi r6, r6, 0x10
    subf. r6, r0, r6
    bne L_0003E6A8
    lwz r4, 0x4(r8)
    cmplwi r4, 0x0
    beq L_0003E674
    lwz r0, 0x0(r8)
    stw r0, 0x0(r4)
    L_0003E674:
    lwz r4, 0x0(r8)
    cmplwi r4, 0x0
    beq L_0003E688
    lwz r0, 0x4(r8)
    stw r0, 0x4(r4)
    L_0003E688:
    lis r4, lbl_8_bss_28@ha
    lwzu r0, lbl_8_bss_28@l(r4)
    cmplw r0, r8
    bne L_0003E6A0
    lwz r0, 0x0(r8)
    stw r0, 0x0(r4)
    L_0003E6A0:
    mr r4, r8
    b L_0003E6CC
    L_0003E6A8:
    cmplwi r6, 0x10
    ble L_0003E6C0
    subf r0, r0, r7
    add r4, r8, r6
    stw r0, 0x8(r8)
    b L_0003E6CC
    L_0003E6C0:
    lwz r8, 0x0(r8)
    L_0003E6C4:
    cmplwi r8, 0x0
    bne L_0003E648
    L_0003E6CC:
    cmplwi r8, 0x0
    bne L_0003E724
    lis r3, lbl_8_rodata_2D0@ha
    mr r4, r5
    addi r3, r3, lbl_8_rodata_2D0@l
    crxor 6, 6, 6
    bl fn_801F75F0
    li r7, 0x0
    b L_0003E778
    L_0003E6F0:
    lis r7, lbl_8_bss_18@ha
    lis r6, lbl_8_bss_20@ha
    addi r10, r7, lbl_8_bss_18@l
    subf r8, r0, r8
    addi r7, r6, lbl_8_bss_20@l
    lwz r9, 0x0(r10)
    lwz r6, 0x0(r7)
    add r0, r9, r0
    stw r8, 0x0(r11)
    cmplw r8, r6
    stw r0, 0x0(r10)
    bge L_0003E724
    stw r8, 0x0(r7)
    L_0003E724:
    cmpwi r3, -0x1
    bne L_0003E734
    stw r5, 0x8(r4)
    b L_0003E738
    L_0003E734:
    stw r3, 0x8(r4)
    L_0003E738:
    li r0, 0x0
    lis r3, lbl_8_bss_2C@ha
    stw r0, 0x4(r4)
    addi r3, r3, lbl_8_bss_2C@l
    lwz r3, 0x0(r3)
    cmplwi r3, 0x0
    beq L_0003E758
    stw r4, 0x4(r3)
    L_0003E758:
    lis r3, lbl_8_bss_2C@ha
    li r0, 0x0
    addi r5, r3, lbl_8_bss_2C@l
    addi r7, r4, 0x10
    lwz r3, 0x0(r5)
    stw r3, 0x0(r4)
    stw r4, 0x0(r5)
    stw r0, 0xc(r4)
    L_0003E778:
    stw r7, 0x10(r1)
    addi r6, r29, 0x37
    li r0, 0x38
    mr r4, r7
    stw r27, 0x8(r1)
    lwz r5, 0x8(r28)
    lwz r3, 0x4(r28)
    subf r6, r5, r6
    divwu r6, r6, r0
    mulli r0, r3, 0x38
    add r3, r5, r0
    mtctr r6
    cmplw r5, r29
    bge L_0003E840
    L_0003E7B0:
    cmplwi r4, 0x0
    beq L_0003E828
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
    stw r0, 0x1c(r4)
    lwz r0, 0x20(r5)
    stw r0, 0x20(r4)
    lwz r0, 0x24(r5)
    stw r0, 0x24(r4)
    lwz r0, 0x28(r5)
    stw r0, 0x28(r4)
    lwz r0, 0x2c(r5)
    stw r0, 0x2c(r4)
    lwz r0, 0x30(r5)
    stw r0, 0x30(r4)
    lwz r0, 0x34(r5)
    stw r0, 0x34(r4)
    L_0003E828:
    lwz r6, 0xc(r1)
    addi r5, r5, 0x38
    addi r4, r4, 0x38
    addi r0, r6, 0x1
    stw r0, 0xc(r1)
    bdnz L_0003E7B0
    L_0003E840:
    mtctr r30
    cmplwi r30, 0x0
    beq L_0003E8D8
    L_0003E84C:
    cmplwi r4, 0x0
    beq L_0003E8C4
    lwz r0, 0x0(r31)
    stw r0, 0x0(r4)
    lwz r0, 0x4(r31)
    stw r0, 0x4(r4)
    lwz r0, 0x8(r31)
    stw r0, 0x8(r4)
    lwz r0, 0xc(r31)
    stw r0, 0xc(r4)
    lwz r0, 0x10(r31)
    stw r0, 0x10(r4)
    lwz r0, 0x14(r31)
    stw r0, 0x14(r4)
    lwz r0, 0x18(r31)
    stw r0, 0x18(r4)
    lwz r0, 0x1c(r31)
    stw r0, 0x1c(r4)
    lwz r0, 0x20(r31)
    stw r0, 0x20(r4)
    lwz r0, 0x24(r31)
    stw r0, 0x24(r4)
    lwz r0, 0x28(r31)
    stw r0, 0x28(r4)
    lwz r0, 0x2c(r31)
    stw r0, 0x2c(r4)
    lwz r0, 0x30(r31)
    stw r0, 0x30(r4)
    lwz r0, 0x34(r31)
    stw r0, 0x34(r4)
    L_0003E8C4:
    lwz r6, 0xc(r1)
    addi r4, r4, 0x38
    addi r0, r6, 0x1
    stw r0, 0xc(r1)
    bdnz L_0003E84C
    L_0003E8D8:
    addi r6, r3, 0x37
    li r0, 0x38
    subf r6, r5, r6
    divwu r6, r6, r0
    mtctr r6
    cmplw r5, r3
    bge L_0003E984
    L_0003E8F4:
    cmplwi r4, 0x0
    beq L_0003E96C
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
    stw r0, 0x1c(r4)
    lwz r0, 0x20(r5)
    stw r0, 0x20(r4)
    lwz r0, 0x24(r5)
    stw r0, 0x24(r4)
    lwz r0, 0x28(r5)
    stw r0, 0x28(r4)
    lwz r0, 0x2c(r5)
    stw r0, 0x2c(r4)
    lwz r0, 0x30(r5)
    stw r0, 0x30(r4)
    lwz r0, 0x34(r5)
    stw r0, 0x34(r4)
    L_0003E96C:
    lwz r3, 0xc(r1)
    addi r5, r5, 0x38
    addi r4, r4, 0x38
    addi r0, r3, 0x1
    stw r0, 0xc(r1)
    bdnz L_0003E8F4
    L_0003E984:
    addi r0, r1, 0x8
    cmplw r0, r28
    beq L_0003E9C0
    lwz r3, 0x8(r1)
    lwz r0, 0x0(r28)
    stw r0, 0x8(r1)
    stw r3, 0x0(r28)
    lwz r3, 0x10(r1)
    lwz r0, 0x8(r28)
    stw r0, 0x10(r1)
    stw r3, 0x8(r28)
    lwz r3, 0xc(r1)
    lwz r0, 0x4(r28)
    stw r0, 0xc(r1)
    stw r3, 0x4(r28)
    L_0003E9C0:
    addi r3, r1, 0x8
    li r4, -0x1
    bl fn_8_87C0
    L_0003E9CC:
    lmw r26, 0x18(r1)
    lwz r0, 0x34(r1)
    mtlr r0
    addi r1, r1, 0x30
    blr
}
