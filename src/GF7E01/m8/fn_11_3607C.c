#include "types.h"

/* Transcribed from the retail instruction stream (dtk listing) with
 * tools/w_s10y_asmblock.py: every function is an mwcc asm block holding the
 * exact retail instructions, so the object is byte-identical by construction. */

extern u8 fn_11_36FC8[];
extern u8 fn_11_36FCC[];
extern u8 fn_11_37118[];
extern u8 lbl_11_data_1300[];
extern u8 lbl_11_rodata_14B0[];
extern u8 lbl_11_rodata_14B4[];
extern u8 lbl_11_rodata_14B8[];
extern u8 lbl_11_rodata_14BC[];
extern u8 lbl_80223460[];
extern u8 lbl_802A2B50[];
extern u8 lbl_802B2900[];
extern u8 lbl_80386450[];
extern void fn_11_346C0(void);
extern void fn_11_3846C(void);
extern void fn_11_3D840(void);
extern void fn_11_3FA40(void);
extern void fn_8001FBCC(void);
extern void fn_80020288(void);
extern void fn_8003D1D4(void);
extern void fn_80094D18(void);

asm void fn_11_3607C(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    lis r8, lbl_80386450@ha
    lis r9, lbl_11_data_1300@ha
    stw r0, 0x24(r1)
    addi r8, r8, lbl_80386450@l
    stmw r26, 0x8(r1)
    mr r26, r4
    mr r27, r5
    mr r28, r6
    mr r29, r7
    addi r31, r9, lbl_11_data_1300@l
    lwz r8, 0x0(r8)
    cmplwi r8, 0x0
    beq L_000360BC
    lwz r3, 0x10c(r8)
    L_000360BC:
    lis r5, lbl_802B2900@ha
    mr r4, r3
    addi r3, r5, lbl_802B2900@l
    li r6, 0x3d0
    li r5, -0x1
    bl fn_8003D1D4
    mr. r30, r3
    beq L_00036FB4
    li r4, -0x1
    bl fn_8001FBCC
    mr r3, r30
    li r4, 0x4
    bl fn_80020288
    lis r4, fn_11_37118@ha
    lis r5, lbl_802A2B50@ha
    addi r0, r4, fn_11_37118@l
    lis r3, fn_11_36FCC@ha
    stw r0, 0x20(r30)
    addi r0, r3, fn_11_36FCC@l
    lis r3, lbl_80223460@ha
    lis r4, fn_11_36FC8@ha
    stw r0, 0x2c(r30)
    addi r6, r3, lbl_80223460@l
    addi r0, r4, fn_11_36FC8@l
    lis r3, lbl_11_rodata_14B0@ha
    stw r0, 0x28(r30)
    addi r4, r3, lbl_11_rodata_14B0@l
    li r8, 0x0
    addi r7, r5, lbl_802A2B50@l
    lhz r0, 0x6(r30)
    lis r3, lbl_80386450@ha
    lfs f3, 0x0(r6)
    addi r5, r3, lbl_80386450@l
    ori r0, r0, 0x1
    lfs f2, 0x4(r6)
    sth r0, 0x6(r30)
    lfs f1, 0x8(r6)
    sth r26, 0x104(r30)
    lfs f0, 0x0(r4)
    sth r26, 0xf4(r30)
    sth r8, 0xde(r30)
    sth r8, 0xe0(r30)
    lfs f4, 0x0(r27)
    stfs f4, 0x80(r30)
    lfs f4, 0x4(r27)
    stfs f4, 0x84(r30)
    lfs f4, 0x8(r27)
    stfs f4, 0x88(r30)
    lwz r0, 0x0(r7)
    stw r0, 0x90(r30)
    lwz r0, 0x4(r7)
    stw r0, 0x94(r30)
    lwz r0, 0x8(r7)
    stw r0, 0x98(r30)
    lwz r0, 0x4(r28)
    stw r0, 0x94(r30)
    lwz r0, 0x0(r28)
    sth r0, 0x138(r30)
    lwz r0, 0x4(r28)
    sth r0, 0x13a(r30)
    lwz r0, 0x8(r28)
    sth r0, 0x13c(r30)
    stfs f3, 0x9c(r30)
    stfs f2, 0xa0(r30)
    stfs f1, 0xa4(r30)
    stfs f0, 0x108(r30)
    stfs f0, 0xe8(r30)
    stfs f0, 0x120(r30)
    lwz r4, 0x0(r5)
    cmplwi r4, 0x0
    beq L_00036240
    lha r3, 0x104(r30)
    extsh. r0, r3
    ble L_0003622C
    cmpwi r3, 0x120
    bge L_0003622C
    add r4, r4, r3
    lbz r3, 0x250(r4)
    cmplwi r3, 0xff
    bge L_00036240
    addi r0, r3, 0x1
    stb r0, 0x250(r4)
    lwz r4, 0x0(r5)
    lwz r3, 0x490(r4)
    addi r0, r3, 0x1
    stw r0, 0x490(r4)
    lwz r3, 0x0(r5)
    lwz r0, 0x490(r3)
    cmpwi r0, 0x7530
    ble L_00036240
    stw r8, 0x490(r3)
    b L_00036240
    L_0003622C:
    lbz r3, 0x250(r4)
    cmplwi r3, 0xff
    bge L_00036240
    addi r0, r3, 0x1
    stb r0, 0x250(r4)
    L_00036240:
    lha r0, 0x104(r30)
    cmpwi r0, 0x42
    beq L_00036ED8
    bge L_000362BC
    cmpwi r0, 0x34
    beq L_00036310
    bge L_0003628C
    cmpwi r0, 0x2e
    bge L_0003627C
    cmpwi r0, 0x23
    beq L_00036C40
    blt L_00036310
    cmpwi r0, 0x2c
    bge L_00036E74
    b L_00036310
    L_0003627C:
    cmpwi r0, 0x32
    beq L_00036E5C
    bge L_000368FC
    b L_00036310
    L_0003628C:
    cmpwi r0, 0x3c
    beq L_00036E5C
    bge L_000362B0
    cmpwi r0, 0x38
    beq L_00036D48
    bge L_00036310
    cmpwi r0, 0x36
    bge L_00036310
    b L_00036F38
    L_000362B0:
    cmpwi r0, 0x3e
    bge L_00036310
    b L_00036D48
    L_000362BC:
    cmpwi r0, 0x70
    beq L_00036F4C
    bge L_000362F4
    cmpwi r0, 0x4b
    beq L_00036B2C
    bge L_000362E0
    cmpwi r0, 0x45
    beq L_00036A18
    b L_00036310
    L_000362E0:
    cmpwi r0, 0x58
    bge L_00036310
    cmpwi r0, 0x56
    bge L_00036F4C
    b L_00036310
    L_000362F4:
    cmpwi r0, 0xe1
    beq L_000367E8
    bge L_00036310
    cmpwi r0, 0x72
    beq L_00036F8C
    bge L_00036310
    b L_00036F6C
    L_00036310:
    li r3, 0x0
    sth r3, 0x100(r30)
    lha r4, 0x104(r30)
    cmpwi r4, 0x40
    blt L_00036464
    cmpwi r4, 0x5f
    bgt L_00036464
    li r0, 0x4
    addi r5, r31, 0x308
    addi r4, r30, 0x144
    mtctr r0
    L_0003633C:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r4)
    lha r0, 0x10(r5)
    sth r0, 0x10(r4)
    lha r0, 0x12(r5)
    sth r0, 0x12(r4)
    lha r0, 0x14(r5)
    sth r0, 0x14(r4)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x0
    blt L_00036420
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x18(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x1c(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x20(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x24(r4)
    lha r0, 0x28(r5)
    sth r0, 0x28(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x2a(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x2c(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_00036420
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x30(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x34(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x38(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x3c(r4)
    lha r0, 0x28(r5)
    sth r0, 0x40(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x42(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x44(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_00036420
    addi r3, r3, 0x1
    addi r5, r5, 0x18
    addi r4, r4, 0x48
    bdnz L_0003633C
    L_00036420:
    sth r3, 0x126(r30)
    lha r3, 0x104(r30)
    bl fn_11_346C0
    cmpwi r3, 0x0
    beq L_00036454
    lis r4, lbl_11_rodata_14B4@ha
    mr r3, r30
    addi r5, r4, lbl_11_rodata_14B4@l
    li r4, 0x7
    lfs f0, 0x0(r5)
    stfs f0, 0x120(r30)
    bl fn_11_3846C
    b L_00036FB4
    L_00036454:
    mr r3, r30
    li r4, 0x5
    bl fn_11_3846C
    b L_00036FB4
    L_00036464:
    extsh. r0, r4
    ble L_000365A8
    li r0, 0x4
    addi r5, r31, 0xc8
    addi r4, r30, 0x144
    li r3, 0x0
    mtctr r0
    L_00036480:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r4)
    lha r0, 0x10(r5)
    sth r0, 0x10(r4)
    lha r0, 0x12(r5)
    sth r0, 0x12(r4)
    lha r0, 0x14(r5)
    sth r0, 0x14(r4)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x0
    blt L_00036564
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x18(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x1c(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x20(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x24(r4)
    lha r0, 0x28(r5)
    sth r0, 0x28(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x2a(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x2c(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_00036564
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x30(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x34(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x38(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x3c(r4)
    lha r0, 0x28(r5)
    sth r0, 0x40(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x42(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x44(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_00036564
    addi r3, r3, 0x1
    addi r5, r5, 0x18
    addi r4, r4, 0x48
    bdnz L_00036480
    L_00036564:
    sth r3, 0x126(r30)
    lha r3, 0x104(r30)
    bl fn_11_346C0
    cmpwi r3, 0x0
    beq L_00036598
    lis r4, lbl_11_rodata_14B4@ha
    mr r3, r30
    addi r5, r4, lbl_11_rodata_14B4@l
    li r4, 0x3
    lfs f0, 0x0(r5)
    stfs f0, 0x120(r30)
    bl fn_11_3846C
    b L_00036FB4
    L_00036598:
    mr r3, r30
    li r4, 0x1
    bl fn_11_3846C
    b L_00036FB4
    L_000365A8:
    extsh. r0, r4
    bge L_00036FB4
    neg r0, r4
    cmpwi r0, 0x4
    beq L_000367D4
    bge L_000365CC
    cmpwi r0, 0x1
    bge L_000365D8
    b L_000367D4
    L_000365CC:
    cmpwi r0, 0x8
    bge L_000367D4
    b L_000366D8
    L_000365D8:
    li r0, 0x4
    addi r5, r31, 0xc8
    addi r4, r30, 0x144
    li r3, 0x0
    mtctr r0
    L_000365EC:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r4)
    lha r0, 0x10(r5)
    sth r0, 0x10(r4)
    lha r0, 0x12(r5)
    sth r0, 0x12(r4)
    lha r0, 0x14(r5)
    sth r0, 0x14(r4)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x0
    blt L_000366D0
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x18(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x1c(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x20(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x24(r4)
    lha r0, 0x28(r5)
    sth r0, 0x28(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x2a(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x2c(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_000366D0
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x30(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x34(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x38(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x3c(r4)
    lha r0, 0x28(r5)
    sth r0, 0x40(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x42(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x44(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_000366D0
    addi r3, r3, 0x1
    addi r5, r5, 0x18
    addi r4, r4, 0x48
    bdnz L_000365EC
    L_000366D0:
    sth r3, 0x126(r30)
    b L_000367D4
    L_000366D8:
    li r0, 0x4
    addi r5, r31, 0x308
    addi r4, r30, 0x144
    li r3, 0x0
    mtctr r0
    L_000366EC:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r4)
    lha r0, 0x10(r5)
    sth r0, 0x10(r4)
    lha r0, 0x12(r5)
    sth r0, 0x12(r4)
    lha r0, 0x14(r5)
    sth r0, 0x14(r4)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x0
    blt L_000367D0
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x18(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x1c(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x20(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x24(r4)
    lha r0, 0x28(r5)
    sth r0, 0x28(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x2a(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x2c(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_000367D0
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x30(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x34(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x38(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x3c(r4)
    lha r0, 0x28(r5)
    sth r0, 0x40(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x42(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x44(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_000367D0
    addi r3, r3, 0x1
    addi r5, r5, 0x18
    addi r4, r4, 0x48
    bdnz L_000366EC
    L_000367D0:
    sth r3, 0x126(r30)
    L_000367D4:
    lha r0, 0x104(r30)
    mr r3, r30
    neg r4, r0
    bl fn_11_3846C
    b L_00036FB4
    L_000367E8:
    li r0, 0x4
    addi r5, r31, 0x1e8
    addi r4, r30, 0x144
    li r3, 0x0
    mtctr r0
    L_000367FC:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r4)
    lha r0, 0x10(r5)
    sth r0, 0x10(r4)
    lha r0, 0x12(r5)
    sth r0, 0x12(r4)
    lha r0, 0x14(r5)
    sth r0, 0x14(r4)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x0
    blt L_000368E0
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x18(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x1c(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x20(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x24(r4)
    lha r0, 0x28(r5)
    sth r0, 0x28(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x2a(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x2c(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_000368E0
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x30(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x34(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x38(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x3c(r4)
    lha r0, 0x28(r5)
    sth r0, 0x40(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x42(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x44(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_000368E0
    addi r3, r3, 0x1
    addi r5, r5, 0x18
    addi r4, r4, 0x48
    bdnz L_000367FC
    L_000368E0:
    sth r3, 0x126(r30)
    mr r3, r30
    li r4, 0xb
    bl fn_11_3846C
    li r0, 0x0
    sth r0, 0x100(r30)
    b L_00036FB4
    L_000368FC:
    li r0, 0x4
    addi r5, r31, 0x1e8
    addi r4, r30, 0x144
    li r3, 0x0
    mtctr r0
    L_00036910:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r4)
    lha r0, 0x10(r5)
    sth r0, 0x10(r4)
    lha r0, 0x12(r5)
    sth r0, 0x12(r4)
    lha r0, 0x14(r5)
    sth r0, 0x14(r4)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x0
    blt L_000369FC
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x18(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x1c(r4)
    lfs f0, 0x20(r5)
    addi r5, r5, 0x18
    stfs f0, 0x20(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0x24(r4)
    lha r0, 0x10(r5)
    sth r0, 0x28(r4)
    lha r0, 0x12(r5)
    sth r0, 0x2a(r4)
    lha r0, 0x14(r5)
    sth r0, 0x2c(r4)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x0
    blt L_000369FC
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x30(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x34(r4)
    lfs f0, 0x20(r5)
    addi r5, r5, 0x18
    stfs f0, 0x38(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0x3c(r4)
    lha r0, 0x10(r5)
    sth r0, 0x40(r4)
    lha r0, 0x12(r5)
    sth r0, 0x42(r4)
    lha r0, 0x14(r5)
    sth r0, 0x44(r4)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x0
    blt L_000369FC
    addi r3, r3, 0x1
    addi r5, r5, 0x18
    addi r4, r4, 0x48
    bdnz L_00036910
    L_000369FC:
    sth r3, 0x126(r30)
    mr r3, r30
    li r4, 0x9
    bl fn_11_3846C
    li r0, 0x0
    sth r0, 0x100(r30)
    b L_00036FB4
    L_00036A18:
    mr r3, r30
    li r4, 0x5
    bl fn_11_3846C
    li r0, 0x4
    addi r5, r31, 0x68
    addi r4, r30, 0x144
    li r3, 0x0
    mtctr r0
    L_00036A38:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r4)
    lha r0, 0x10(r5)
    sth r0, 0x10(r4)
    lha r0, 0x12(r5)
    sth r0, 0x12(r4)
    lha r0, 0x14(r5)
    sth r0, 0x14(r4)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x0
    blt L_00036B1C
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x18(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x1c(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x20(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x24(r4)
    lha r0, 0x28(r5)
    sth r0, 0x28(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x2a(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x2c(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_00036B1C
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x30(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x34(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x38(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x3c(r4)
    lha r0, 0x28(r5)
    sth r0, 0x40(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x42(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x44(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_00036B1C
    addi r3, r3, 0x1
    addi r5, r5, 0x18
    addi r4, r4, 0x48
    bdnz L_00036A38
    L_00036B1C:
    sth r3, 0x126(r30)
    li r0, 0x0
    sth r0, 0x100(r30)
    b L_00036FB4
    L_00036B2C:
    mr r3, r30
    li r4, 0x5
    bl fn_11_3846C
    li r0, 0x4
    addi r5, r31, 0x548
    addi r4, r30, 0x144
    li r3, 0x0
    mtctr r0
    L_00036B4C:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r4)
    lha r0, 0x10(r5)
    sth r0, 0x10(r4)
    lha r0, 0x12(r5)
    sth r0, 0x12(r4)
    lha r0, 0x14(r5)
    sth r0, 0x14(r4)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x0
    blt L_00036C30
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x18(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x1c(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x20(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x24(r4)
    lha r0, 0x28(r5)
    sth r0, 0x28(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x2a(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x2c(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_00036C30
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x30(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x34(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x38(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x3c(r4)
    lha r0, 0x28(r5)
    sth r0, 0x40(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x42(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x44(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_00036C30
    addi r3, r3, 0x1
    addi r5, r5, 0x18
    addi r4, r4, 0x48
    bdnz L_00036B4C
    L_00036C30:
    sth r3, 0x126(r30)
    li r0, 0x0
    sth r0, 0x100(r30)
    b L_00036FB4
    L_00036C40:
    li r0, 0x4
    addi r5, r31, 0x8
    addi r4, r30, 0x144
    li r3, 0x0
    mtctr r0
    L_00036C54:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r4)
    lha r0, 0x10(r5)
    sth r0, 0x10(r4)
    lha r0, 0x12(r5)
    sth r0, 0x12(r4)
    lha r0, 0x14(r5)
    sth r0, 0x14(r4)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x0
    blt L_00036D38
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x18(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x1c(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x20(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x24(r4)
    lha r0, 0x28(r5)
    sth r0, 0x28(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x2a(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x2c(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_00036D38
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x30(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x34(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x38(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x3c(r4)
    lha r0, 0x28(r5)
    sth r0, 0x40(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x42(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x44(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_00036D38
    addi r3, r3, 0x1
    addi r5, r5, 0x18
    addi r4, r4, 0x48
    bdnz L_00036C54
    L_00036D38:
    sth r3, 0x126(r30)
    li r0, 0x3
    sth r0, 0x100(r30)
    b L_00036FB4
    L_00036D48:
    li r0, 0x4
    addi r5, r31, 0xc8
    addi r4, r30, 0x144
    li r3, 0x0
    mtctr r0
    L_00036D5C:
    lwz r0, 0x0(r5)
    stw r0, 0x0(r4)
    lfs f0, 0x4(r5)
    stfs f0, 0x4(r4)
    lfs f0, 0x8(r5)
    stfs f0, 0x8(r4)
    lfs f0, 0xc(r5)
    stfs f0, 0xc(r4)
    lha r0, 0x10(r5)
    sth r0, 0x10(r4)
    lha r0, 0x12(r5)
    sth r0, 0x12(r4)
    lha r0, 0x14(r5)
    sth r0, 0x14(r4)
    lwz r0, 0x0(r5)
    cmpwi r0, 0x0
    blt L_00036E40
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x18(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x1c(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x20(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x24(r4)
    lha r0, 0x28(r5)
    sth r0, 0x28(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x2a(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x2c(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_00036E40
    lwz r0, 0x18(r5)
    addi r3, r3, 0x1
    stw r0, 0x30(r4)
    lfs f0, 0x1c(r5)
    stfs f0, 0x34(r4)
    lfs f0, 0x20(r5)
    stfs f0, 0x38(r4)
    lfs f0, 0x24(r5)
    stfs f0, 0x3c(r4)
    lha r0, 0x28(r5)
    sth r0, 0x40(r4)
    lha r0, 0x2a(r5)
    sth r0, 0x42(r4)
    lha r0, 0x2c(r5)
    sth r0, 0x44(r4)
    lwzu r0, 0x18(r5)
    cmpwi r0, 0x0
    blt L_00036E40
    addi r3, r3, 0x1
    addi r5, r5, 0x18
    addi r4, r4, 0x48
    bdnz L_00036D5C
    L_00036E40:
    sth r3, 0x126(r30)
    mr r3, r30
    li r4, 0x3
    bl fn_11_3846C
    li r0, 0x0
    sth r0, 0x100(r30)
    b L_00036FB4
    L_00036E5C:
    mr r3, r30
    li r4, 0xd
    bl fn_11_3846C
    li r0, 0x0
    sth r0, 0x100(r30)
    b L_00036FB4
    L_00036E74:
    mr r3, r30
    li r4, 0x3
    bl fn_11_3846C
    cmpwi r29, 0x0
    bne L_00036ECC
    lha r3, 0x104(r30)
    li r4, 0x0
    bl fn_11_3D840
    sth r3, 0x124(r30)
    mr r3, r30
    lha r4, 0x104(r30)
    bl fn_11_3FA40
    stw r3, 0x140(r30)
    li r4, 0xd
    lwz r3, 0x140(r30)
    addi r3, r3, 0x40
    bl fn_80094D18
    li r3, 0x3
    li r0, 0x7
    stw r3, 0x128(r30)
    sth r0, 0x100(r30)
    b L_00036FB4
    L_00036ECC:
    li r0, 0x0
    sth r0, 0x100(r30)
    b L_00036FB4
    L_00036ED8:
    mr r3, r30
    li r4, 0x7
    bl fn_11_3846C
    cmpwi r29, 0x0
    bne L_00036F2C
    lha r3, 0x104(r30)
    li r4, 0x0
    bl fn_11_3D840
    sth r3, 0x124(r30)
    mr r3, r30
    lha r4, 0x104(r30)
    bl fn_11_3FA40
    stw r3, 0x140(r30)
    li r4, 0x8
    lwz r3, 0x140(r30)
    addi r3, r3, 0x40
    bl fn_80094D18
    li r0, 0x7
    stw r0, 0x128(r30)
    sth r0, 0x100(r30)
    b L_00036FB4
    L_00036F2C:
    li r0, 0x0
    sth r0, 0x100(r30)
    b L_00036FB4
    L_00036F38:
    li r3, 0xd
    li r0, 0x3
    sth r3, 0x100(r30)
    stw r0, 0x128(r30)
    b L_00036FB4
    L_00036F4C:
    lis r4, lbl_11_rodata_14B0@ha
    li r3, 0xa
    lfs f0, lbl_11_rodata_14B0@l(r4)
    li r0, 0x0
    stfs f0, 0x10c(r30)
    sth r3, 0x100(r30)
    stw r0, 0x128(r30)
    b L_00036FB4
    L_00036F6C:
    lis r4, lbl_11_rodata_14B8@ha
    li r3, 0xa
    lfs f0, lbl_11_rodata_14B8@l(r4)
    li r0, 0x0
    stfs f0, 0x10c(r30)
    sth r3, 0x100(r30)
    stw r0, 0x128(r30)
    b L_00036FB4
    L_00036F8C:
    mr r3, r30
    li r4, 0x4
    bl fn_11_3846C
    lis r4, lbl_11_rodata_14BC@ha
    li r3, 0xa
    lfs f0, lbl_11_rodata_14BC@l(r4)
    li r0, 0x4
    stfs f0, 0x10c(r30)
    sth r3, 0x100(r30)
    stw r0, 0x128(r30)
    L_00036FB4:
    lmw r26, 0x8(r1)
    lwz r0, 0x24(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
