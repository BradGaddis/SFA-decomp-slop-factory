#include "types.h"

extern void fn_8001FDE0();
extern void fn_8003FB50();
extern void fn_800940CC();
extern void fn_80094654();
extern void fn_80094B80();
extern void fn_80094D18();
extern u8 lbl_14_data_C8[];
extern u8 lbl_14_rodata_10C[];
extern u8 lbl_14_rodata_184[];
extern u8 lbl_14_rodata_188[];
extern u8 lbl_14_rodata_18C[];
extern u8 lbl_14_rodata_190[];
extern u8 lbl_14_rodata_194[];
extern u8 lbl_14_rodata_A8[];
extern u8 lbl_14_rodata_B8[];
extern u8 lbl_14_rodata_C0[];
extern u8 lbl_80230734[];
extern u8 lbl_80385B00[];

asm void fn_14_2B1C(void) {
    nofralloc
    stwu r1, -0x20(r1)
    mflr r0
    stw r0, 0x24(r1)
    stw r31, 0x1c(r1)
    stw r30, 0x18(r1)
    stw r29, 0x14(r1)
    mr r29, r3
    stw r28, 0x10(r1)
    lwz r3, 0x10(r3)
    lwz r30, 0x10(r3)
    lbz r0, 0x110(r30)
    cmplwi r0, 0x3
    beq L_00002BE8
    lis r3, lbl_14_rodata_B8@ha
    addi r31, r29, 0x118
    lfs f1, lbl_14_rodata_B8@l(r3)
    li r28, 0x0
    mr r3, r31
    bl fn_80094654
    lis r3, lbl_80385B00@ha
    lfs f1, 0x114(r29)
    lfs f0, lbl_80385B00@l(r3)
    fadds f0, f1, f0
    stfs f0, 0x114(r29)
    lwz r5, 0x110(r29)
    lha r3, 0x2(r5)
    extsh. r0, r3
    blt L_00002BC8
    xoris r3, r3, 0x8000
    lis r0, 0x4330
    stw r3, 0xc(r1)
    lis r4, lbl_14_rodata_C0@ha
    lfd f1, lbl_14_rodata_C0@l(r4)
    stw r0, 0x8(r1)
    lfs f2, 0x114(r29)
    lfd f0, 0x8(r1)
    fsubs f0, f0, f1
    fcmpo cr0, f2, f0
    cror eq, gt, eq
    bne L_00002BC8
    addi r0, r5, 0x4
    li r28, 0x1
    stw r0, 0x110(r29)
    L_00002BC8:
    cmplwi r28, 0x0
    beq L_00002BE0
    lwz r4, 0x110(r29)
    mr r3, r31
    lha r4, 0x0(r4)
    bl fn_80094D18
    L_00002BE0:
    li r0, 0x0
    stb r0, 0x10e(r29)
    L_00002BE8:
    lbz r0, 0x100(r29)
    lha r4, 0xde(r29)
    slwi r0, r0, 2
    add r3, r30, r0
    stw r4, 0x128(r3)
    lbz r0, 0x100(r29)
    lha r4, 0xe0(r29)
    slwi r0, r0, 2
    add r3, r30, r0
    stw r4, 0x130(r3)
    lbz r0, 0x102(r29)
    cmplwi r0, 0x0
    beq L_00002C34
    lis r3, lbl_14_rodata_B8@ha
    li r0, 0x0
    stw r0, 0x114(r30)
    lfs f0, lbl_14_rodata_B8@l(r3)
    stfs f0, 0xe8(r29)
    stb r0, 0x102(r29)
    L_00002C34:
    mr r3, r29
    bl fn_8001FDE0
    lis r4, lbl_80385B00@ha
    lis r3, lbl_14_rodata_A8@ha
    lfs f2, 0x104(r29)
    lfs f1, lbl_80385B00@l(r4)
    lfs f0, lbl_14_rodata_A8@l(r3)
    fsubs f1, f2, f1
    stfs f1, 0x104(r29)
    lfs f1, 0x104(r29)
    fcmpo cr0, f1, f0
    bge L_00002C68
    stfs f0, 0x104(r29)
    L_00002C68:
    lha r3, 0x10c(r29)
    cmpwi r3, 0x6
    bge L_00002DBC
    cmpwi r3, 0x4
    bge L_00002C80
    b L_00002DBC
    L_00002C80:
    bne L_00002C90
    lbz r0, 0x100(r29)
    cmplwi r0, 0x1
    beq L_00002CA4
    L_00002C90:
    cmpwi r3, 0x5
    bne L_00002D54
    lbz r0, 0x100(r29)
    cmplwi r0, 0x0
    bne L_00002D54
    L_00002CA4:
    lbz r0, 0x108(r29)
    cmpwi r0, 0x1
    beq L_00002D0C
    bge L_00002D54
    cmpwi r0, 0x0
    bge L_00002CC0
    b L_00002D54
    L_00002CC0:
    lis r3, lbl_14_rodata_184@ha
    lfs f1, 0x114(r29)
    lfs f0, lbl_14_rodata_184@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00002D54
    lis r3, lbl_14_rodata_188@ha
    lis r4, lbl_14_rodata_18C@ha
    addi r5, r3, lbl_14_rodata_188@l
    lbz r3, 0xe4(r30)
    lfs f1, 0x0(r5)
    lfs f2, lbl_14_rodata_18C@l(r4)
    bl fn_8003FB50
    li r0, 0x1
    stb r0, 0x109(r29)
    lbz r3, 0x108(r29)
    addi r0, r3, 0x1
    stb r0, 0x108(r29)
    b L_00002D54
    L_00002D0C:
    lis r3, lbl_14_rodata_190@ha
    lfs f1, 0x114(r29)
    lfs f0, lbl_14_rodata_190@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00002D54
    lis r3, lbl_14_rodata_188@ha
    lis r4, lbl_14_rodata_18C@ha
    addi r5, r3, lbl_14_rodata_188@l
    lbz r3, 0xe4(r30)
    lfs f1, 0x0(r5)
    lfs f2, lbl_14_rodata_18C@l(r4)
    bl fn_8003FB50
    li r0, 0x1
    stb r0, 0x109(r29)
    lbz r3, 0x108(r29)
    addi r0, r3, 0x1
    stb r0, 0x108(r29)
    L_00002D54:
    lha r3, 0x10c(r29)
    cmpwi r3, 0x4
    bne L_00002D6C
    lbz r0, 0x100(r29)
    cmplwi r0, 0x0
    beq L_00002D80
    L_00002D6C:
    cmpwi r3, 0x5
    bne L_00002DBC
    lbz r0, 0x100(r29)
    cmplwi r0, 0x1
    bne L_00002DBC
    L_00002D80:
    lis r3, lbl_14_rodata_194@ha
    lfs f1, 0x114(r29)
    lfs f0, lbl_14_rodata_194@l(r3)
    fcmpo cr0, f1, f0
    cror eq, gt, eq
    bne L_00002DBC
    li r4, 0x1
    li r0, 0x2
    stb r4, 0x10a(r29)
    stb r0, 0x101(r29)
    lbz r0, 0x100(r29)
    lbz r3, 0x110(r30)
    slw r0, r4, r0
    or r0, r3, r0
    stb r0, 0x110(r30)
    L_00002DBC:
    lbz r0, 0x10a(r29)
    cmplwi r0, 0x0
    bne L_00002E50
    lwz r3, 0x10(r29)
    lbz r0, 0xc6(r3)
    cmplwi r0, 0x0
    beq L_00002E50
    lha r6, 0xc4(r3)
    lis r3, lbl_14_rodata_A8@ha
    addi r4, r3, lbl_14_rodata_A8@l
    lis r5, lbl_14_data_C8@ha
    sth r6, 0x10c(r29)
    li r0, 0x1
    lis r3, lbl_14_rodata_10C@ha
    lfs f0, 0x0(r4)
    stb r0, 0x10e(r29)
    addi r4, r3, lbl_14_rodata_10C@l
    mulli r6, r6, 0xc
    addi r5, r5, lbl_14_data_C8@l
    stfs f0, 0x114(r29)
    addi r3, r29, 0x118
    lfs f1, 0x0(r4)
    lbz r0, 0x10f(r29)
    add r4, r5, r6
    slwi r0, r0, 2
    lwzx r0, r4, r0
    stw r0, 0x110(r29)
    lwz r4, 0x110(r29)
    lha r4, 0x0(r4)
    bl fn_80094B80
    lis r3, lbl_14_rodata_A8@ha
    li r0, 0x1
    stb r0, 0x103(r29)
    li r0, 0x0
    lfs f0, lbl_14_rodata_A8@l(r3)
    stfs f0, 0x104(r29)
    stb r0, 0x108(r29)
    L_00002E50:
    lbz r0, 0x100(r29)
    cmplwi r0, 0x0
    beq L_00002E74
    lis r4, lbl_80230734+0x104@ha
    lwz r3, 0x140(r29)
    addi r5, r4, lbl_80230734+0x104@l
    addi r4, r29, 0x118
    bl fn_800940CC
    b L_00002E88
    L_00002E74:
    lis r4, lbl_80230734+0xE0@ha
    lwz r3, 0x140(r29)
    addi r5, r4, lbl_80230734+0xE0@l
    addi r4, r29, 0x118
    bl fn_800940CC
    L_00002E88:
    lwz r0, 0x24(r1)
    lwz r31, 0x1c(r1)
    lwz r30, 0x18(r1)
    lwz r29, 0x14(r1)
    lwz r28, 0x10(r1)
    mtlr r0
    addi r1, r1, 0x20
    blr
}
